# CMake generated Testfile for 
# Source directory: /home/bobby/darling/tests/adhoc-sign
# Build directory: /home/bobby/darling/build-cross/src/adhoc-sign-tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(adhoc_sign_fixtures "/usr/bin/cmake" "-DSIGN=/home/bobby/darling/build-cross/host-tools-build/buildtools/adhoc-sign" "-DCHECK=/home/bobby/darling/build-cross/src/adhoc-sign-tests/adhoc-sign-check" "-DFIXTURES=/home/bobby/darling/src/external/darlingserver/tests/fixtures/codesign" "-DWORK=/home/bobby/darling/build-cross/src/adhoc-sign-tests/fixtures" "-P" "/home/bobby/darling/tests/adhoc-sign/fixtures.cmake")
set_tests_properties(adhoc_sign_fixtures PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;9;add_test;/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;0;")
add_test(adhoc_sign_outputs "/home/bobby/darling/build-cross/src/adhoc-sign-tests/adhoc-sign-check" "/home/bobby/darling/build-cross/src/external/dyld/dyld" "/home/bobby/darling/build-cross/src/external/xnu/darling/src/libsystem_kernel/libsystem_kernel.dylib" "/home/bobby/darling/build-cross/src/launchd/support/launchctl")
set_tests_properties(adhoc_sign_outputs PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;21;add_test;/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;0;")
add_test(adhoc_sign_framework "/home/bobby/darling/build-cross/src/adhoc-sign-tests/adhoc-sign-check" "--expect-identifier=CoreFoundation" "/home/bobby/darling/build-cross/src/external/corefoundation/CoreFoundation")
set_tests_properties(adhoc_sign_framework PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;26;add_test;/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;0;")
add_test(adhoc_sign_installed "sh" "-c" "test -f \"\$1\" || exit 77; exec \"\$2\" --images-only --any-signer \"--files-from=\$1\"" "sh" "/home/bobby/darling/build-cross/install_manifest.txt" "/home/bobby/darling/build-cross/src/adhoc-sign-tests/adhoc-sign-check")
set_tests_properties(adhoc_sign_installed PROPERTIES  SKIP_RETURN_CODE "77" _BACKTRACE_TRIPLES "/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;35;add_test;/home/bobby/darling/tests/adhoc-sign/CMakeLists.txt;0;")
