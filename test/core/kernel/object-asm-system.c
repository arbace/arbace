/* statements a user's program cannot run, printed as Rust's asm! (doc/core/SPEC.md §15.32): ports, device memory, control, model specific and
   segment registers, descriptor tables, the interrupt flag, string instructions on fixed registers. The harness runs those it may (device memory,
   strings, a segment read, the flags read); of the rest the judge compares the instructions gcc's object and rustc's hold.
   Judged against gcc's object of this file, linked with object-asm-system.main.c. Arbace's own, EPL-1.0. */
/* c2r-insns: outb|inw|insb|rdmsr|wrmsr|cli|sti|hlt|lidt|ltr|invlpg|rdtsc|swapgs|movs[bq]|stosb|%cr[034]|%ds|pushfq? */
/* c2r-no-text: c2r_asm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-drop */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned u32;
typedef unsigned long u64;

void port_out(u8 v, u16 port) { __asm__ __volatile__("outb %b0, %w1" : : "a"(v), "Nd"(port)); }
void port_out_fixed(u8 v) { __asm__ __volatile__("outb %b0, %w1" : : "a"(v), "Nd"((u16)0x80)); }
u16 port_in(u16 port) { u16 v; __asm__ __volatile__("inw %w1, %w0" : "=a"(v) : "Nd"(port)); return v; }
void port_in_string(u16 port, void *to, u64 n) { __asm__ __volatile__("rep; insb" : "+D"(to), "+c"(n) : "d"(port) : "memory"); }

/* a device's registers: each access once, as wide as it says, in the order written */
u32 device_read(const volatile void *at) { u32 v; __asm__ __volatile__("movl (%[at]), %[v]" : [v] "=r"(v) : [at] "r"(at) : "memory"); return v; }
void device_write(u8 v, volatile void *at) { __asm__ __volatile__("movb %b[v], (%[at])" : : [at] "r"(at), [v] "q"(v) : "memory"); }

u64 msr_read(u32 msr)
{
	u32 low, high;
	__asm__ __volatile__("rdmsr" : "=a"(low), "=d"(high) : "c"(msr));
	return low | (u64)high << 32;
}
void msr_write(u32 msr, u64 v) { __asm__ __volatile__("wrmsr" : : "c"(msr), "a"((u32)v), "d"((u32)(v >> 32)) : "memory"); }
u64 stamp(void) { u64 low, high; __asm__ __volatile__("rdtsc" : "=a"(low), "=d"(high)); return low | high << 32; }

u64 control0(void) { u64 v; __asm__ __volatile__("movq %%cr0, %[v]" : [v] "=r"(v)); return v; }
void set_control4(u64 v) { __asm__ __volatile__("movq %[v], %%cr4" : : [v] "r"(v) : "memory"); }
void flush(u64 at) { __asm__ __volatile__("invlpg (%0)" : : "r"(at) : "memory"); }

struct table { u16 size; u64 at; } __attribute__((packed));
void set_table(const struct table *t) { __asm__ __volatile__("lidt %0" : : "m"(*t)); }
void set_task(void) { __asm__ __volatile__("ltr %w[row]" : : [row] "r"((u16)(5 * 8)) : "memory"); }
u32 data_segment(void) { u16 s; __asm__ __volatile__("movw %%ds, %0" : "=rm"(s)); return s; }

void off(void) { __asm__ __volatile__("cli" : : : "memory"); }
void on_and_halt(void) { __asm__ __volatile__("sti; hlt" : : : "memory"); }
void exchange_gs(void) { __asm__ __volatile__("swapgs" : : : "memory"); }
u64 flags(void) { u64 v; __asm__ __volatile__("# pushed as one word, popped as another\n\tpushfq\n\tpopq %[v]" : [v] "=r"(v)); return v; }

void *copy(void *to, const void *from, u64 n)
{
	void *d = to;
	u64 rest = n;
	__asm__ __volatile__("rep; movsb" : "+D"(d), "+S"(from), "+c"(rest) : : "memory");
	return to;
}
void clear(u8 *to, long n) { __asm__ __volatile__("rep; stosb" : "+c"(n), "+D"(to) : "a"(0) : "memory"); }
