# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/external/dyld
# Build directory: /home/bobby/darling/build-cross/src/external/dyld
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(dyld_host_tests "sh" "/home/bobby/darling/src/external/dyld/darling/tests/run-host-tests.sh")
set_tests_properties(dyld_host_tests PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/external/dyld/CMakeLists.txt;264;add_test;/home/bobby/darling/src/external/dyld/CMakeLists.txt;0;")
