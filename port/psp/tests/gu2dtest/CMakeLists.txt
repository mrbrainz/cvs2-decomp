cmake_minimum_required(VERSION 3.16)
project(cvs2_gu2dtest C)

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

get_filename_component(PSP_HOST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../host" ABSOLUTE)

set(O32_FLAGS
  --target=mipsel-unknown-elf -mips2 -mfp32
  -msingle-float -mhard-float -G0 -mno-gpopt -mno-abicalls -fno-pic
  -mno-check-zero-division -O2 -DPSP -D__PSP__
  -isystem "${PSPDEV}/psp/include"
  -I "${PSP_HOST_DIR}"
  -I "${CMAKE_CURRENT_SOURCE_DIR}")

set(PSP_TEX_GE_OBJ ${CMAKE_CURRENT_BINARY_DIR}/psp_tex_ge.o)
add_custom_command(OUTPUT ${PSP_TEX_GE_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${PSP_HOST_DIR}/psp_tex_ge.c" -o "${PSP_TEX_GE_OBJ}"
  DEPENDS "${PSP_HOST_DIR}/psp_tex_ge.c"
          "${PSP_HOST_DIR}/psp_tex_ge.h"
          "${PSP_HOST_DIR}/psp_gu_shim.h")

set(PSP_GU_2D_OBJ ${CMAKE_CURRENT_BINARY_DIR}/psp_gu_2d.o)
add_custom_command(OUTPUT ${PSP_GU_2D_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${PSP_HOST_DIR}/psp_gu_2d.c" -o "${PSP_GU_2D_OBJ}"
  DEPENDS "${PSP_HOST_DIR}/psp_gu_2d.c"
          "${PSP_HOST_DIR}/psp_gu_2d.h"
          "${PSP_HOST_DIR}/psp_gu_2d_eabi.h"
          "${PSP_HOST_DIR}/psp_gu_shim.h"
          "${PSP_HOST_DIR}/psp_tex_ge.h")

set(GU2D_TEST_O32_OBJ ${CMAKE_CURRENT_BINARY_DIR}/gu2d_test_o32.o)
add_custom_command(OUTPUT ${GU2D_TEST_O32_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${CMAKE_CURRENT_SOURCE_DIR}/gu2d_test_o32.c" -o "${GU2D_TEST_O32_OBJ}"
  DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/gu2d_test_o32.c"
          "${CMAKE_CURRENT_SOURCE_DIR}/gu2dtest.h"
          "${PSP_HOST_DIR}/psp_gu_2d.h"
          "${PSP_HOST_DIR}/psp_gu_2d_eabi.h"
          "${PSP_HOST_DIR}/psp_gu_shim.h"
          "${PSP_HOST_DIR}/psp_tex_ge.h")

add_executable(cvs2_gu2dtest
  eabi_main.c
  "${PSP_HOST_DIR}/psp_gu_shim.c"
  "${PSP_HOST_DIR}/psp_gu_2d_eabi.c"
  "${PSP_HOST_DIR}/psp_gu_3d_eabi.c"
  ${PSP_TEX_GE_OBJ}
  ${PSP_GU_2D_OBJ}
  ${GU2D_TEST_O32_OBJ})

target_include_directories(cvs2_gu2dtest PRIVATE
  "${PSP_HOST_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(cvs2_gu2dtest pspdebug pspdisplay pspge pspgu)

target_link_options(cvs2_gu2dtest PRIVATE
  -Wl,--no-warn-mismatch -G0 -Wl,--wrap=sceGeListUpdateStallAddr
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_gu2dtest.elf $<TARGET_FILE:cvs2_gu2dtest>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_gu2dtest.elf cvs2_gu2dtest.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP Gu2dTest" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_gu2dtest.prx NULL
  DEPENDS cvs2_gu2dtest
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

add_custom_target(cvs2_gu2dtest_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
