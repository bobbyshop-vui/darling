# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/frameworks/Carbon/Classic
# Build directory: /home/bobby/darling/build-cross/src/classic-image-tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(classic_image "sh" "-c" "echo 'skipped: the Multiversal submodule src/external/multiversal is not checked out'; exit 77")
set_tests_properties(classic_image PROPERTIES  SKIP_RETURN_CODE "77" _BACKTRACE_TRIPLES "/home/bobby/darling/src/frameworks/Carbon/Classic/CMakeLists.txt;17;add_test;/home/bobby/darling/src/frameworks/Carbon/Classic/CMakeLists.txt;0;")
