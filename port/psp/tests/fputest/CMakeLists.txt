cmake_minimum_required(VERSION 3.20)
project(cvs2_psp_fputest C)

if(DEFINED ENV{PSPDEV} AND NOT "$ENV{PSPDEV}" STREQUAL "")
  set(PSPDEV "$ENV{PSPDEV}")
elseif(NOT DEFINED PSPDEV OR "${PSPDEV}" STREQUAL "")
  foreach(_cand
    "${CMAKE_CURRENT_LIST_DIR}/../../../tools/pspdev"
    "$ENV{HOME}/Sites/mvc2-psp/private/toolchains/pspdev"
    "/usr/local/pspdev"
    "/opt/pspdev")
    if(EXISTS "${_cand}/bin/psp-gcc")
      set(PSPDEV "${_cand}")
      break()
    endif()
  endforeach()
endif()
if(NOT EXISTS "${PSPDEV}/bin/psp-gcc")
  message(FATAL_ERROR "PSPDEV not found. Set PSPDEV to your pspdev root.")
endif()

find_program(CVS2_PSP_CLANG clang
  PATHS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin
  NO_DEFAULT_PATH)
if(NOT CVS2_PSP_CLANG)
  message(FATAL_ERROR "Homebrew LLVM clang not found")
endif()

