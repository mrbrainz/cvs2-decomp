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
option(CVS2_PSP_PROFILE "Enable PROFILE=1 stage wrappers" OFF)
option(CVS2_PSP_HOTPROF "Count calls per function (hot.txt) for tools/hot_order.py" OFF)
set(CVS2_PSP_HOT_ORDER "${PSP_DIR}/hot_order.ld" CACHE FILEPATH "hot_order.ld for --section-ordering-file (empty = none)")
set(PSP_BUILD_ARGS --out "${PSP_OUT}" --clang "${CMAKE_C_COMPILER}" --pspdev "${PSPDEV}")
if(CVS2_PSP_HOTPROF)
  set(CVS2_PSP_HOT_ORDER "")
  list(APPEND PSP_BUILD_ARGS --function-sections --hotprof)
elseif(CVS2_PSP_HOT_ORDER)
  list(APPEND PSP_BUILD_ARGS --function-sections)
endif()
set(PSP_HEAPMAP_WRAPS "")
if(CVS2_PSP_HEAPMAP)
  list(APPEND PSP_BUILD_ARGS --heapmap)
  set(PSP_HEAPMAP_WRAPS
    -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=memalign -Wl,--wrap=free)
endif()
set(PSP_PROF_WRAPS "")
if(CVS2_PSP_PROFILE)
  set(PSP_PROF_WRAPS
    -Wl,--wrap=VBlankInIrq -Wl,--wrap=Main_Loop
    -Wl,--wrap=begin_render -Wl,--wrap=GameTrans -Wl,--wrap=SysTrans
    -Wl,--wrap=Reload_set -Wl,--wrap=end_render -Wl,--wrap=LoadTask
    -Wl,--wrap=flFlip -Wl,--wrap=flExecuteClay
    -Wl,--wrap=cpsprsyc -Wl,--wrap=nfReload -Wl,--wrap=ADXF_ReadNw
    -Wl,--wrap=flTransSS -Wl,--wrap=flReloadTexture)
endif()

# What psp_build.py reads besides port/psp: a kept build folder must not ship an old game
file(GLOB PSP_GAME_DEPS CONFIGURE_DEPENDS
  "${CVS2_ROOT}/src/*.c" "${CVS2_ROOT}/include/*.h" "${CVS2_ROOT}/port/game/*.c" "${CVS2_ROOT}/port/include/*.h"
  "${CVS2_ROOT}/port/shims/*.[ch]" "${CVS2_ROOT}/port/tools/*.py" "${PSP_DIR}/tools/psp_pointers.py"
  "${CVS2_ROOT}/config/*_pointers.txt" "${CVS2_ROOT}/config/symbol_addrs.txt" "${CVS2_ROOT}/config/library_tus.txt")
