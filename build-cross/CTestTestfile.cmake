# CMake generated Testfile for 
# Source directory: /home/bobby/darling
# Build directory: /home/bobby/darling/build-cross
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(gl_extension_name_match "sh" "/home/bobby/darling/tests/gl-extension-name-match-host.sh" "/home/bobby/darling" "")
set_tests_properties(gl_extension_name_match PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;279;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(x11_size_hint_conversion "sh" "/home/bobby/darling/tests/x11-size-hints-host.sh" "/home/bobby/darling" "")
set_tests_properties(x11_size_hint_conversion PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;283;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(sudo_parser "sh" "/home/bobby/darling/tests/sudo-host.sh" "/home/bobby/darling" "parser" "")
set_tests_properties(sudo_parser PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;288;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(sudo_cli "sh" "/home/bobby/darling/tests/sudo-host.sh" "/home/bobby/darling" "cli" "")
set_tests_properties(sudo_cli PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;291;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(swift_toolchain "/usr/bin/cmake" "-E" "env" "CMAKE=/usr/bin/cmake" "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/swift-toolchain.py")
set_tests_properties(swift_toolchain PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;299;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(install_symlink "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/install-symlink.py")
set_tests_properties(install_symlink PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;302;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(android_layout "/usr/bin/cmake" "-P" "/home/bobby/darling/tests/android-layout.cmake")
set_tests_properties(android_layout PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;304;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(architecture "/usr/bin/cmake" "-P" "/home/bobby/darling/tests/architecture.cmake")
set_tests_properties(architecture PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;306;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(darling_unit "/usr/bin/cmake" "-P" "/home/bobby/darling/tests/darling-unit.cmake")
set_tests_properties(darling_unit PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;308;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(debian_packaging "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/debian-packaging.py")
set_tests_properties(debian_packaging PROPERTIES  SKIP_RETURN_CODE "77" _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;310;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(rpm_packaging "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/rpm-packaging.py")
set_tests_properties(rpm_packaging PROPERTIES  SKIP_RETURN_CODE "77" _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;314;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(target_conditionals "sh" "/home/bobby/darling/tests/headers/target-conditionals.sh" "/home/bobby/darling")
set_tests_properties(target_conditionals PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;318;add_test;/home/bobby/darling/CMakeLists.txt;0;")
add_test(carboncore_folders_header "sh" "/home/bobby/darling/tests/headers/carboncore-folders-header.sh" "/home/bobby/darling/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk")
set_tests_properties(carboncore_folders_header PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/CMakeLists.txt;320;add_test;/home/bobby/darling/CMakeLists.txt;0;")
subdirs("tests/quicktime")
subdirs("src")
