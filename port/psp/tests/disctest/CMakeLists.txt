cmake_minimum_required(VERSION 3.16)
project(cvs2_disctest C)

if(NOT DEFINED ENV{PSPDEV} OR "$ENV{PSPDEV}" STREQUAL "")
  message(FATAL_ERROR "Set PSPDEV before running psp-cmake")
endif()
set(PSPDEV "$ENV{PSPDEV}")

get_filename_component(CVS2_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
set(PSP_DIR "${CVS2_ROOT}/port/psp")
set(PORT_DIR "${CVS2_ROOT}/port")

find_program(CVS2_PSP_CLANG clang
  PATHS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin
  NO_DEFAULT_PATH)
if(NOT CVS2_PSP_CLANG)
  message(FATAL_ERROR "Homebrew LLVM clang not found")
endif()

set(O32_FLAGS
  --target=mipsel-unknown-elf -mips2 -mfp32
  -msingle-float -mhard-float -G0 -mno-gpopt -mno-abicalls -fno-pic
  -mno-check-zero-division -O2 -std=gnu11 -D_DEFAULT_SOURCE -fno-builtin
  -DPSP -D__PSP__
  -I${PSP_DIR}/include
  -I${PORT_DIR}/include
  -I${PSP_DIR}/host
  -isystem ${PSPDEV}/psp/include
  -isystem ${PSPDEV}/psp/sdk/include)

function(add_o32_obj OUT_VAR SRC_PATH)
  get_filename_component(STEM ${SRC_PATH} NAME_WE)
  set(OBJ_PATH ${CMAKE_CURRENT_BINARY_DIR}/${STEM}.o32.o)
  add_custom_command(OUTPUT ${OBJ_PATH}
    COMMAND ${CVS2_PSP_CLANG} ${O32_FLAGS} -c ${SRC_PATH} -o ${OBJ_PATH}
    DEPENDS ${SRC_PATH})
  set(${OUT_VAR} ${OBJ_PATH} PARENT_SCOPE)
endfunction()

add_o32_obj(DISCTEST_O32_OBJ ${CMAKE_CURRENT_SOURCE_DIR}/disctest_o32.c)
add_o32_obj(PSP_DISC_OBJ ${PSP_DIR}/host/psp_disc.c)
add_o32_obj(LIBC_O32_OBJ ${PSP_DIR}/host/libc_o32.c)

add_executable(cvs2_disctest
  disctest_eabi.c
  ${PSP_DIR}/host/psp_disc_io.c
  ${DISCTEST_O32_OBJ}
  ${PSP_DISC_OBJ}
  ${LIBC_O32_OBJ})

target_include_directories(cvs2_disctest PRIVATE ${PSP_DIR}/host)
target_link_libraries(cvs2_disctest pspdebug pspdisplay pspge)
target_link_options(cvs2_disctest PRIVATE
  -Wl,--no-warn-mismatch -G0
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o
  -Wl,--wrap=fseeko -Wl,--wrap=lseek
  -Wl,--wrap=fputs -Wl,--wrap=fputc -Wl,--wrap=puts -Wl,--wrap=putchar)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_disctest.elf $<TARGET_FILE:cvs2_disctest>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_disctest.elf cvs2_disctest.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP Disc Test" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_disctest.prx NULL
  DEPENDS cvs2_disctest
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
add_custom_target(cvs2_disctest_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