add_custom_command(
  OUTPUT ${PSP_OUTPUTS}
  COMMAND ${Python3_EXECUTABLE} "${PSP_DIR}/tools/psp_build.py" ${PSP_BUILD_ARGS}
  DEPENDS "${PSP_DIR}/tools/psp_build.py" ${PSP_GAME_DEPS}
          "${PSP_DIR}/host/psp_main.c"
          "${PSP_DIR}/host/libc_o32.c"
          "${PSP_DIR}/host/psp_stubs.c"
          "${PSP_DIR}/host/psp_clay.c"
          "${PSP_DIR}/host/psp_ss.c"
          "${PSP_DIR}/host/psp_memprofile.c"
          "${PSP_DIR}/host/psp_memprofile.h"
          "${PSP_DIR}/host/psp_mem.c"
          "${PSP_DIR}/host/psp_mem.h"
          "${PSP_DIR}/host/psp_heapmap.c"
          "${PSP_DIR}/host/psp_fpu.c"
          "${PSP_DIR}/host/psp_fpu.h"
          "${PSP_DIR}/host/psp_math_vfpu.c"
          "${PSP_DIR}/host/psp_math_vfpu.h"
          "${PSP_DIR}/host/psp_disc.c"
          "${PSP_DIR}/host/psp_disc.h"
          "${PSP_DIR}/host/psp_disc_io.h"
          "${PSP_DIR}/host/psp_pad.c"
          "${PSP_DIR}/host/psp_pad.h"
          "${PSP_DIR}/host/psp_vblank.c"
          "${PSP_DIR}/host/psp_vblank.h"
          "${PSP_DIR}/host/psp_platform.h"
          "${PSP_DIR}/host/psp_tex_ge.c"
          "${PSP_DIR}/host/psp_tex_ge.h"
          "${PSP_DIR}/host/psp_gu_shim.h"
          "${PSP_DIR}/host/psp_gu_2d.c"
          "${PSP_DIR}/host/psp_gu_2d.h"
          "${PSP_DIR}/host/psp_gu_2d_eabi.h"
          "${PSP_DIR}/host/psp_audio_hw.h"
          "${PSP_DIR}/host/psp_adx_stream.c"
          "${PSP_DIR}/host/psp_adx_stream.h"
          "${PSP_DIR}/host/psp_vag_mix.c"
          "${PSP_DIR}/host/psp_vag_mix.h"
          "${PSP_DIR}/host/psp_snd.c"
          "${PSP_DIR}/host/psp_snd.h"
          "${PSP_DIR}/host/psp_gu_mesh.c"
          "${PSP_DIR}/host/psp_gu_mesh.h"
          "${PSP_DIR}/host/psp_gu_3d_eabi.h"
          "${PSP_DIR}/host/psp_saveui.c"
          "${PSP_DIR}/host/psp_saveui.h"
          "${PSP_DIR}/host/psp_save.h"
          "${PSP_DIR}/host/psp_settings.c"
          "${PSP_DIR}/host/psp_settings.h"
          "${PSP_DIR}/host/psp_1p.c"
          "${PSP_DIR}/host/psp_1p.h"
          "${PSP_DIR}/host/psp_keycfg.c"
          "${PSP_DIR}/host/psp_staff.c"
          "${PSP_DIR}/host/psp_staff.h"
          "${PSP_DIR}/host/psp_parity.c"
          "${PSP_DIR}/host/psp_parity.h"
          "${PSP_DIR}/host/psp_gpu_bridge.c"
          "${PSP_DIR}/host/psp_gpu_bridge.h"
          "${PSP_DIR}/host/psp_snd_bridge.c"
          "${PSP_DIR}/host/psp_snd_bridge.h"
          "${PSP_DIR}/host/psp_prof.c"
          "${PSP_DIR}/host/psp_prof.h"
          "${PSP_DIR}/host/psp_power.c"
          "${PSP_DIR}/host/psp_power.h"
          "${PSP_DIR}/host/psp_vol.c"
          "${PSP_DIR}/host/psp_vol.h"
          "${PSP_DIR}/host/psp_spare.c"
          "${PSP_DIR}/host/psp_pool.h"
          "${PSP_DIR}/host/psp_entry.h"
          "${PSP_DIR}/host/psp_crash.h"
          "${PSP_DIR}/cmake/psp-fp-cc.pl"
          "${PSP_DIR}/include/port_os.h"
  WORKING_DIRECTORY "${CVS2_ROOT}"
  COMMENT "psp_build.py: building o32 game, shims, libm, BSS guest image and adapters")

# Fallback savedata ICON0.PNG C header (original plain design, no game art)
set(PSP_ICON0_H "${CMAKE_BINARY_DIR}/psp_icon0.h")
add_custom_command(
  OUTPUT "${PSP_ICON0_H}"
  COMMAND ${Python3_EXECUTABLE} "${PSP_DIR}/tools/make_icon0.py" "${PSP_ICON0_H}"
  DEPENDS "${PSP_DIR}/tools/make_icon0.py"
  COMMENT "Generating fallback psp_icon0.h")

# Optional XMB art (ICON0 + PIC1) from the user's ISO for dev builds only.
# Release builds (-DCVS2_RELEASE=ON) never read CVS2_ISO and embed 0 disc bytes.
set(CVS2_ISO "${CVS2_ROOT}/Capcom vs SNK 2 PS2.iso" CACHE FILEPATH "Retail ISO for dev XMB art")
option(CVS2_RELEASE "release base EBOOT: never read CVS2_ISO (no XMB art, no game data)" OFF)
if(NOT CVS2_RELEASE AND EXISTS "${CVS2_ISO}")
  add_custom_command(
    OUTPUT "${CMAKE_BINARY_DIR}/xmb/ICON0.PNG" "${CMAKE_BINARY_DIR}/xmb/PIC1.PNG"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/xmb"
    COMMAND ${Python3_EXECUTABLE} "${PSP_DIR}/tools/xmb_art.py" "${CVS2_ISO}" "${CMAKE_BINARY_DIR}/xmb"
    DEPENDS "${PSP_DIR}/tools/xmb_art.py" "${CVS2_ISO}"
    VERBATIM)
  set(PBP_ICON0 xmb/ICON0.PNG)
  set(PBP_PIC1 xmb/PIC1.PNG)
  set(PBP_ART "${CMAKE_BINARY_DIR}/xmb/ICON0.PNG" "${CMAKE_BINARY_DIR}/xmb/PIC1.PNG")
