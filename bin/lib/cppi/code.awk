# c-options-cpp-1223 (the reader's CP2): a C++ file's text with its comments, string literals and character literals left out, for
# the run lists' and the run route's greps of a program's own words (bin/lib/cppi/lists.bash's cppi_opts, bin/lib/cppi/route.bash's
# cppi_run_refusal): a comment or a string that names __OPTIMIZE__ or pthread is not the program using it. Each comment becomes
# one space (its newlines kept, so lines stay lines), each literal its quotes alone ("" or ''); a raw string R"d(...)d" is one
# literal; a ' inside a number (C++14's digit separator, 1'000) is not a quote; an #include line keeps its header's name.
# Phases 1 and 2 (a backslash-newline splice) are not undone: a // comment spliced to the next line ends at its line here.

function lit(q, s,   re) { # the length of a literal's rest s after its opening quote q, through its closing quote (or the line)
  re = (q == "\"") ? "^([^\"\\\\]|\\\\.)*\"" : "^([^'\\\\]|\\\\.)*'"
  return match(s, re) ? RLENGTH : length(s)
}

{
  line = $0; out = ""
  if (inblk) {
    k = index(line, "*/"); if (k == 0) { print ""; next }
    out = " "; line = substr(line, k + 2); inblk = 0
  } else if (inraw != "") {
    k = index(line, inraw); if (k == 0) { print ""; next }
    out = "\"\""; line = substr(line, k + length(inraw)); inraw = ""
  } else if (line ~ /^[ \t]*#[ \t]*include/) { print line; next }
  while (match(line, /\/\/|\/\*|["']/)) {
    pre = substr(line, 1, RSTART - 1); t = substr(line, RSTART, RLENGTH); line = substr(line, RSTART + RLENGTH)
    out = out pre
    if (t == "//") { line = ""; out = out " "; break }
    if (t == "/*") {
      k = index(line, "*/"); out = out " "
      if (k == 0) { inblk = 1; line = ""; break }
      line = substr(line, k + 2); continue
    }
    if (t == "'" && match(out, /[A-Za-z0-9_.']+$/) && substr(out, RSTART, 1) ~ /[0-9.]/) { out = out t; continue }
    if (t == "\"" && out ~ /(^|[^A-Za-z0-9_])(u8|[uUL])?R$/ && (k = index(line, "(")) > 0 && k <= 17) {
      d = ")" substr(line, 1, k - 1) "\""; line = substr(line, k + 1); out = out "\"\""
      k = index(line, d); if (k == 0) { inraw = d; line = ""; break }
      line = substr(line, k + length(d)); continue
    }
    k = lit(t, line); out = out t t; line = substr(line, k + 1)
  }
  print out line
}
