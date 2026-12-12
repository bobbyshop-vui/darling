# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/tools/codesign/tests
# Build directory: /home/bobby/darling/build-cross/src/codesign-tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(codesign_signature "/home/bobby/darling/build-cross/src/codesign-tests/codesign-signature-check" "/home/bobby/darling/src/external/darlingserver/tests/fixtures/codesign")
set_tests_properties(codesign_signature PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/tools/codesign/tests/CMakeLists.txt;13;add_test;/home/bobby/darling/src/tools/codesign/tests/CMakeLists.txt;0;")
add_test(codesign_rules "/home/bobby/darling/build-cross/src/codesign-tests/codesign-rules-check")
set_tests_properties(codesign_rules PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/tools/codesign/tests/CMakeLists.txt;17;add_test;/home/bobby/darling/src/tools/codesign/tests/CMakeLists.txt;0;")
