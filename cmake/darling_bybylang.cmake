# Builds a Darling library whose implementation is written in bybylang (a Nim-based DSL).
#
# The compiler is C: tools/bybylang/bybylang.c, an ordinary host executable built the way
# src/buildtools builds its generators. Nothing is downloaded and no extra toolchain is
# needed — the build requires no Nim at all. The compiler carries the MIT licence of the
# BybyLang project; see tools/bybylang/VENDORED.md for where it comes from.
#
# A bybylang program becomes a Darling shared library in three steps:
#
#   1. bybylang turns the .bybylang source into C. That is a build rule: it runs
#      bybylang-compiler over the source and re-runs when either the compiler or the source
#      changes. Nothing about the bybylang pipeline runs at configure time.
#   2. Darling's toolchain compiles that C and links the library, exactly as for a C source.
#   3. The library is installed under the requested path.
#
# The compiler has no GPU backend, session API or kernel sources, and the generated C needs
# nothing but libc: a bybylang library is the size of a C one rather than carrying a runtime
# of its own.

set(DARLING_BYBYLANG_SOURCE_DIR "${CMAKE_SOURCE_DIR}/tools/bybylang")
if (NOT EXISTS "${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.c")
	message(FATAL_ERROR
		"bybylang: the compiler source is missing at ${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.c.")
endif ()

# The compiler itself: a host executable, built at build time and never installed.
add_executable(bybylang-compiler "${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.c")

# Everything the generated C resolves its includes through.
set(_byby_include_opts "")
set(DARLING_BYBYLANG_INCLUDES
	# Foundation's headers reach Apple events through CoreServices
	"${CMAKE_SOURCE_DIR}/src/frameworks/CoreServices/include")
foreach (_byby_inc IN LISTS DARLING_BYBYLANG_INCLUDES)
	list(APPEND _byby_include_opts "-I" "${_byby_inc}")
endforeach ()

# darling_bybylang_library(<name>
#     SOURCE <file.bybylang>
#     [INSTALL_NAME <install path>]
#     [LIBRARIES <targets and files>]
#     [INSTALL <dir>])
#
# Builds <name> from a bybylang program and installs it into the image under <dir>.
macro(darling_bybylang_library name)
	cmake_parse_arguments(_b "" "SOURCE;INSTALL;INSTALL_NAME" "LIBRARIES" ${ARGN})
	if (NOT _b_SOURCE)
		message(FATAL_ERROR "darling_bybylang_library(${name}): SOURCE is required")
	endif ()

	get_filename_component(_stem "${_b_SOURCE}" NAME_WE)
	set(_gen "${CMAKE_CURRENT_BINARY_DIR}/bybylang-${name}")
	set(_byby_out "${_gen}/${_stem}.c")
	set(_byby_src "${CMAKE_CURRENT_SOURCE_DIR}/${_b_SOURCE}")

	# 1. bybylang -> C, as a build rule. The output name is fixed, so nothing has to be
	#    probed at configure time, and editing either input rebuilds the file.
	add_custom_command(
		OUTPUT "${_byby_out}"
		COMMAND "${CMAKE_COMMAND}" -E make_directory "${_gen}"
		COMMAND $<TARGET_FILE:bybylang-compiler> "${_byby_src}" -o "${_byby_out}"
		DEPENDS bybylang-compiler "${_byby_src}"
		COMMENT "bybylang: ${_b_SOURCE}"
		VERBATIM)

	# 2. The generated C, compiled for the Darwin target and linked by the tree's own toolchain.
	#
	# One slice only: the object is produced for x86_64 here and that is what the link step
	# below expects, so this does not go through add_darling_library(), which builds every
	# configured slice.
	set(_sdk "${CMAKE_SOURCE_DIR}/${DARLING_SDK_RELATIVE_PATH}")
	set(_byby_o "${_gen}/obj/${_stem}.o")
	add_custom_command(
		OUTPUT "${_byby_o}"
		COMMAND "${CMAKE_COMMAND}" -E make_directory "${_gen}/obj"
		COMMAND "${CMAKE_C_COMPILER}" -target x86_64-apple-darwin20 -isysroot "${_sdk}"
			-Wno-nullability-completeness -Wno-deprecated-declarations -Wno-availability
			-Wno-expansion-to-defined -Wno-elaborated-enum-base -Wno-undef-prefix
			-I "${_gen}" ${_byby_include_opts}
			-c "${_byby_out}" -o "${_byby_o}"
		DEPENDS "${_byby_out}"
		COMMENT "bybylang: ${_stem}.c"
		VERBATIM)
	set_source_files_properties("${_byby_o}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)

	set(_byby_install_name "/usr/lib/lib${name}.dylib")
	if (_b_INSTALL_NAME)
		set(_byby_install_name "${_b_INSTALL_NAME}")
	endif ()

	add_library(${name} SHARED "${_byby_o}")
	# The input is an object the rules above produce, so no source names the language.
	set_target_properties(${name} PROPERTIES
		SUFFIX ".dylib"
		PREFIX "lib"
		NO_SONAME TRUE
		LINKER_LANGUAGE C)
	set_property(TARGET ${name} APPEND_STRING PROPERTY
		LINK_FLAGS " ${CMAKE_SHARED_LINKER_FLAGS} -nostdlib")
	set_property(TARGET ${name} APPEND_STRING PROPERTY
		LINK_FLAGS " -Wl,-dylib_install_name,${_byby_install_name} ")
	set_property(TARGET ${name} APPEND_STRING PROPERTY
		LINK_FLAGS " -Wl,-compatibility_version,1.0.0 -Wl,-current_version,1.0.0 ")
	use_ld64(${name})
	target_link_libraries(${name} ${_b_LIBRARIES})

	if (_b_INSTALL)
		install(TARGETS ${name} DESTINATION "${_b_INSTALL}")
	endif ()
endmacro()
