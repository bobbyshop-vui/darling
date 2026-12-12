# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/external/libtrace
# Build directory: /home/bobby/darling/build-cross/src/external/libtrace
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(libtrace_host_decode "sh" "/home/bobby/darling/src/external/libtrace/tests/host/run.sh")
set_tests_properties(libtrace_host_decode PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/external/libtrace/CMakeLists.txt;43;add_test;/home/bobby/darling/src/external/libtrace/CMakeLists.txt;0;")
add_test(libtrace_host_compose "sh" "/home/bobby/darling/src/external/libtrace/tests/host/run-compose.sh")
set_tests_properties(libtrace_host_compose PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/external/libtrace/CMakeLists.txt;44;add_test;/home/bobby/darling/src/external/libtrace/CMakeLists.txt;0;")
add_test(libtrace_host_os_log_create "sh" "/home/bobby/darling/src/external/libtrace/tests/host/run-create.sh")
set_tests_properties(libtrace_host_os_log_create PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/external/libtrace/CMakeLists.txt;47;add_test;/home/bobby/darling/src/external/libtrace/CMakeLists.txt;0;")
add_test(libtrace_host_os_log_stderr "sh" "/home/bobby/darling/src/external/libtrace/tests/host/run-stderr.sh")
set_tests_properties(libtrace_host_os_log_stderr PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/external/libtrace/CMakeLists.txt;50;add_test;/home/bobby/darling/src/external/libtrace/CMakeLists.txt;0;")
add_test(libtrace_host_os_log_levels "sh" "/home/bobby/darling/src/external/libtrace/tests/host/run-levels.sh")
set_tests_properties(libtrace_host_os_log_levels PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/external/libtrace/CMakeLists.txt;53;add_test;/home/bobby/darling/src/external/libtrace/CMakeLists.txt;0;")