get_filename_component(CVS2_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
set(PORT_DIR "${CVS2_ROOT}/port")
set(PSP_DIR "${PORT_DIR}/psp")
set(FP_CC "${PSP_DIR}/cmake/psp-fp-cc.pl")

set(NEWLIB_DIR "${PORT_DIR}/third_party/newlib/newlib")
if(NOT EXISTS "${NEWLIB_DIR}/libm/math/ef_pow.c")
  if(EXISTS "/Users/mrbrainz/Sites/Capcom vs SNK 2/port/third_party/newlib/newlib/libm/math/ef_pow.c")
    set(NEWLIB_DIR "/Users/mrbrainz/Sites/Capcom vs SNK 2/port/third_party/newlib/newlib")
  else()
    message(FATAL_ERROR "newlib submodule not found at ${NEWLIB_DIR}")
  endif()
endif()

set(O32_FLAGS
  --target=mipsel-unknown-elf -mips2 -mfp32 -msingle-float -mhard-float
  -G0 -mno-gpopt -mno-abicalls -fno-pic -mno-check-zero-division
  -O2 -fno-builtin -DPSP -D__PSP__)

set(O32_OBJS "")

function(add_o32_obj out_var src use_fp_cc)
  get_filename_component(_stem "${src}" NAME_WE)
  set(_obj "${CMAKE_CURRENT_BINARY_DIR}/o32_${_stem}.o")
  set(_extra_flags ${ARGN})
  if(${use_fp_cc})
    add_custom_command(
      OUTPUT "${_obj}"
      COMMAND perl "${FP_CC}" "${CVS2_PSP_CLANG}" ${O32_FLAGS} ${_extra_flags} -c "${src}" -o "${_obj}"
      DEPENDS "${src}" "${FP_CC}"
      COMMENT "o32 (psp-fp-cc): ${_stem}.c")
  else()
    add_custom_command(
      OUTPUT "${_obj}"
      COMMAND "${CVS2_PSP_CLANG}" ${O32_FLAGS} ${_extra_flags} -c "${src}" -o "${_obj}"
      DEPENDS "${src}"
      COMMENT "o32: ${_stem}.c")
  endif()
  set(${out_var} "${${out_var}};${_obj}" PARENT_SCOPE)
endfunction()

# Host o32 runtime + FPU + VFPU math + host_math
add_o32_obj(O32_OBJS "${PSP_DIR}/host/libc_o32.c" OFF
  -std=gnu11 -D_DEFAULT_SOURCE -isystem "${PSPDEV}/psp/include" -I "${PSP_DIR}/include" -I "${PORT_DIR}/include" -I "${PSP_DIR}/host")
add_o32_obj(O32_OBJS "${PSP_DIR}/host/psp_fpu.c" OFF
  -std=gnu11 -isystem "${PSPDEV}/psp/include" -I "${PSP_DIR}/host")
add_o32_obj(O32_OBJS "${PSP_DIR}/host/psp_math_vfpu.c" ON
  -std=gnu11 -isystem "${PSPDEV}/psp/include" -I "${PSP_DIR}/host")
add_o32_obj(O32_OBJS "${PORT_DIR}/shims/host_math.c" ON
  -std=gnu11 -isystem "${PSPDEV}/psp/include" -Wno-deprecated-non-prototype)
add_o32_obj(O32_OBJS "${CMAKE_CURRENT_SOURCE_DIR}/o32_fputest.c" ON
  -std=gnu11 -isystem "${PSPDEV}/psp/include" -I "${PSP_DIR}/host")

# newlib 1.9.0 single-precision libm (with psp-fp-cc.pl)
set(NEWLIB_LIBM_SRCS
  math/ef_pow.c math/ef_rem_pio2.c math/ef_sqrt.c
  math/kf_cos.c math/kf_rem_pio2.c math/kf_sin.c math/kf_tan.c
  math/sf_atan.c math/sf_cos.c math/sf_fabs.c math/sf_floor.c
  math/sf_isinf.c math/sf_isnan.c math/sf_sin.c math/sf_tan.c
  math/wf_pow.c math/wf_sqrt.c
  common/sf_copysign.c common/sf_finite.c common/sf_scalbn.c
  common/s_lib_ver.c common/s_matherr.c)
foreach(_rel IN LISTS NEWLIB_LIBM_SRCS)
  add_o32_obj(O32_OBJS "${NEWLIB_DIR}/libm/${_rel}" ON
    -std=gnu89 -w -fno-strict-aliasing -fwrapv
    -D__IEEE_LITTLE_ENDIAN -D_XOPEN_MODE
    -I "${NEWLIB_DIR}/libm/common" -isystem "${NEWLIB_DIR}/libc/include")
endforeach()
add_o32_obj(O32_OBJS "${PORT_DIR}/game/libm_errno.c" OFF -std=gnu11)

# EABI32 entry + VFPU assembly via psp-gcc
set(PSP_ENTRY_OBJ "${CMAKE_CURRENT_BINARY_DIR}/psp_entry.o")
add_custom_command(
  OUTPUT "${PSP_ENTRY_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" -O2 -G0 -Wall -I"${PSPDEV}/psp/sdk/include" -D_PSP_FW_VERSION=600
          -c "${PSP_DIR}/host/psp_entry.c" -o "${PSP_ENTRY_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_entry.c" "${PSP_DIR}/host/psp_entry.h")

set(PSP_PLATFORM_OBJ "${CMAKE_CURRENT_BINARY_DIR}/psp_platform.o")
add_custom_command(
  OUTPUT "${PSP_PLATFORM_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" -O2 -G0 -Wall -I"${PSPDEV}/psp/sdk/include" -I"${PSP_DIR}/host" -D_PSP_FW_VERSION=600
          -c "${PSP_DIR}/host/psp_platform.c" -o "${PSP_PLATFORM_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_platform.c" "${PSP_DIR}/host/psp_platform.h")

set(PSP_VFPU_OBJ "${CMAKE_CURRENT_BINARY_DIR}/psp_vfpu.o")
add_custom_command(
  OUTPUT "${PSP_VFPU_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" -x assembler-with-cpp -O2 -G0 -c "${PSP_DIR}/host/psp_vfpu.sx" -o "${PSP_VFPU_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_vfpu.sx")

add_custom_command(
  OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/cvs2_fputest"
  COMMAND "${PSPDEV}/bin/psp-gcc"
          -L"${PSPDEV}/psp/sdk/lib"
          -Wl,--no-warn-mismatch -fno-use-linker-plugin -G0
          -specs="${PSPDEV}/psp/sdk/lib/prxspecs"
          -Wl,-q,-T"${PSPDEV}/psp/sdk/lib/linkfile.prx"
          "${PSP_ENTRY_OBJ}" "${PSP_PLATFORM_OBJ}" "${PSP_VFPU_OBJ}" ${O32_OBJS}
          "${PSPDEV}/psp/sdk/lib/prxexports.o"
          -Wl,--wrap=fseeko -Wl,--wrap=lseek
          -Wl,--wrap=fputs -Wl,--wrap=fputc -Wl,--wrap=puts -Wl,--wrap=putchar
          -Wl,--wrap=__truncdfsf2
          -lpspdebug -lpspdisplay -lpspge -lpspctrl -lpsprtc -lpsppower -lm
          -o "${CMAKE_CURRENT_BINARY_DIR}/cvs2_fputest"
  DEPENDS "${PSP_ENTRY_OBJ}" "${PSP_PLATFORM_OBJ}" "${PSP_VFPU_OBJ}" ${O32_OBJS}
  COMMENT "Linking cvs2_fputest PRX")

add_custom_command(
  OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP"
  COMMAND "${PSPDEV}/bin/psp-fixup-imports" -o cvs2_fputest.elf cvs2_fputest
  COMMAND "${PSPDEV}/bin/psp-prxgen" cvs2_fputest.elf cvs2_fputest.prx
  COMMAND "${PSPDEV}/bin/mksfoex" -d MEMSIZE=1 "CvS2 PSP FPU Test" PARAM.SFO
  COMMAND "${PSPDEV}/bin/pack-pbp" EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_fputest.prx NULL
  DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/cvs2_fputest"
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
  COMMENT "Packaging EBOOT.PBP")

add_custom_target(cvs2_fputest_eboot ALL DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP")
