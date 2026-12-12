project(bsdln)

add_executable(bsdln
	ln.c
)
# Bionic has strlcpy() in libc and no libbsd
if (NOT DARLING_ANDROID_HOST)
	# LOCAL (not for upstream): the glibc here has strlcpy(), so libbsd is not needed.
	if (NOT DARLING_HOST_HAS_STRLCPY)
		find_package(PkgConfig REQUIRED)
		pkg_check_modules(BSDLN_LIBBSD REQUIRED IMPORTED_TARGET libbsd)
		target_link_libraries(bsdln PRIVATE PkgConfig::BSDLN_LIBBSD)
	endif()
endif()
