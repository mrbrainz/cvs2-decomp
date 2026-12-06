# PSP (Allegrex, 32-bit little-endian MIPS) toolchain for Capcom vs. SNK 2.
# Game code, shims, and PSP host C are compiled with Homebrew LLVM clang (o32 ABI);
# PSP SDK entry/EABI32 shims and the final PRX link use pspdev's psp-gcc.
#   cmake -S port/psp -B build/port-psp -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/psp-clang.cmake
#   ninja -C build/port-psp cvs2_eboot
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR mipsel)

if(DEFINED ENV{PSPDEV} AND NOT "$ENV{PSPDEV}" STREQUAL "")
  set(PSPDEV "$ENV{PSPDEV}")
else()
  set(_pspdev_candidates
    "${CMAKE_CURRENT_LIST_DIR}/../../tools/pspdev"
    "$ENV{HOME}/Sites/mvc2-psp/private/toolchains/pspdev"
    "/usr/local/pspdev"
    "/opt/pspdev"
  )
  set(PSPDEV "")
  foreach(_cand IN LISTS _pspdev_candidates)
    if(EXISTS "${_cand}/bin/psp-gcc")
      set(PSPDEV "${_cand}")
      break()
    endif()
  endforeach()
endif()

if(NOT EXISTS "${PSPDEV}/bin/psp-gcc")
  message(FATAL_ERROR "PSPDEV not found (tried ENV{PSPDEV} and default paths). Set PSPDEV to your pspdev root.")
endif()
set(ENV{PSPDEV} "${PSPDEV}")

find_program(CVS2_PSP_CLANG clang
  PATHS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin
  NO_DEFAULT_PATH)
if(NOT CVS2_PSP_CLANG)
  message(FATAL_ERROR "Homebrew LLVM clang not found in /opt/homebrew/opt/llvm/bin or /usr/local/opt/llvm/bin (Apple clang lacks MIPS).")
endif()
get_filename_component(CVS2_PSP_LLVM_BIN "${CVS2_PSP_CLANG}" DIRECTORY)

set(CMAKE_C_COMPILER "${CVS2_PSP_CLANG}")
set(CMAKE_C_COMPILER_TARGET mipsel-unknown-elf)
set(CMAKE_AR "${PSPDEV}/bin/psp-ar")
set(CMAKE_RANLIB "${PSPDEV}/bin/psp-ranlib")

# Allegrex: MIPS II integer core, single-precision FPU (doubles go through libgcc soft-float).
# -mno-gpopt -G0: externs into EE data are outside GP range.
# -mno-check-zero-division: avoid clang teq traps (Allegrex lacks teq -> reserved-instruction exception on hardware).
set(CMAKE_C_FLAGS_INIT "-O2 -mips2 -mfp32 -msingle-float -mhard-float -G0 -mno-gpopt -mno-abicalls -fno-pic -mno-check-zero-division -DPSP -D__PSP__")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CVS2_PSP ON)

# Link with psp-gcc (PSPSDK crt0, newlib, libgcc); objects mix o32 (clang) and EABI32 (psp-gcc/PSPSDK).
set(CMAKE_C_LINK_EXECUTABLE
  "${PSPDEV}/bin/psp-gcc -L${PSPDEV}/psp/sdk/lib -Wl,--no-warn-mismatch -fno-use-linker-plugin -G0 <CMAKE_C_LINK_FLAGS> <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
