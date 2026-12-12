# CMake generated Testfile for 
# Source directory: /home/bobby/darling/tools/macfork
# Build directory: /home/bobby/darling/build-cross/src/macfork
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(macfork "/home/linuxbrew/.linuxbrew/bin/python3.14" "-I" "/home/bobby/darling/tools/macfork/tests/macfork_test.py" "/home/bobby/darling/build-cross/src/macfork/macfork" "containers" "/home/bobby/darling/build-cross/src/macfork/libmacfork_xattr_shim.so")
set_tests_properties(macfork PROPERTIES  SKIP_RETURN_CODE "77" TIMEOUT "120" _BACKTRACE_TRIPLES "/home/bobby/darling/tools/macfork/CMakeLists.txt;29;add_test;/home/bobby/darling/tools/macfork/CMakeLists.txt;0;")
add_test(macfork_rez "/home/linuxbrew/.linuxbrew/bin/python3.14" "-I" "/home/bobby/darling/tools/macfork/tests/macfork_test.py" "/home/bobby/darling/build-cross/src/macfork/macfork" "rez" "")
set_tests_properties(macfork_rez PROPERTIES  SKIP_RETURN_CODE "77" TIMEOUT "120" _BACKTRACE_TRIPLES "/home/bobby/darling/tools/macfork/CMakeLists.txt;43;add_test;/home/bobby/darling/tools/macfork/CMakeLists.txt;0;")