else()
  message(STATUS "EBOOT without XMB art (CVS2_RELEASE=${CVS2_RELEASE} or no CVS2_ISO)")
  set(PBP_ICON0 NULL)
  set(PBP_PIC1 NULL)
  set(PBP_ART "")
endif()

# EABI32 entry & SDK bridges compiled / assembled with psp-gcc
set(PSP_GCC_FLAGS -O2 -G0 -Wall -I "${PSPDEV}/psp/sdk/include" -I "${PSP_DIR}/host" -I "${CMAKE_BINARY_DIR}" -D_PSP_FW_VERSION=600)

set(PSP_ENTRY_OBJ "${CMAKE_BINARY_DIR}/psp_entry.o")
add_custom_command(
  OUTPUT "${PSP_ENTRY_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_entry.c" -o "${PSP_ENTRY_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_entry.c" "${PSP_DIR}/host/psp_entry.h" "${PSP_DIR}/host/psp_platform.h" "${PSP_DIR}/host/psp_crash.h")

# The kernel half of the crash report, carried in the EBOOT as a C array
set(PSP_EXC_DIR "${CMAKE_BINARY_DIR}/exc")
add_custom_command(
  OUTPUT "${CMAKE_BINARY_DIR}/cvs2exc_prx.h"
  COMMAND ${CMAKE_COMMAND} -E make_directory "${PSP_EXC_DIR}"
  COMMAND "${PSPDEV}/bin/psp-gcc" -O2 -G0 -Wall -fno-builtin -D_PSP_FW_VERSION=600 -I "${PSPDEV}/psp/sdk/include"
          -c "${PSP_DIR}/exc/exc.c" -o exc/exc.o
  COMMAND "${PSPDEV}/bin/psp-gcc" -L"${PSPDEV}/psp/sdk/lib" -Wl,-q,-T"${PSPDEV}/psp/sdk/lib/linkfile.prx"
          -nostartfiles -Wl,-zmax-page-size=128 exc/exc.o
          -nostdlib -lpspdebug -lpspdisplay_driver -lpspge_driver -lpspctrl_driver -lpspmodinfo -lpspsdk -lpspkernel
          -o exc/cvs2exc.elf
  COMMAND "${PSPDEV}/bin/psp-fixup-imports" exc/cvs2exc.elf
  COMMAND "${PSPDEV}/bin/psp-prxgen" exc/cvs2exc.elf exc/cvs2exc.prx
  COMMAND ${Python3_EXECUTABLE} "${PSP_DIR}/tools/bin2h.py" exc/cvs2exc.prx cvs2exc_prx cvs2exc_prx.h
  DEPENDS "${PSP_DIR}/exc/exc.c" "${PSP_DIR}/exc/exc_shared.h" "${PSP_DIR}/tools/bin2h.py"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  COMMENT "Building cvs2exc.prx")

set(PSP_CRASH_OBJ "${CMAKE_BINARY_DIR}/psp_crash.o")
add_custom_command(
  OUTPUT "${PSP_CRASH_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_crash.c" -o "${PSP_CRASH_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_crash.c" "${PSP_DIR}/host/psp_crash.h" "${PSP_DIR}/host/psp_entry.h"
          "${PSP_DIR}/host/psp_platform.h" "${PSP_DIR}/exc/exc_shared.h" "${CMAKE_BINARY_DIR}/cvs2exc_prx.h")

set(PSP_DISC_IO_OBJ "${CMAKE_BINARY_DIR}/psp_disc_io.o")
add_custom_command(
  OUTPUT "${PSP_DISC_IO_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_disc_io.c" -o "${PSP_DISC_IO_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_disc_io.c" "${PSP_DIR}/host/psp_disc_io.h")

