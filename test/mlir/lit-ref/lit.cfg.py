# -*- Python -*-
# The reference run's minimal site config (queue 631, A2): llvm/test/lit.cfg.py's parts that reach llvm/test/FileCheck
# (the suites' format and suffixes, use_default_substitutions, the ansi-escapes feature and %{reveal-ansi-escapes}) with the
# tools directory of the VM's LLVM 23.1.7 in place of a build tree's. Everything else of lit.cfg.py concerns other suites.
import os
import sys
import platform
import lit.util
import lit.formats
import lit.llvm
from lit.llvm import llvm_config

config.name = "LLVM"
config.test_format = lit.formats.ShTest(False)
config.suffixes = [".ll", ".c", ".test", ".txt", ".s", ".mir", ".yaml", ".spv"]
config.excludes = ["Inputs", "CMakeLists.txt", "README.txt", "LICENSE.txt"]
config.test_source_root = os.path.dirname(__file__)
config.test_exec_root = os.path.join(os.path.dirname(__file__), "..", "out")
config.llvm_tools_dir = "/usr/lib/llvm23/bin"
config.host_triple = config.target_triple = "x86_64-unknown-linux-gnu"   # the host features of test/mlir/lit-host-features.edn
lit.llvm.initialize(lit_config, config)
config.available_features.add("host-byteorder-" + sys.byteorder + "-endian")
config.available_features.add("target-byteorder-little-endian")
llvm_config = lit.llvm.llvm_config
llvm_config.with_environment("PATH", config.llvm_tools_dir, append_path=True)
llvm_config.with_system_environment(["HOME", "INCLUDE", "LIB", "TMP", "TEMP"])
llvm_config.use_default_substitutions()
# ANSI escape sequences.
#
# For example:
#
#   REQUIRES: ansi-escapes
#   RUN: some-cmd -color 2>&1 | %{reveal-ansi-escapes} | FileCheck %s
#   CHECK: Once in a <blue>blue moon<reset>, I'm <green>green with envy<reset>.
if platform.system() not in ["Windows"]:
    config.available_features.add("ansi-escapes")
    # It is not clear that the escape sequence \x1b is portable across sed
    # implementations, but that is ok because python substitutes the raw
    # character here.
    config.substitutions.append(
        (
            "%{reveal-ansi-escapes}",
            "sed "
            # Foreground colors.
            "-e 's/\x1b\\[0;30m/<black>/g' "
            "-e 's/\x1b\\[0;31m/<red>/g' "
            "-e 's/\x1b\\[0;32m/<green>/g' "
            "-e 's/\x1b\\[0;33m/<yellow>/g' "
            "-e 's/\x1b\\[0;34m/<blue>/g' "
            "-e 's/\x1b\\[0;35m/<magenta>/g' "
            "-e 's/\x1b\\[0;36m/<cyan>/g' "
            "-e 's/\x1b\\[0;37m/<white>/g' "
            "-e 's/\x1b\\[0;90m/<bright-black>/g' "
            "-e 's/\x1b\\[0;91m/<bright-red>/g' "
            "-e 's/\x1b\\[0;92m/<bright-green>/g' "
            "-e 's/\x1b\\[0;93m/<bright-yellow>/g' "
            "-e 's/\x1b\\[0;94m/<bright-blue>/g' "
            "-e 's/\x1b\\[0;95m/<bright-magenta>/g' "
            "-e 's/\x1b\\[0;96m/<bright-cyan>/g' "
            "-e 's/\x1b\\[0;97m/<bright-white>/g' "
            # Bold foreground colors.
            "-e 's/\x1b\\[0;1;30m/<bold-black>/g' "
            "-e 's/\x1b\\[0;1;31m/<bold-red>/g' "
            "-e 's/\x1b\\[0;1;32m/<bold-green>/g' "
            "-e 's/\x1b\\[0;1;33m/<bold-yellow>/g' "
            "-e 's/\x1b\\[0;1;34m/<bold-blue>/g' "
            "-e 's/\x1b\\[0;1;35m/<bold-magenta>/g' "
            "-e 's/\x1b\\[0;1;36m/<bold-cyan>/g' "
            "-e 's/\x1b\\[0;1;37m/<bold-white>/g' "
            "-e 's/\x1b\\[0;1;90m/<bold-bright-black>/g' "
            "-e 's/\x1b\\[0;1;91m/<bold-bright-red>/g' "
            "-e 's/\x1b\\[0;1;92m/<bold-bright-green>/g' "
            "-e 's/\x1b\\[0;1;93m/<bold-bright-yellow>/g' "
            "-e 's/\x1b\\[0;1;94m/<bold-bright-blue>/g' "
            "-e 's/\x1b\\[0;1;95m/<bold-bright-magenta>/g' "
            "-e 's/\x1b\\[0;1;96m/<bold-bright-cyan>/g' "
            "-e 's/\x1b\\[0;1;97m/<bold-bright-white>/g' "
            # Background colors.
            "-e 's/\x1b\\[0;40m/<bg-black>/g' "
            "-e 's/\x1b\\[0;41m/<bg-red>/g' "
            "-e 's/\x1b\\[0;42m/<bg-green>/g' "
            "-e 's/\x1b\\[0;43m/<bg-yellow>/g' "
            "-e 's/\x1b\\[0;44m/<bg-blue>/g' "
            "-e 's/\x1b\\[0;45m/<bg-magenta>/g' "
            "-e 's/\x1b\\[0;46m/<bg-cyan>/g' "
            "-e 's/\x1b\\[0;47m/<bg-white>/g' "
            "-e 's/\x1b\\[0;100m/<bg-bright-black>/g' "
            "-e 's/\x1b\\[0;101m/<bg-bright-red>/g' "
            "-e 's/\x1b\\[0;102m/<bg-bright-green>/g' "
            "-e 's/\x1b\\[0;103m/<bg-bright-yellow>/g' "
            "-e 's/\x1b\\[0;104m/<bg-bright-blue>/g' "
            "-e 's/\x1b\\[0;105m/<bg-bright-magenta>/g' "
            "-e 's/\x1b\\[0;106m/<bg-bright-cyan>/g' "
            "-e 's/\x1b\\[0;107m/<bg-bright-white>/g' "
            # Bold background colors.
            "-e 's/\x1b\\[0;1;40m/<bg-bold-black>/g' "
            "-e 's/\x1b\\[0;1;41m/<bg-bold-red>/g' "
            "-e 's/\x1b\\[0;1;42m/<bg-bold-green>/g' "
            "-e 's/\x1b\\[0;1;43m/<bg-bold-yellow>/g' "
            "-e 's/\x1b\\[0;1;44m/<bg-bold-blue>/g' "
            "-e 's/\x1b\\[0;1;45m/<bg-bold-magenta>/g' "
            "-e 's/\x1b\\[0;1;46m/<bg-bold-cyan>/g' "
            "-e 's/\x1b\\[0;1;47m/<bg-bold-white>/g' "
            "-e 's/\x1b\\[0;1;100m/<bg-bold-bright-black>/g' "
            "-e 's/\x1b\\[0;1;101m/<bg-bold-bright-red>/g' "
            "-e 's/\x1b\\[0;1;102m/<bg-bold-bright-green>/g' "
            "-e 's/\x1b\\[0;1;103m/<bg-bold-bright-yellow>/g' "
            "-e 's/\x1b\\[0;1;104m/<bg-bold-bright-blue>/g' "
            "-e 's/\x1b\\[0;1;105m/<bg-bold-bright-magenta>/g' "
            "-e 's/\x1b\\[0;1;106m/<bg-bold-bright-cyan>/g' "
            "-e 's/\x1b\\[0;1;107m/<bg-bold-bright-white>/g' "
            # Misc.
            "-e 's/\x1b\\[1m/<bold>/g' "
            "-e 's/\x1b\\[7m/<reverse>/g' "
            "-e 's/\x1b\\[0m/<reset>/g' "
            # Reveal any sequence we missed above.
            "-e 's/\x1b/<esc>/g' ",
        )
    )

