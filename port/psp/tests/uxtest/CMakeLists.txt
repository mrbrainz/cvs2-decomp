cmake_minimum_required(VERSION 3.16)
project(cvs2_uxtest C)

if(NOT DEFINED ENV{PSPDEV} OR "$ENV{PSPDEV}" STREQUAL "")
  message(FATAL_ERROR "Set PSPDEV before running psp-cmake")
endif()
set(PSPDEV "$ENV{PSPDEV}")

find_program(CVS2_PSP_CLANG clang
  PATHS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin
  NO_DEFAULT_PATH)
if(NOT CVS2_PSP_CLANG)
  message(FATAL_ERROR "Homebrew LLVM clang not found")
endif()

get_filename_component(PORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(PSP_DIR "${PORT_DIR}/psp")
set(PSP_HOST_DIR "${PSP_DIR}/host")
set(PORT_INC_DIR "${PORT_DIR}/include")
set(PORT_SHIM_DIR "${PORT_DIR}/shims")

set(O32_FLAGS
  --target=mipsel-unknown-elf
  -mips2 -mfp32 -msingle-float -mhard-float
  -G0 -mno-gpopt -mno-abicalls -fno-pic
  -mno-check-zero-division -O2
  -DPSP -D__PSP__
  -I${PSP_HOST_DIR}
  -I${PSP_DIR}/include
  -I${PORT_INC_DIR}
  -isystem ${PSPDEV}/psp/include
  -isystem ${PSPDEV}/psp/sdk/include)

function(add_o32_obj OUT_VAR SRC)
  get_filename_component(BASE "${SRC}" NAME_WE)
  set(OBJ "${CMAKE_CURRENT_BINARY_DIR}/${BASE}.o32.o")
  add_custom_command(
    OUTPUT "${OBJ}"
    COMMAND "${CVS2_PSP_CLANG}" ${O32_FLAGS} -c "${SRC}" -o "${OBJ}"
    DEPENDS "${SRC}" ${ARGN}
    COMMENT "clang o32: ${BASE}.c")
  set(${OUT_VAR} "${OBJ}" PARENT_SCOPE)
endfunction()

add_o32_obj(PSP_SETTINGS_OBJ
  "${PSP_HOST_DIR}/psp_settings.c"
  "${PSP_HOST_DIR}/psp_settings.h"
  "${PSP_HOST_DIR}/psp_pad.h"
  "${PSP_HOST_DIR}/psp_gu_2d.h")

add_o32_obj(PSP_1P_OBJ
  "${PSP_HOST_DIR}/psp_1p.c"
  "${PSP_HOST_DIR}/psp_1p.h"
  "${PORT_INC_DIR}/port_pad.h")

add_o32_obj(PSP_STAFF_OBJ
  "${PSP_HOST_DIR}/psp_staff.c"
  "${PSP_HOST_DIR}/psp_staff.h")

add_o32_obj(PSP_PAD_OBJ
  "${PSP_HOST_DIR}/psp_pad.c"
  "${PSP_HOST_DIR}/psp_pad.h"
  "${PSP_HOST_DIR}/psp_platform.h")

add_o32_obj(PSP_TEX_GE_OBJ
  "${PSP_HOST_DIR}/psp_tex_ge.c"
  "${PSP_HOST_DIR}/psp_tex_ge.h"
  "${PSP_HOST_DIR}/psp_gu_shim.h")

add_o32_obj(PSP_GU_2D_OBJ
  "${PSP_HOST_DIR}/psp_gu_2d.c"
  "${PSP_HOST_DIR}/psp_gu_2d.h"
  "${PSP_HOST_DIR}/psp_gu_2d_eabi.h"
  "${PSP_HOST_DIR}/psp_gu_shim.h"
  "${PSP_HOST_DIR}/psp_tex_ge.h")

add_o32_obj(HOST_PAD_OBJ
  "${PORT_SHIM_DIR}/host_pad.c"
  "${PORT_INC_DIR}/port_host.h"
  "${PORT_INC_DIR}/port_pad.h")

add_o32_obj(HOST_PADDEC_OBJ
  "${PORT_SHIM_DIR}/host_paddec.c"
  "${PORT_INC_DIR}/port_host.h"
  "${PORT_INC_DIR}/port_pad.h")

add_o32_obj(HOST_PADGLUE_OBJ
  "${PORT_SHIM_DIR}/host_padglue.c"
  "${PORT_INC_DIR}/port_pad.h")

add_o32_obj(UXTEST_O32_OBJ
  "${CMAKE_CURRENT_SOURCE_DIR}/uxtest_o32.c"
  "${PSP_HOST_DIR}/psp_settings.h"
  "${PSP_HOST_DIR}/psp_1p.h"
  "${PSP_HOST_DIR}/psp_staff.h"
  "${PSP_HOST_DIR}/psp_pad.h"
  "${PSP_HOST_DIR}/psp_gu_2d.h"
  "${PSP_HOST_DIR}/psp_platform.h"
  "${PORT_INC_DIR}/port_pad.h")

add_executable(cvs2_uxtest
  uxtest_eabi.c
  "${PSP_HOST_DIR}/psp_platform.c"
  "${PSP_HOST_DIR}/psp_gu_shim.c"
  "${PSP_HOST_DIR}/psp_gu_2d_eabi.c"
  ${PSP_SETTINGS_OBJ}
  ${PSP_1P_OBJ}
  ${PSP_STAFF_OBJ}
  ${PSP_PAD_OBJ}
  ${PSP_TEX_GE_OBJ}
  ${PSP_GU_2D_OBJ}
  ${HOST_PAD_OBJ}
  ${HOST_PADDEC_OBJ}
  ${HOST_PADGLUE_OBJ}
  ${UXTEST_O32_OBJ})

target_include_directories(cvs2_uxtest PRIVATE "${PSP_HOST_DIR}")
target_link_libraries(cvs2_uxtest pspdebug pspdisplay pspge pspgu pspctrl psprtc psppower m)

target_link_options(cvs2_uxtest PRIVATE
  -Wl,--no-warn-mismatch -G0 -Wl,--wrap=sceGeListUpdateStallAddr
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_uxtest.elf $<TARGET_FILE:cvs2_uxtest>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_uxtest.elf cvs2_uxtest.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP P179 uxtest" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_uxtest.prx NULL
  DEPENDS cvs2_uxtest
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

add_custom_target(cvs2_uxtest_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
