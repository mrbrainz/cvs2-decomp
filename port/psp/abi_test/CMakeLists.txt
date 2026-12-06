cmake_minimum_required(VERSION 3.16)
project(cvs2_abi_test C)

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

# o32 object from clang with the same flags as port/cmake/psp-clang.cmake
set(O32_OBJ ${CMAKE_CURRENT_BINARY_DIR}/o32_side.o)
add_custom_command(OUTPUT ${O32_OBJ}
  COMMAND ${CVS2_PSP_CLANG} --target=mipsel-unknown-elf -mips2 -mfp32
          -msingle-float -mhard-float -G0 -mno-gpopt -mno-abicalls -fno-pic
          -mno-check-zero-division -O2
          -c ${CMAKE_CURRENT_SOURCE_DIR}/o32_side.c -o ${O32_OBJ}
  DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/o32_side.c ${CMAKE_CURRENT_SOURCE_DIR}/abi_shim.h)

add_executable(cvs2_abi_test eabi_side.c ${O32_OBJ})
target_link_libraries(cvs2_abi_test pspdebug pspdisplay pspge)
# Relocatable PRX + mixed o32/EABI32
target_link_options(cvs2_abi_test PRIVATE
  -Wl,--no-warn-mismatch -G0
  -specs=${PSPDEV}/psp/sdk/lib/prxspecs
  -Wl,-q,-T${PSPDEV}/psp/sdk/lib/linkfile.prx
  ${PSPDEV}/psp/sdk/lib/prxexports.o)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP
  COMMAND ${PSPDEV}/bin/psp-fixup-imports -o cvs2_abi_test.elf $<TARGET_FILE:cvs2_abi_test>
  COMMAND ${PSPDEV}/bin/psp-prxgen cvs2_abi_test.elf cvs2_abi_test.prx
  COMMAND ${PSPDEV}/bin/mksfoex -d MEMSIZE=1 "CvS2 PSP ABI test" PARAM.SFO
  COMMAND ${PSPDEV}/bin/pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_abi_test.prx NULL
  DEPENDS cvs2_abi_test
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
add_custom_target(cvs2_abi_eboot ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/EBOOT.PBP)
