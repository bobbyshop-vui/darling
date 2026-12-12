# CMake generated Testfile for 
# Source directory: /home/bobby/darling/tests/quicktime
# Build directory: /home/bobby/darling/build-cross/tests/quicktime
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(quicktime_native "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/quicktime/native.py")
set_tests_properties(quicktime_native PROPERTIES  TIMEOUT "120" _BACKTRACE_TRIPLES "/home/bobby/darling/tests/quicktime/CMakeLists.txt;15;add_test;/home/bobby/darling/tests/quicktime/CMakeLists.txt;0;")
add_test(quicktime_native_runner_timeout "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/quicktime/native.py" "--self-test-timeout")
set_tests_properties(quicktime_native_runner_timeout PROPERTIES  TIMEOUT "10" _BACKTRACE_TRIPLES "/home/bobby/darling/tests/quicktime/CMakeLists.txt;19;add_test;/home/bobby/darling/tests/quicktime/CMakeLists.txt;0;")
