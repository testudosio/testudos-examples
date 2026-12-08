# Qt 6.11 qt_finalize_executable() emits its own manifest unless the target
# already has a .manifest source. That generated file uses asm.v2 for
# trustInfo; llvm-mt turns level="asInvoker" into ms_asmv2:level when it
# merges the linker's UAC block. Give every example an asm.v3 manifest, and
# pass /MANIFESTUAC:NO so lld-link does not add a second trustInfo.
# Without that flag an un-namespaced linker trustInfo becomes ms_asmv1:level.

set(TESTUDOS_EXAMPLE_MANIFEST_DIR "${CMAKE_CURRENT_LIST_DIR}")

include("${TESTUDOS_EXAMPLE_MANIFEST_DIR}/check_manifest.cmake")

function(testudos_add_example_manifest target)
    if(NOT WIN32)
        return()
    endif()

    set(_manifest "${TESTUDOS_EXAMPLE_MANIFEST_DIR}/app.manifest")
    # Must be a source before qt_finalize_executable(), which otherwise
    # generates the asm.v2 manifest that llvm-mt corrupts.
    target_sources(${target} PRIVATE "${_manifest}")
    if(MSVC)
        # clang-cl sets MSVC. Without this, lld-link merges its own trustInfo
        # and llvm-mt prefixes the level attribute.
        target_link_options(${target} PRIVATE "/MANIFESTUAC:NO")
    else()
        # MinGW does not embed .manifest sources. Keep the file in SOURCES so
        # Qt still skips generation, and do not compile it.
        set_source_files_properties("${_manifest}" PROPERTIES HEADER_FILE_ONLY TRUE)
    endif()

    add_custom_command(
        TARGET ${target} POST_BUILD
        COMMAND "${CMAKE_COMMAND}"
            -DTESTUDOS_CHECK_MANIFEST_EXE=$<TARGET_FILE:${target}>
            -P "${TESTUDOS_EXAMPLE_MANIFEST_DIR}/check_manifest.cmake"
        VERBATIM
    )
endfunction()
