cmake_minimum_required(VERSION 3.20)
project(cvs2_psp C)

if(NOT CVS2_PSP)
  message(FATAL_ERROR "Use -DCMAKE_TOOLCHAIN_FILE=port/cmake/psp-clang.cmake")
endif()

get_filename_component(CVS2_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(PSP_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(PSP_OUT "${CMAKE_BINARY_DIR}/psp_objs")
set(PSP_OUTPUTS
  "${PSP_OUT}/libcvs2_game.a"
  "${PSP_OUT}/libcvs2_shims.a"
  "${PSP_OUT}/libcvs2_libm.a"
  "${PSP_OUT}/guest_image.o"
  "${PSP_OUT}/guest_fixups.o"
  "${PSP_OUT}/holes.o"
  "${PSP_OUT}/adapters.o"
)

option(CVS2_PSP_HEAPMAP "Enable malloc heapmap diagnostic" OFF)
set(PSP_BUILD_ARGS --out "${PSP_OUT}" --clang "${CMAKE_C_COMPILER}" --pspdev "${PSPDEV}")
set(PSP_HEAPMAP_WRAPS "")
if(CVS2_PSP_HEAPMAP)
  list(APPEND PSP_BUILD_ARGS --heapmap)
  set(PSP_HEAPMAP_WRAPS
    -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=memalign -Wl,--wrap=free)
endif()

add_custom_command(
  OUTPUT ${PSP_OUTPUTS}
  COMMAND ${Python3_EXECUTABLE} "${PSP_DIR}/tools/psp_build.py" ${PSP_BUILD_ARGS}
  DEPENDS "${PSP_DIR}/tools/psp_build.py"
          "${PSP_DIR}/host/psp_main.c"
          "${PSP_DIR}/host/libc_o32.c"
          "${PSP_DIR}/host/psp_stubs.c"
          "${PSP_DIR}/host/psp_clay.c"
          "${PSP_DIR}/host/psp_memprofile.c"
          "${PSP_DIR}/host/psp_memprofile.h"
          "${PSP_DIR}/host/psp_mem.c"
          "${PSP_DIR}/host/psp_mem.h"
          "${PSP_DIR}/host/psp_heapmap.c"
          "${PSP_DIR}/host/psp_entry.h"
          "${PSP_DIR}/include/port_os.h"
  WORKING_DIRECTORY "${CVS2_ROOT}"
  COMMENT "psp_build.py: building o32 game, shims, libm, BSS guest image and adapters")

# EABI32 entry compiled with psp-gcc
set(PSP_ENTRY_OBJ "${CMAKE_BINARY_DIR}/psp_entry.o")
add_custom_command(
  OUTPUT "${PSP_ENTRY_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" -O2 -G0 -Wall -I"${PSPDEV}/psp/sdk/include" -D_PSP_FW_VERSION=600
          -c "${PSP_DIR}/host/psp_entry.c" -o "${PSP_ENTRY_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_entry.c" "${PSP_DIR}/host/psp_entry.h")

add_custom_command(
  OUTPUT "${CMAKE_BINARY_DIR}/cvs2_psp"
  COMMAND "${PSPDEV}/bin/psp-gcc"
          -L"${PSPDEV}/psp/sdk/lib"
          -Wl,--no-warn-mismatch -fno-use-linker-plugin -G0
          -specs="${PSPDEV}/psp/sdk/lib/prxspecs"
          -Wl,-q,-T"${PSPDEV}/psp/sdk/lib/linkfile.prx"
          "${PSP_ENTRY_OBJ}"
          "${PSP_OUT}/guest_image.o"
          "${PSP_OUT}/guest_fixups.o"
          "${PSP_OUT}/adapters.o"
          -Wl,--start-group
          "${PSP_OUT}/libcvs2_shims.a"
          "${PSP_OUT}/libcvs2_game.a"
          "${PSP_OUT}/libcvs2_libm.a"
          -Wl,--end-group
          "${PSP_OUT}/holes.o"
          "${PSPDEV}/psp/sdk/lib/prxexports.o"
          -Wl,--wrap=fseeko -Wl,--wrap=lseek
          -Wl,--wrap=fputs -Wl,--wrap=fputc -Wl,--wrap=puts -Wl,--wrap=putchar
          -Wl,--wrap=sdStreamStartN -Wl,--wrap=sdInitN
          -Wl,--wrap=sdPlVoiceLoadN -Wl,--wrap=sdStVoiceLoadN
          -Wl,--wrap=sdDemoVoiceLoadN -Wl,--wrap=sdSelVoiceLoadN
          -Wl,--wrap=sdContVoiceLoadN -Wl,--wrap=sdOpenVoiceLoadN
          -Wl,--wrap=flps0F00 -Wl,--wrap=flps0D00 -Wl,--wrap=flps0600 -Wl,--wrap=flClear
          -Wl,--wrap=port_draw_triangle -Wl,--wrap=port_draw_triangle_x
          ${PSP_HEAPMAP_WRAPS}
          -lpspdebug -lpspdisplay -lpspge -lpspctrl -lpsprtc -lpsppower -lm
          -o "${CMAKE_BINARY_DIR}/cvs2_psp"
  DEPENDS ${PSP_OUTPUTS} "${PSP_ENTRY_OBJ}"
  COMMENT "Linking cvs2_psp relocatable PRX")

add_custom_command(
  OUTPUT "${CMAKE_BINARY_DIR}/EBOOT.PBP"
  COMMAND "${PSPDEV}/bin/psp-fixup-imports" -o cvs2_psp.elf cvs2_psp
  COMMAND "${PSPDEV}/bin/psp-prxgen" cvs2_psp.elf cvs2_psp.prx
  COMMAND "${PSPDEV}/bin/mksfoex" -d MEMSIZE=1 "Capcom vs SNK 2" PARAM.SFO
  COMMAND "${PSPDEV}/bin/pack-pbp" EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL cvs2_psp.prx NULL
  DEPENDS "${CMAKE_BINARY_DIR}/cvs2_psp"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  COMMENT "Packaging relocatable PRX into EBOOT.PBP")

add_custom_target(cvs2_eboot ALL DEPENDS "${CMAKE_BINARY_DIR}/EBOOT.PBP")
