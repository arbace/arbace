// The items of std, core and alloc a method probe passes over (doc/core/SPEC.md §15.5): rustc_hir_typeck's
// method/probe.rs leaves an unstable item out while a stable one applies (consider_candidates), and a private inherent
// one always (push_candidate). std-iface.edn says neither; its writer's sources key the oracle's records, so this is a
// tool of its own. Written for Arbace on rustc_driver's callbacks (rustc 1.99.1; the queries read: lookup_stability,
// visibility, associated_items, inherent_impls, incoherent_impls).
//
// Built and run against the pinned rustc (R, .tmp/rust-1.99.1/root/usr) and its rustc-dev's sysroot (S, bin/repr-rust
// helper's .tmp/repr-rust/sysroot):
//   RUSTC_BOOTSTRAP=1 R/bin/rustc --edition 2024 --sysroot S -L native=R/lib -C link-arg=-Wl,-rpath,R/lib -o rshidden rshidden.rs
//   ./rshidden OUT rustc --edition 2024 --crate-type lib --emit=metadata -o empty.rmeta empty.rs
//   python3 group.py OUT STD-IFACE.edn arbace/rust/front/std_hidden.ae
// After them (rust-refuse-2-1223), what else rustc's checks ask of std that std-iface.edn does not say: (module PATH
// FEATURE NAME ...), a module's unstable items (`#[unstable]`, its own inherited); (required TRAIT NAME ...), a trait's
// items without a default; (open ENUM), a #[non_exhaustive] enum; (fields STRUCT NAME ...), a struct's public fields, where it has any;
// (rust-silent-5-1224) (unsized TYPE INDEX ...), a type's parameters that need not be Sized; (needs TYPE INDEX TRAIT), a parameter's
// bound by a trait without arguments; (tail TYPE INDEX), a type that is Sized where that parameter is, (tail TYPE) one that never is.
// OUT holds (CONTAINER FEATURE NAME ...) lines, FEATURE `-` for the private ones, CONTAINER the impl's or the trait's path as
// std-iface.edn writes it; group.py writes them as std_hidden.ae's lines.
#![feature(rustc_private)]
extern crate rustc_ast;
extern crate rustc_driver;
extern crate rustc_hir;
extern crate rustc_interface;
extern crate rustc_middle;
extern crate rustc_span;

use rustc_hir::def::{DefKind, Res};
use rustc_hir::StabilityLevel;
use rustc_hir::attrs::lang_items::LangItem;
use rustc_middle::ty::{GenericParamDefKind, SizedTraitKind, TyCtxt, TyKind, fast_reject::SimplifiedType};
use rustc_span::def_id::DefId;
use std::collections::{BTreeMap, BTreeSet, HashSet};

struct Hidden(String);

fn path(tcx: TyCtxt<'_>, d: DefId) -> String {
    format!("{}{}", tcx.crate_name(d.krate), tcx.def_path(d).to_string_no_crate_verbose())
}

