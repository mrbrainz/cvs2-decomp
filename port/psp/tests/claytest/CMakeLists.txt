cmake_minimum_required(VERSION 3.16)
project(cvs2_claytest C)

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
get_filename_component(PORT_INC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../include" ABSOLUTE)
get_filename_component(PORT_SHIM_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../shims" ABSOLUTE)

set(O32_FLAGS
  --target=mipsel-unknown-elf -mips2 -mfp32
  -msingle-float -mhard-float -G0 -mno-gpopt -mno-abicalls -fno-pic
  -mno-check-zero-division -O2 -DPSP -D__PSP__
  -isystem "${PSPDEV}/psp/include"
  -I "${PSP_HOST_DIR}"
  -I "${PORT_INC_DIR}"
  -I "${CMAKE_CURRENT_SOURCE_DIR}")

set(PSP_TEX_GE_OBJ ${CMAKE_CURRENT_BINARY_DIR}/psp_tex_ge.o)
add_custom_command(OUTPUT ${PSP_TEX_GE_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${PSP_HOST_DIR}/psp_tex_ge.c" -o "${PSP_TEX_GE_OBJ}"
  DEPENDS "${PSP_HOST_DIR}/psp_tex_ge.c"
          "${PSP_HOST_DIR}/psp_tex_ge.h"
          "${PSP_HOST_DIR}/psp_gu_shim.h")

set(PSP_MATH_VFPU_OBJ ${CMAKE_CURRENT_BINARY_DIR}/psp_math_vfpu.o)
add_custom_command(OUTPUT ${PSP_MATH_VFPU_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${PSP_HOST_DIR}/psp_math_vfpu.c" -o "${PSP_MATH_VFPU_OBJ}"
  DEPENDS "${PSP_HOST_DIR}/psp_math_vfpu.c"
          "${PSP_HOST_DIR}/psp_math_vfpu.h")

set(PSP_GU_MESH_OBJ ${CMAKE_CURRENT_BINARY_DIR}/psp_gu_mesh.o)
add_custom_command(OUTPUT ${PSP_GU_MESH_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${PSP_HOST_DIR}/psp_gu_mesh.c" -o "${PSP_GU_MESH_OBJ}"
  DEPENDS "${PSP_HOST_DIR}/psp_gu_mesh.c"
          "${PSP_HOST_DIR}/psp_gu_mesh.h"
          "${PSP_HOST_DIR}/psp_gu_3d_eabi.h"
          "${PSP_HOST_DIR}/psp_gu_2d_eabi.h"
          "${PSP_HOST_DIR}/psp_gu_shim.h"
          "${PSP_HOST_DIR}/psp_tex_ge.h"
          "${PSP_HOST_DIR}/psp_math_vfpu.h"
          "${PORT_INC_DIR}/port_gfx.h")

set(HOST_MOTION_OBJ ${CMAKE_CURRENT_BINARY_DIR}/host_motion.o)
add_custom_command(OUTPUT ${HOST_MOTION_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${PORT_SHIM_DIR}/host_motion.c" -o "${HOST_MOTION_OBJ}"
  DEPENDS "${PORT_SHIM_DIR}/host_motion.c"
          "${PORT_INC_DIR}/port_motion.h")

set(CLAY_TEST_O32_OBJ ${CMAKE_CURRENT_BINARY_DIR}/claytest_o32.o)
add_custom_command(OUTPUT ${CLAY_TEST_O32_OBJ}
  COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS}
          -c "${CMAKE_CURRENT_SOURCE_DIR}/claytest_o32.c" -o "${CLAY_TEST_O32_OBJ}"
  DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/claytest_o32.c"
          "${CMAKE_CURRENT_SOURCE_DIR}/claytest.h"
          "${PSP_HOST_DIR}/psp_gu_mesh.h"
          "${PSP_HOST_DIR}/psp_gu_3d_eabi.h"
          "${PSP_HOST_DIR}/psp_gu_2d_eabi.h"
          "${PSP_HOST_DIR}/psp_gu_shim.h"
          "${PSP_HOST_DIR}/psp_tex_ge.h"
          "${PSP_HOST_DIR}/psp_math_vfpu.h"
          "${PORT_INC_DIR}/port_gfx.h"
          "${PORT_INC_DIR}/port_motion.h")

set(PSP_VFPU_OBJ ${CMAKE_CURRENT_BINARY_DIR}/psp_vfpu.o)
add_custom_command(OUTPUT ${PSP_VFPU_OBJ}
  COMMAND "${PSPDEV}/bin/psp-gcc" -x assembler-with-cpp -O2 -G0
          -c "${PSP_HOST_DIR}/psp_vfpu.sx" -o "${PSP_VFPU_OBJ}"
  DEPENDS "${PSP_HOST_DIR}/psp_vfpu.sx")

add_executable(cvs2_claytest
  eabi_main.c
  "${PSP_HOST_DIR}/psp_gu_shim.c"
  "${PSP_HOST_DIR}/psp_gu_2d_eabi.c"
  "${PSP_HOST_DIR}/psp_gu_3d_eabi.c"
  ${PSP_VFPU_OBJ}
  ${PSP_TEX_GE_OBJ}
  ${PSP_MATH_VFPU_OBJ}
  ${PSP_GU_MESH_OBJ}
  ${HOST_MOTION_OBJ}
  ${CLAY_TEST_O32_OBJ})

target_include_directories(cvs2_claytest PRIVATE
  "${PSP_HOST_DIR}"
  "${PORT_INC_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(cvs2_claytest pspdebug pspdisplay pspge pspgu m)

target_link_options(cvs2_claytest PRIVATE
  -Wl,--no-warn-mismatch -G0 -Wl,--wrap=sceGeListUpdateStallAddr
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_claytest.elf $<TARGET_FILE:cvs2_claytest>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_claytest.elf cvs2_claytest.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP ClayTest" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_claytest.prx NULL
  DEPENDS cvs2_claytest
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

add_custom_target(cvs2_claytest_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
