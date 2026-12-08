cmake_minimum_required(VERSION 3.16)
project(cvs2_savetest C)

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

find_package(Python3 REQUIRED COMPONENTS Interpreter)

get_filename_component(PORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(PSP_DIR "${PORT_DIR}/psp")
set(PSP_HOST_DIR "${PSP_DIR}/host")
set(PSP_TOOLS_DIR "${PSP_DIR}/tools")
set(PORT_INC_DIR "${PORT_DIR}/include")

set(GENERATED_ICON0_H "${CMAKE_CURRENT_BINARY_DIR}/psp_icon0.h")
set(GENERATED_ICON0_PNG "${CMAKE_CURRENT_BINARY_DIR}/icon0.png")

add_custom_command(
  OUTPUT "${GENERATED_ICON0_H}" "${GENERATED_ICON0_PNG}"
  COMMAND ${Python3_EXECUTABLE} "${PSP_TOOLS_DIR}/make_icon0.py" "${GENERATED_ICON0_H}"
  COMMAND ${Python3_EXECUTABLE} "${PSP_TOOLS_DIR}/make_icon0.py" "${GENERATED_ICON0_PNG}"
  DEPENDS "${PSP_TOOLS_DIR}/make_icon0.py"
  COMMENT "Generating fallback psp_icon0.h and test icon0.png")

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

add_o32_obj(PSP_SAVEUI_OBJ
  "${PSP_HOST_DIR}/psp_saveui.c"
  "${PSP_HOST_DIR}/psp_saveui.h"
  "${PSP_HOST_DIR}/psp_save.h"
  "${PSP_HOST_DIR}/psp_tex_ge.h"
  "${PSP_HOST_DIR}/psp_gu_2d.h"
  "${PSP_HOST_DIR}/psp_gu_shim.h")

add_o32_obj(SAVETEST_O32_OBJ
  "${CMAKE_CURRENT_SOURCE_DIR}/savetest_o32.c"
  "${PSP_HOST_DIR}/psp_saveui.h"
  "${PSP_HOST_DIR}/psp_save.h"
  "${PSP_HOST_DIR}/psp_tex_ge.h"
  "${PSP_HOST_DIR}/psp_gu_2d.h"
  "${PSP_HOST_DIR}/psp_platform.h")

add_executable(cvs2_savetest
  savetest_eabi.c
  "${PSP_HOST_DIR}/psp_platform.c"
  "${PSP_HOST_DIR}/psp_gu_shim.c"
  "${PSP_HOST_DIR}/psp_gu_2d_eabi.c"
  "${PSP_HOST_DIR}/psp_gu_3d_eabi.c"
  "${PSP_HOST_DIR}/psp_save.c"
  "${GENERATED_ICON0_H}"
  ${PSP_TEX_GE_OBJ}
  ${PSP_GU_2D_OBJ}
  ${PSP_SAVEUI_OBJ}
  ${SAVETEST_O32_OBJ})

target_compile_definitions(cvs2_savetest PRIVATE _PSP_FW_VERSION=600)
target_include_directories(cvs2_savetest PRIVATE
  "${PSP_HOST_DIR}"
  "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(cvs2_savetest
  pspdebug pspdisplay pspge pspgu psputility pspctrl psprtc psppower m)

target_link_options(cvs2_savetest PRIVATE
  -Wl,--no-warn-mismatch -G0 -Wl,--wrap=sceGeListUpdateStallAddr
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_savetest.elf $<TARGET_FILE:cvs2_savetest>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_savetest.elf cvs2_savetest.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP P178 savetest" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO "${GENERATED_ICON0_PNG}" NULL NULL NULL NULL cvs2_savetest.prx NULL
  DEPENDS cvs2_savetest "${GENERATED_ICON0_PNG}"
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

add_custom_target(cvs2_savetest_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
