# Builds a Darling library whose implementation is written in bybylang (a Nim-based DSL).
#
# The compiler sources are vendored in-tree under tools/bybylang/compiler/ (MIT, see the
# LICENSE and VENDORED.md there); nothing is downloaded or cloned at configure time, and
# Darling does not depend on an external compiler repository. Nim itself is a host
# prerequisite: configure looks for the `nim` executable on PATH (or DARLING_NIM) and
# stops with a clear error when it is missing, instead of fetching a toolchain.
#
# The bybylang components are part of every build: there is no switch to disable them, because
# Network.framework's endpoint parser is built this way too. A system Nim is therefore a build
# prerequisite, like the C toolchain itself.
#
# A bybylang program becomes a Darling shared library in three steps:
#
#   1. bybylang emits the Nim it generates (--emit-nim), with --no-bybylang-runtime so the module
#      carries no bybylang runtime import. It also compiles that Nim with the host toolchain, which
#      fails for a program that names Darwin-only APIs, so only the emitted file is used and the
#      compilation result is not what is checked.
#   2. Nim turns it into C for the Darwin target (--compileOnly --os:macosx): Nim's own code
#      generation, without running a C compiler of its own.
#   3. Darling's toolchain compiles that C and links the library, exactly as for a C source.
#
# The compiler in tools/bybylang/compiler has no GPU backend, session API or kernel sources, so the
# generated code needs no Metal or Vulkan: a bybylang library still carries Nim's own runtime and is
# a few megabytes, not a few kilobytes. That is why a bybylang implementation is a variant next to
# the C one, not a replacement.
#
# The generated C is produced at configure time: its file names come from Nim's nimcache, so the
# list has to exist before the target is declared.

# Nim is a host prerequisite: take DARLING_NIM when given, else the `nim` on PATH.
# There is deliberately no download fallback; the error names the missing tool so the
# packager/user installs it (see the OS install docs) instead of the build fetching one.
if (NOT DARLING_NIM)
	find_program(DARLING_NIM nim
		HINTS ENV NIM_HOME
		PATH_SUFFIXES bin)
endif ()
if (NOT DARLING_NIM)
	message(FATAL_ERROR
		"bybylang: Nim was not found. Install Nim (https://nim-lang.org/install.html) "
		"or pass -DDARLING_NIM=/path/to/nim.")
endif ()

# The vendored compiler is a Nim 2.0.0-or-newer program; check the version that is actually there.
set(_byby_nim_ok FALSE)
execute_process(COMMAND "${DARLING_NIM}" --version
	OUTPUT_VARIABLE _byby_nim_version_output
	ERROR_VARIABLE _byby_nim_version_error
	RESULT_VARIABLE _byby_nim_version_result
	OUTPUT_STRIP_TRAILING_WHITESPACE)
if (_byby_nim_version_result EQUAL 0 AND
		_byby_nim_version_output MATCHES "Nim Compiler Version ([0-9]+\\.[0-9]+\\.[0-9]+)")
	if (NOT CMAKE_MATCH_1 VERSION_LESS "2.0.0")
		set(_byby_nim_ok TRUE)
	endif ()
endif ()
if (NOT _byby_nim_ok)
	message(FATAL_ERROR
		"bybylang: Nim 2.0.0 or newer is required, but '${DARLING_NIM}' reports "
		"'${_byby_nim_version_output}'. Install Nim (https://nim-lang.org/install.html) "
		"or pass -DDARLING_NIM=/path/to/nim.")
endif ()
set(DARLING_NIM "${DARLING_NIM}" CACHE FILEPATH "The Nim the build uses" FORCE)

# The compiler is built from the vendored sources at configure time into the build tree.
set(DARLING_BYBYLANG_SOURCE_DIR "${CMAKE_SOURCE_DIR}/tools/bybylang/compiler")
if (NOT EXISTS "${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.nim")
	message(FATAL_ERROR
		"bybylang: vendored compiler sources are missing at ${DARLING_BYBYLANG_SOURCE_DIR} "
		"(tools/bybylang/compiler).")
