cmake_minimum_required(VERSION 3.16)
project(cvs2_padtest C)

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

add_o32_obj(PSP_PAD_OBJ
  "${PSP_HOST_DIR}/psp_pad.c"
  "${PSP_HOST_DIR}/psp_pad.h"
  "${PSP_HOST_DIR}/psp_platform.h")

add_o32_obj(PSP_VBLANK_OBJ
  "${PSP_HOST_DIR}/psp_vblank.c"
  "${PSP_HOST_DIR}/psp_vblank.h"
  "${PSP_HOST_DIR}/psp_platform.h")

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

add_o32_obj(PADTEST_O32_OBJ
  "${CMAKE_CURRENT_SOURCE_DIR}/padtest_o32.c"
  "${PSP_HOST_DIR}/psp_platform.h"
  "${PSP_HOST_DIR}/psp_pad.h"
  "${PSP_HOST_DIR}/psp_vblank.h"
  "${PORT_INC_DIR}/port_pad.h"
  "${PORT_INC_DIR}/port_host.h")

add_executable(cvs2_padtest
  padtest_eabi.c
  "${PSP_HOST_DIR}/psp_platform.c"
  ${PSP_PAD_OBJ}
  ${PSP_VBLANK_OBJ}
  ${HOST_PAD_OBJ}
  ${HOST_PADDEC_OBJ}
  ${HOST_PADGLUE_OBJ}
  ${PADTEST_O32_OBJ})

target_include_directories(cvs2_padtest PRIVATE "${PSP_HOST_DIR}")
target_link_libraries(cvs2_padtest pspdebug pspdisplay pspge pspctrl psprtc psppower m)

target_link_options(cvs2_padtest PRIVATE
  -Wl,--no-warn-mismatch -G0
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_padtest.elf $<TARGET_FILE:cvs2_padtest>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_padtest.elf cvs2_padtest.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP P17 padtest" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_padtest.prx NULL
  DEPENDS cvs2_padtest
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

add_custom_target(cvs2_padtest_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