fn hidden(tcx: TyCtxt<'_>) -> String {
    let ours = |d: DefId| matches!(tcx.crate_name(d.krate).as_str(), "std" | "core" | "alloc");
    let (mut seen, mut types, mut holders, mut named) = (HashSet::new(), HashSet::new(), HashSet::new(), HashSet::new());
    let mut todo: Vec<DefId> = tcx.crates(()).iter().map(|c| c.as_def_id()).filter(|d| ours(*d)).collect();
    while let Some(m) = todo.pop() {
        if !seen.insert(m) {
            continue;
        }
        for c in tcx.module_children(m) {
            let Res::Def(k, d) = c.res else { continue };
            if !ours(d) {
                continue;
            }
            named.insert(d);
            match k {
                DefKind::Mod => todo.push(d),
                DefKind::Struct | DefKind::Enum | DefKind::Union | DefKind::ForeignTy => {
                    types.insert(d);
                }
                DefKind::Trait => {
                    types.insert(d);
                    holders.insert(d);
                }
                _ => {}
            }
        }
    }
    for d in types {
        holders.extend(tcx.inherent_impls(d).iter().copied());
    }
    use rustc_ast::{FloatTy::*, IntTy::*, Mutability::*, UintTy::*};
    let mut prims = vec![SimplifiedType::Bool, SimplifiedType::Char, SimplifiedType::Str, SimplifiedType::Slice, SimplifiedType::Array, SimplifiedType::Never];
    prims.extend([Isize, I8, I16, I32, I64, I128].map(SimplifiedType::Int));
    prims.extend([Usize, U8, U16, U32, U64, U128].map(SimplifiedType::Uint));
    prims.extend([F16, F32, F64, F128].map(SimplifiedType::Float));
    prims.extend([Not, Mut].map(SimplifiedType::Ptr));
    prims.extend([Not, Mut].map(SimplifiedType::Ref));
    for p in prims {
        holders.extend(tcx.incoherent_impls(p).iter().copied());
    }
    let mut more = BTreeSet::new();
    let mut unstable: BTreeMap<(String, String), BTreeSet<String>> = BTreeMap::new();
    for d in named {
        if let Some(StabilityLevel::Unstable { .. }) = tcx.lookup_stability(d).map(|s| s.level) {
            let feature = tcx.lookup_stability(d).unwrap().feature.to_string();
            unstable.entry((path(tcx, tcx.parent(d)), feature)).or_default().insert(tcx.item_name(d).to_string());
        }
        let quoted = |ns: Vec<String>| ns.iter().map(|n| format!(" {n:?}")).collect::<String>();
        if matches!(tcx.def_kind(d), DefKind::Struct | DefKind::Enum | DefKind::Union) {
            let gs = tcx.generics_of(d);
            let mut sized = HashSet::new();
            for (c, _) in tcx.clauses_of(d).clauses {
                let Some(t) = c.as_trait_clause().map(|t| t.skip_binder()) else { continue };
                let TyKind::Param(p) = t.self_ty().kind() else { continue };
                if tcx.is_lang_item(t.def_id(), LangItem::Sized) {
                    sized.insert(p.index);
                } else if t.trait_ref.args.len() == 1 && !tcx.is_lang_item(t.def_id(), LangItem::MetaSized) && !tcx.is_lang_item(t.def_id(), LangItem::PointeeSized) {
                    more.insert(format!("(needs {:?} {:?} {:?})\n", path(tcx, d), p.index.to_string(), path(tcx, t.def_id())));
                }
            }
            let ns: Vec<String> = gs.own_params.iter().filter(|p| matches!(p.kind, GenericParamDefKind::Type { .. }) && !sized.contains(&p.index)).map(|p| p.index.to_string()).collect();
            if tcx.def_kind(d) == DefKind::Struct && let Some(t) = tcx.adt_sizedness_constraint((d, SizedTraitKind::Sized)) {
                match t.skip_binder().kind() {
                    TyKind::Param(p) => more.insert(format!("(tail {:?} {:?})\n", path(tcx, d), p.index.to_string())),
                    TyKind::Str | TyKind::Slice(_) | TyKind::Dynamic(..) => more.insert(format!("(tail {:?})\n", path(tcx, d))),
                    _ => false,
                };
            }
            if !ns.is_empty() {
                more.insert(format!("(unsized {:?}{})\n", path(tcx, d), quoted(ns)));
            }
        }
        match tcx.def_kind(d) {
            DefKind::Trait => {
                let ns: Vec<String> = tcx.associated_items(d).in_definition_order().filter(|i| i.opt_name().is_some() && !i.defaultness(tcx).has_value()).map(|i| i.name().to_string()).collect();
                if !ns.is_empty() {
                    more.insert(format!("(required {:?}{})\n", path(tcx, d), quoted(ns)));
                }
            }
            DefKind::Enum if tcx.adt_def(d).is_variant_list_non_exhaustive() => {
                more.insert(format!("(open {:?})\n", path(tcx, d)));
            }
            DefKind::Struct => {
                let ns: Vec<String> = tcx.adt_def(d).non_enum_variant().fields.iter().filter(|f| f.vis.is_public()).map(|f| f.name.to_string()).collect();
                if !ns.is_empty() {
                    more.insert(format!("(fields {:?}{})\n", path(tcx, d), quoted(ns)));
                }
            }
            _ => {}
        }
    }
    for ((m, why), ns) in unstable {
        more.insert(format!("(module {m:?} {why:?} {})\n", ns.iter().map(|n| format!("{n:?}")).collect::<Vec<_>>().join(" ")));
    }
    let mut out: BTreeMap<String, BTreeMap<String, BTreeSet<String>>> = BTreeMap::new();
    for h in holders.into_iter().filter(|h| ours(*h)) {
        for it in tcx.associated_items(h).in_definition_order().filter(|it| it.opt_name().is_some()) {
            let d = it.def_id;
            let why = if !tcx.visibility(d).is_public() && tcx.def_kind(h) != DefKind::Trait {
                "-".into()
            } else if let Some(StabilityLevel::Unstable { .. }) = tcx.lookup_stability(d).map(|s| s.level) {
                tcx.lookup_stability(d).unwrap().feature.to_string()
            } else {
                continue;
            };
            out.entry(path(tcx, h)).or_default().entry(why).or_default().insert(it.name().to_string());
        }
    }
    let mut s = String::new();
    for (h, m) in out {
        if h.contains("::arch") || h.contains("core_arch") {
            continue;
        }
        for (why, ns) in m {
            s += &format!("({:?} {:?} {})\n", h, why, ns.iter().map(|n| format!("{n:?}")).collect::<Vec<_>>().join(" "));
        }
    }
    s.extend(more.into_iter().filter(|l| !l.contains("core_arch") && !l.contains("::arch")));
    s
}

impl rustc_driver::Callbacks for Hidden {
    fn after_expansion<'tcx>(&mut self, _: &rustc_interface::interface::Compiler, tcx: TyCtxt<'tcx>) -> rustc_driver::Compilation {
        std::fs::write(&self.0, hidden(tcx)).unwrap();
        rustc_driver::Compilation::Continue
    }
}

fn main() {
    let a: Vec<String> = std::env::args().collect();
    rustc_driver::run_compiler(&a[2..], &mut Hidden(a[1].clone()));
}