set(PSP_PLATFORM_OBJ "${CMAKE_BINARY_DIR}/psp_platform.o")
add_custom_command(
  OUTPUT "${PSP_PLATFORM_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_platform.c" -o "${PSP_PLATFORM_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_platform.c" "${PSP_DIR}/host/psp_platform.h")

set(PSP_GU_SHIM_OBJ "${CMAKE_BINARY_DIR}/psp_gu_shim.o")
add_custom_command(
  OUTPUT "${PSP_GU_SHIM_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_gu_shim.c" -o "${PSP_GU_SHIM_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_gu_shim.c" "${PSP_DIR}/host/psp_gu_shim.h")

set(PSP_GU_2D_EABI_OBJ "${CMAKE_BINARY_DIR}/psp_gu_2d_eabi.o")
add_custom_command(
  OUTPUT "${PSP_GU_2D_EABI_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_gu_2d_eabi.c" -o "${PSP_GU_2D_EABI_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_gu_2d_eabi.c" "${PSP_DIR}/host/psp_gu_2d_eabi.h")

set(PSP_GU_3D_EABI_OBJ "${CMAKE_BINARY_DIR}/psp_gu_3d_eabi.o")
add_custom_command(
  OUTPUT "${PSP_GU_3D_EABI_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_gu_3d_eabi.c" -o "${PSP_GU_3D_EABI_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_gu_3d_eabi.c" "${PSP_DIR}/host/psp_gu_3d_eabi.h")

set(PSP_SAVE_OBJ "${CMAKE_BINARY_DIR}/psp_save.o")
add_custom_command(
  OUTPUT "${PSP_SAVE_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_save.c" -o "${PSP_SAVE_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_save.c" "${PSP_DIR}/host/psp_save.h" "${PSP_DIR}/host/psp_entry.h" "${PSP_ICON0_H}")

set(PSP_AUDIO_HW_OBJ "${CMAKE_BINARY_DIR}/psp_audio_hw.o")
add_custom_command(
  OUTPUT "${PSP_AUDIO_HW_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" ${PSP_GCC_FLAGS} -c "${PSP_DIR}/host/psp_audio_hw.c" -o "${PSP_AUDIO_HW_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_audio_hw.c" "${PSP_DIR}/host/psp_audio_hw.h" "${PSP_DIR}/host/psp_fpu.h")

set(PSP_VFPU_OBJ "${CMAKE_BINARY_DIR}/psp_vfpu.o")
add_custom_command(
  OUTPUT "${PSP_VFPU_OBJ}"
  COMMAND "${PSPDEV}/bin/psp-gcc" -x assembler-with-cpp -O2 -G0 -c "${PSP_DIR}/host/psp_vfpu.sx" -o "${PSP_VFPU_OBJ}"
  DEPENDS "${PSP_DIR}/host/psp_vfpu.sx")

set(PSP_HOT_ORDER_FLAG "")
if(CVS2_PSP_HOT_ORDER AND EXISTS "${CVS2_PSP_HOT_ORDER}")
  set(PSP_HOT_ORDER_FLAG "-Wl,--section-ordering-file=${CVS2_PSP_HOT_ORDER}")
endif()