endif ()
set(DARLING_BYBYLANG_COMPILER "${CMAKE_BINARY_DIR}/bybylang-tools/bybylang" CACHE FILEPATH
	"The bybylang compiler the build uses")
get_filename_component(_byby_compiler_dir "${DARLING_BYBYLANG_COMPILER}" DIRECTORY)
file(MAKE_DIRECTORY "${_byby_compiler_dir}")
set(_byby_compiler_cache "${_byby_compiler_dir}/nimcache")
if (NOT EXISTS "${DARLING_BYBYLANG_COMPILER}")
	execute_process(
		COMMAND "${DARLING_NIM}" c -d:release --hints:off --warnings:off
			--nimcache:${_byby_compiler_cache}
			-o:${DARLING_BYBYLANG_COMPILER}
			"${DARLING_BYBYLANG_SOURCE_DIR}/bybylang.nim"
		RESULT_VARIABLE _byby_result
		OUTPUT_VARIABLE _byby_output
		ERROR_VARIABLE _byby_output)
	if (NOT _byby_result EQUAL 0)
		message(FATAL_ERROR
			"bybylang: building the vendored compiler with ${DARLING_NIM} failed.\n${_byby_output}")
	endif ()
endif ()

# The lib/ directory of the Nim installation that owns DARLING_NIM (through PATH shims such
# as ~/.nimble/bin/nim, resolve the real toolchain directory holding lib/nimbase.h).
set(DARLING_NIM_LIB_DIR "")
get_filename_component(_byby_nim_real "${DARLING_NIM}" REALPATH)
get_filename_component(_byby_nim_bindir "${_byby_nim_real}" DIRECTORY)
get_filename_component(_byby_nim_root "${_byby_nim_bindir}" DIRECTORY)
if (EXISTS "${_byby_nim_root}/lib/nimbase.h")
	set(DARLING_NIM_LIB_DIR "${_byby_nim_root}/lib")
elseif (EXISTS "${_byby_nim_root}/lib/headers/nimbase.h")
	set(DARLING_NIM_LIB_DIR "${_byby_nim_root}/lib/headers")
elseif (EXISTS "${_byby_nim_root}/lib/include/nimbase.h")
	set(DARLING_NIM_LIB_DIR "${_byby_nim_root}/lib/include")
else ()
	# choosenim/nimble shims (~/.nimble/bin/nim) are small launchers, not the toolchain
	# itself; the real installation sits under ~/.choosenim/toolchains/nim-<ver>/lib.
	file(GLOB _byby_choosenim_libs "$ENV{HOME}/.choosenim/toolchains/nim-*/lib/nimbase.h")
	if (_byby_choosenim_libs)
		list(GET _byby_choosenim_libs 0 _byby_nimbase)
		get_filename_component(DARLING_NIM_LIB_DIR "${_byby_nimbase}" DIRECTORY)
		# Prefer the toolchain whose nim binary matches DARLING_NIM's version when several exist.
		foreach (_candidate IN LISTS _byby_choosenim_libs)
			get_filename_component(_lib_dir "${_candidate}" DIRECTORY)
			get_filename_component(_tc_root "${_lib_dir}" DIRECTORY)
			if (EXISTS "${_tc_root}/bin/nim")
				set(DARLING_NIM_LIB_DIR "${_lib_dir}")
				break()
			endif ()
		endforeach ()
	endif ()
endif ()
if (NOT DARLING_NIM_LIB_DIR)
	message(FATAL_ERROR
		"bybylang: could not locate the Nim standard library (nimbase.h) next to ${DARLING_NIM}. "
		"Point DARLING_NIM at a full Nim installation.")
endif ()
message(STATUS "bybylang: ${DARLING_BYBYLANG_COMPILER}, Nim ${DARLING_NIM}, Nim lib ${DARLING_NIM_LIB_DIR}")

