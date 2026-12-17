# Builds a Darling library whose implementation is written in bybylang (a Nim-based DSL).
#
# The compiler is C: tools/bybylang/bybylang.c is built with the host C compiler and run on
# the .bybylang source to produce C, which Darling's own toolchain compiles exactly like any
# other C source. Nothing is downloaded and no extra toolchain is needed — the build requires
# no Nim at all. The compiler carries the MIT licence of the BybyLang project; see
# tools/bybylang/VENDORED.md for where it comes from.
#
# A bybylang program becomes a Darling shared library in three steps:
#
#   1. bybylang turns the .bybylang source into C, at configure time, so the list of files to
#      compile exists before the target is declared.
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

# Re-run configure when the compiler itself changes.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
	"${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.c")

set(DARLING_BYBYLANG_COMPILER "${CMAKE_BINARY_DIR}/bybylang-tools/bybylang" CACHE FILEPATH
	"The bybylang compiler the build uses")
get_filename_component(_byby_compiler_dir "${DARLING_BYBYLANG_COMPILER}" DIRECTORY)
file(MAKE_DIRECTORY "${_byby_compiler_dir}")
if (NOT EXISTS "${DARLING_BYBYLANG_COMPILER}"
		OR "${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.c" IS_NEWER_THAN "${DARLING_BYBYLANG_COMPILER}")
	execute_process(
		COMMAND "${CMAKE_C_COMPILER}" -O2 -o "${DARLING_BYBYLANG_COMPILER}"
			"${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.c"
		RESULT_VARIABLE _byby_result
		OUTPUT_VARIABLE _byby_output
		ERROR_VARIABLE _byby_output)
	if (NOT _byby_result EQUAL 0)
		message(FATAL_ERROR "bybylang: building the in-tree compiler failed.\n${_byby_output}")
	endif ()
endif ()
message(STATUS "bybylang: ${DARLING_BYBYLANG_COMPILER}")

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

	# 1. bybylang -> C, at configure time so the file list exists before the target.
	file(MAKE_DIRECTORY "${_gen}")
	execute_process(
		COMMAND "${DARLING_BYBYLANG_COMPILER}" "${CMAKE_CURRENT_SOURCE_DIR}/${_b_SOURCE}"
			-o "${_byby_out}"
		WORKING_DIRECTORY "${_gen}"
		RESULT_VARIABLE _byby_result
		OUTPUT_VARIABLE _byby_output
		ERROR_VARIABLE _byby_output)
	if (NOT EXISTS "${_byby_out}")
		message(FATAL_ERROR
			"bybylang: ${_b_SOURCE} produced no C (compiler exit ${_byby_result}):\n${_byby_output}")
	endif ()

	file(GLOB _byby_c "${_gen}/*.c")
	if (NOT _byby_c)
		message(FATAL_ERROR "bybylang: no C was generated for ${_b_SOURCE}")
	endif ()

	# 2. The generated C, compiled for the Darwin target and linked by the tree's own toolchain.
	#
	# One slice only: the object is produced for x86_64 here and that is what the link step
	# below expects, so this does not go through add_darling_library(), which builds every
	# configured slice.
	set(_sdk "${CMAKE_SOURCE_DIR}/${DARLING_SDK_RELATIVE_PATH}")
	set(_byby_objs "")
	set(_byby_index 0)
	foreach (_byby_c_file IN LISTS _byby_c)
		get_filename_component(_byby_c_name "${_byby_c_file}" NAME_WE)
		# The index keeps two generated files that share a stem from colliding once the
		# extension is gone (the rule above globs every .c in the directory).
		math(EXPR _byby_index "${_byby_index} + 1")
		set(_byby_o "${_gen}/obj/${_byby_index}-${_byby_c_name}.o")
		add_custom_command(
			OUTPUT "${_byby_o}"
			COMMAND "${CMAKE_COMMAND}" -E make_directory "${_gen}/obj"
			COMMAND "${CMAKE_C_COMPILER}" -target x86_64-apple-darwin20 -isysroot "${_sdk}"
				-Wno-nullability-completeness -Wno-deprecated-declarations -Wno-availability
				-Wno-expansion-to-defined -Wno-elaborated-enum-base -Wno-undef-prefix
				-I "${_gen}" ${_byby_include_opts}
				-c "${_byby_c_file}" -o "${_byby_o}"
			DEPENDS "${_byby_c_file}"
			COMMENT "bybylang: ${_byby_c_name}.c")
		list(APPEND _byby_objs "${_byby_o}")
	endforeach ()

	set(_byby_install_name "/usr/lib/lib${name}.dylib")
	if (_b_INSTALL_NAME)
		set(_byby_install_name "${_b_INSTALL_NAME}")
	endif ()

	add_library(${name} SHARED ${_byby_objs})
	# The inputs are objects the rules above produce, so no source names the language.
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
