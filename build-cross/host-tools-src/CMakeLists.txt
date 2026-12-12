
	cmake_minimum_required(VERSION 3.13)
	project(host_tools C CXX)
	add_subdirectory("/home/bobby/darling/src/external/cctools-port/cctools/ld64/src" ld64)
	add_subdirectory("/home/bobby/darling/src/external/cctools-port/cctools/ar" ar)
	add_subdirectory("/home/bobby/darling/src/external/cctools-port/cctools/misc" misc)
	add_subdirectory("/home/bobby/darling/src/buildtools" buildtools)
	add_subdirectory("/home/bobby/darling/src/libelfloader/wrapgen" wrapgen)
	add_executable(rtsig "/home/bobby/darling/src/startup/rtsig.c")
	