# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/libelfloader/wrapgen
# Build directory: /home/bobby/darling/build-sync/src/libelfloader/wrapgen
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(wrapgen_arm64_wrappers "/usr/bin/cmake" "-E" "env" "CC=/usr/lib64/ccache/clang" "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/wrapgen/arm64-wrappers.py" "--wrapgen" "/home/bobby/darling/build-sync/src/libelfloader/wrapgen/wrapgen" "--source-dir" "/home/bobby/darling")
set_tests_properties(wrapgen_arm64_wrappers PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/libelfloader/wrapgen/CMakeLists.txt;23;add_test;/home/bobby/darling/src/libelfloader/wrapgen/CMakeLists.txt;0;")
add_test(wrapgen_variadic_warning "/usr/bin/cmake" "-E" "env" "CC=/usr/lib64/ccache/clang" "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/wrapgen/variadic-warning.py" "--wrapgen" "/home/bobby/darling/build-sync/src/libelfloader/wrapgen/wrapgen")
set_tests_properties(wrapgen_variadic_warning PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/libelfloader/wrapgen/CMakeLists.txt;27;add_test;/home/bobby/darling/src/libelfloader/wrapgen/CMakeLists.txt;0;")
