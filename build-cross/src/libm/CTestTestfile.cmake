# CMake generated Testfile for 
# Source directory: /home/bobby/darling/src/libm
# Build directory: /home/bobby/darling/build-cross/src/libm
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(libm_signbit_header "/usr/bin/cmake" "-DCOMPILER=/usr/lib64/ccache/clang" "-DSDK=/home/bobby/darling/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk" "-DPROBE=/home/bobby/darling/tests/libm/signbit_probe.c" "-DWORK_DIR=/home/bobby/darling/build-cross/src/libm/signbit_header" "-P" "/home/bobby/darling/tests/libm/signbit_header.cmake")
set_tests_properties(libm_signbit_header PROPERTIES  _BACKTRACE_TRIPLES "/home/bobby/darling/src/libm/CMakeLists.txt;481;add_test;/home/bobby/darling/src/libm/CMakeLists.txt;0;")
