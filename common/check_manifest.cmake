# Fail when a Windows exe carries the llvm-mt manifest corruption.
# Included by the installer staging script, and run as
# cmake -DTESTUDOS_CHECK_MANIFEST_EXE=<path> -P this file after each example links.
#
# Qt 6.11.2's generated manifest puts trustInfo in asm.v2 and
# requestedPrivileges in asm.v3. Merging that with the linker's UAC block
# makes llvm-mt emit ms_asmv2:level. Merging our asm.v3 manifest with an
# un-namespaced linker trustInfo emits ms_asmv1:level instead. Windows
# rejects either form ("required attribute level is missing").

function(testudos_reject_broken_windows_manifest exe_path)
    if(NOT EXISTS "${exe_path}")
        message(FATAL_ERROR "Cannot check the Windows manifest; missing ${exe_path}")
    endif()
    file(READ "${exe_path}" _hex HEX)
    string(TOLOWER "${_hex}" _hex)
    # ASCII "ms_asmvN:" and the same bytes as UTF-16LE, for N in 1..3.
    set(_needles
        "6d735f61736d76313a"
        "6d735f61736d76323a"
        "6d735f61736d76333a"
        "6d0073005f00610073006d00760031003a00"
        "6d0073005f00610073006d00760032003a00"
        "6d0073005f00610073006d00760033003a00"
    )
    foreach(_needle IN LISTS _needles)
        string(FIND "${_hex}" "${_needle}" _at)
        if(NOT _at EQUAL -1)
            message(FATAL_ERROR
                "${exe_path} contains an llvm-mt namespace prefix "
                "(ms_asmv1:, ms_asmv2:, or ms_asmv3:) in its embedded manifest. "
                "Windows will not start this executable: the required attribute "
                "level is missing.")
        endif()
    endforeach()
endfunction()

if(DEFINED TESTUDOS_CHECK_MANIFEST_EXE)
    testudos_reject_broken_windows_manifest("${TESTUDOS_CHECK_MANIFEST_EXE}")
endif()