add_custom_command(
  OUTPUT "${CMAKE_BINARY_DIR}/cvs2_psp"
  COMMAND "${PSPDEV}/bin/psp-gcc"
          -L"${PSPDEV}/psp/sdk/lib"
          -Wl,--no-warn-mismatch -fno-use-linker-plugin -G0
          -specs="${PSPDEV}/psp/sdk/lib/prxspecs"
          -Wl,-q,-T"${PSPDEV}/psp/sdk/lib/linkfile.prx"
          "${PSP_ENTRY_OBJ}"
          "${PSP_CRASH_OBJ}"
          "${PSP_DISC_IO_OBJ}"
          "${PSP_PLATFORM_OBJ}"
          "${PSP_GU_SHIM_OBJ}"
          "${PSP_GU_2D_EABI_OBJ}"
          "${PSP_GU_3D_EABI_OBJ}"
          "${PSP_SAVE_OBJ}"
          "${PSP_AUDIO_HW_OBJ}"
          "${PSP_VFPU_OBJ}"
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
          -Wl,--wrap=sdInitN -Wl,--wrap=sdStreamStartN -Wl,--wrap=sdStreamStopN
          -Wl,--wrap=sdStreamPauseN -Wl,--wrap=sdStrVolumeSetN
          -Wl,--wrap=sdStreamFadeOutN -Wl,--wrap=sdStreamFadeInN
          -Wl,--wrap=sdSoundServerN
          -Wl,--wrap=sdPlVoiceLoadN -Wl,--wrap=sdStVoiceLoadN -Wl,--wrap=sdDemoVoiceLoadN
          -Wl,--wrap=sdSelVoiceLoadN -Wl,--wrap=sdContVoiceLoadN -Wl,--wrap=sdOpenVoiceLoadN
          -Wl,--wrap=sdRequestN -Wl,--wrap=sdAllSeOffN -Wl,--wrap=sdAllSoundOffN
          -Wl,--wrap=sdPortSoundOffN -Wl,--wrap=sdStageVoiceOffN
          -Wl,--wrap=sdVolumeSetN -Wl,--wrap=sdVolumeSet2N
          -Wl,--wrap=sdPanSetN -Wl,--wrap=sdSoundModeSetN
          -Wl,--wrap=flps0F00 -Wl,--wrap=flps0D00 -Wl,--wrap=flps0600 -Wl,--wrap=flClear
          -Wl,--wrap=port_draw_triangle -Wl,--wrap=port_draw_triangle_x
          -Wl,--wrap=__truncdfsf2
          -Wl,--wrap=sceGeListUpdateStallAddr
          -Wl,--wrap=NetworkModeMain -Wl,--wrap=staff_roll01
          -Wl,--wrap=flCreateTextureHandle -Wl,--wrap=flCreatePaletteHandle
          -Wl,--wrap=flCreateTextureFromMemory
          -Wl,--wrap=flPS2CreateTextureHandle -Wl,--wrap=flPS2CreatePaletteHandle
          -Wl,--wrap=flUnlockTexture -Wl,--wrap=flUnlockPalette
          -Wl,--wrap=flReleaseTextureHandle -Wl,--wrap=flReleasePaletteHandle
          ${PSP_HEAPMAP_WRAPS}
          ${PSP_PROF_WRAPS}
          ${PSP_HOT_ORDER_FLAG}
          -lpspdebug -lpspdisplay -lpspgu -lpspge -lpsputility -lpspaudio -lpspctrl -lpsprtc -lpsppower -lpspkubridge -lm
          -o "${CMAKE_BINARY_DIR}/cvs2_psp"
  DEPENDS ${PSP_OUTPUTS} "${PSP_ENTRY_OBJ}" "${PSP_CRASH_OBJ}" "${PSP_DISC_IO_OBJ}" "${PSP_PLATFORM_OBJ}" "${PSP_GU_SHIM_OBJ}" "${PSP_GU_2D_EABI_OBJ}" "${PSP_GU_3D_EABI_OBJ}" "${PSP_SAVE_OBJ}" "${PSP_AUDIO_HW_OBJ}" "${PSP_VFPU_OBJ}"
  COMMENT "Linking cvs2_psp relocatable PRX")

add_custom_command(
  OUTPUT "${CMAKE_BINARY_DIR}/EBOOT.PBP"
  COMMAND "${PSPDEV}/bin/psp-fixup-imports" -o cvs2_psp.elf cvs2_psp
  COMMAND "${PSPDEV}/bin/psp-prxgen" cvs2_psp.elf cvs2_psp.prx
  COMMAND "${PSPDEV}/bin/mksfoex" -d MEMSIZE=1 "Capcom vs SNK 2" PARAM.SFO
  COMMAND "${PSPDEV}/bin/pack-pbp" EBOOT.PBP PARAM.SFO ${PBP_ICON0} NULL NULL ${PBP_PIC1} NULL cvs2_psp.prx NULL
  DEPENDS "${CMAKE_BINARY_DIR}/cvs2_psp" ${PBP_ART}
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  COMMENT "Packaging relocatable PRX into EBOOT.PBP")

add_custom_target(cvs2_eboot ALL DEPENDS "${CMAKE_BINARY_DIR}/EBOOT.PBP")
