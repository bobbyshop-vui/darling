# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/DiskImageMounter
# Build directory: /home/bobby/darling/build-cross/src/DiskImageMounter
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(desktop_integration "/home/linuxbrew/.linuxbrew/bin/python3.14" "/home/bobby/darling/tests/desktop-integration.py" "/home/bobby/darling/build-cross" "/usr/local")
set_tests_properties(desktop_integration PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/DiskImageMounter/CMakeLists.txt;43;add_test;/home/bobby/darling/src/DiskImageMounter/CMakeLists.txt;0;")
