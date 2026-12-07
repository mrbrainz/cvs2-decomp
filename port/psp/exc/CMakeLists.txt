cmake_minimum_required(VERSION 3.20)
project(cvs2exc C)

if(DEFINED ENV{PSPDEV} AND NOT "$ENV{PSPDEV}" STREQUAL "")
  set(PSPDEV "$ENV{PSPDEV}")
else()
  set(_pspdev_candidates
    "${CMAKE_CURRENT_LIST_DIR}/../../../tools/pspdev"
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
  message(FATAL_ERROR "PSPDEV not found. Set PSPDEV to your pspdev root.")
endif()

set(PSPSDK "${PSPDEV}/psp/sdk")
set(EXC_OBJ "${CMAKE_CURRENT_BINARY_DIR}/exc.o")
set(EXC_ELF "${CMAKE_CURRENT_BINARY_DIR}/cvs2exc.elf")
set(EXC_PRX "${CMAKE_CURRENT_BINARY_DIR}/cvs2exc.prx")

add_custom_command(
  OUTPUT "${EXC_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc"
          -O2 -G0 -Wall -D_PSP_FW_VERSION=600
          -I"${PSPDEV}/psp/include"
          -I"${PSPSDK}/include"
          -I"${PSPSDK}/include/libc"
          -c "${CMAKE_CURRENT_SOURCE_DIR}/exc.c" -o "${EXC_OBJ}"
  DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/exc.c"
  COMMENT "Compiling cvs2exc kernel module")

add_custom_command(
  OUTPUT "${EXC_ELF}"
  COMMAND "${PSPDEV}/bin/psp-gcc"
          -L"${PSPDEV}/psp/lib"
          -L"${PSPSDK}/lib"
          -Wl,-q,-T"${PSPSDK}/lib/linkfile.prx"
          -nostartfiles -Wl,-zmax-page-size=128
          "${EXC_OBJ}"
          -nostdlib -lpspdebug -lpspdisplay_driver -lpspge_driver
          -lpspctrl_driver -lpspmodinfo -lpspsdk -lpspkernel
          -o "${EXC_ELF}"
  COMMAND "${PSPDEV}/bin/psp-fixup-imports" "${EXC_ELF}"
  DEPENDS "${EXC_OBJ}"
  COMMENT "Linking cvs2exc.elf")

add_custom_command(
  OUTPUT "${EXC_PRX}"
  COMMAND "${PSPDEV}/bin/psp-prxgen" "${EXC_ELF}" "${EXC_PRX}"
  DEPENDS "${EXC_ELF}"
  COMMENT "Generating cvs2exc.prx")

add_custom_target(cvs2exc ALL DEPENDS "${EXC_PRX}")