# Everything the generated C resolves its includes through.
set(_byby_include_opts "")
set(DARLING_BYBYLANG_INCLUDES
	"${DARLING_NIM_LIB_DIR}"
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
	set(_emitted "${_gen}/${_stem}.nim")
	set(_cachedir "${_gen}/nimcache")

	# 1. bybylang -> Nim. The compiler also compiles what it emitted, with the host toolchain; a
	#    Darwin-only program fails there, so the emitted file is what is checked.
	file(MAKE_DIRECTORY "${_gen}")
	execute_process(
		COMMAND "${DARLING_BYBYLANG_COMPILER}" "${CMAKE_CURRENT_SOURCE_DIR}/${_b_SOURCE}"
			--no-bybylang-runtime --lib=${_gen}/${name}-host-check --emit-nim=${_emitted} --quiet
		WORKING_DIRECTORY "${_gen}"
		RESULT_VARIABLE _byby_emit_result
		OUTPUT_QUIET ERROR_QUIET)
	if (NOT EXISTS "${_emitted}")
		message(FATAL_ERROR
			"bybylang: ${_b_SOURCE} did not produce ${_emitted} (compiler exit ${_byby_emit_result})")
	endif ()

	# 2. Nim -> C for the Darwin target.
	execute_process(
		COMMAND "${DARLING_NIM}" c --hints:off --warnings:off --compileOnly
			--app:lib --noMain --os:macosx --cpu:amd64
			--nimcache:${_cachedir}
			--path:${DARLING_BYBYLANG_SOURCE_DIR}
			-o:${_gen}/${name} "${_emitted}"
		WORKING_DIRECTORY "${_gen}"
		RESULT_VARIABLE _byby_nim_result
		OUTPUT_VARIABLE _byby_nim_output
		ERROR_VARIABLE _byby_nim_output)
	if (NOT _byby_nim_result EQUAL 0)
		message(FATAL_ERROR "bybylang: Nim could not generate C for ${_b_SOURCE}:\n${_byby_nim_output}")
	endif ()

	file(GLOB _byby_c "${_cachedir}/*.c")
	if (NOT _byby_c)
		message(FATAL_ERROR "bybylang: Nim generated no C for ${_b_SOURCE}")
	endif ()

	# 3. The generated C, compiled for the Darwin target and linked by the tree's own toolchain.
	#
	# One slice only: the C is what Nim generated for x86_64. That is why this does not go through
	# add_darling_library(), which builds every configured slice.
	set(_ld64 "${CMAKE_BINARY_DIR}/src/external/cctools-port/cctools/ld64/src/${APPLE_TARGET_TRIPLET_PRIMARY}-ld")
	set(_sdk "${CMAKE_SOURCE_DIR}/${DARLING_SDK_RELATIVE_PATH}")
	set(_byby_objs "")
	set(_byby_index 0)
	foreach (_byby_c_file IN LISTS _byby_c)
		get_filename_component(_byby_c_name "${_byby_c_file}" NAME_WE)
		# Nim's file names are mangled paths and two of them can share a stem once the extension
		# is gone, so the object is named after the index as well.
		math(EXPR _byby_index "${_byby_index} + 1")
		set(_byby_o "${_gen}/obj/${_byby_index}-${_byby_c_name}.o")
		add_custom_command(
			OUTPUT "${_byby_o}"
			COMMAND "${CMAKE_COMMAND}" -E make_directory "${_gen}/obj"
			COMMAND "${CMAKE_C_COMPILER}" -target x86_64-apple-darwin20 -isysroot "${_sdk}"
				-Wno-nullability-completeness -Wno-deprecated-declarations -Wno-availability
				-Wno-expansion-to-defined -Wno-elaborated-enum-base -Wno-undef-prefix
				-I "${_cachedir}" ${_byby_include_opts}
				-c "${_byby_c_file}" -o "${_byby_o}"
			DEPENDS "${_byby_c_file}" "${_emitted}"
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