cmake_minimum_required(VERSION 3.13)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain")
  else()
    message(FATAL_ERROR "VITASDK ortam degiskeni tanimli degil")
  endif()
endif()
project(EvGenci C)
include("${VITASDK}/share/vita.cmake" REQUIRED)
set(VITA_TITLEID "EVGN00001")
set(VITA_VERSION "01.00")
add_executable(evgenci src/main_vita.c src/gfx.c src/audio.c src/common.c src/resto.c src/scooter.c src/kosu.c src/yayin.c src/oda.c src/onegle.c src/klik.c src/magaza.c src/duzen.c src/game.c)
target_compile_options(evgenci PRIVATE -std=gnu99 -O3 -ffast-math -Wall -Wno-misleading-indentation -Wno-missing-field-initializers)
target_compile_definitions(evgenci PRIVATE SAVE_PATH="ux0:data/evgenci.sav")
target_link_libraries(evgenci m SceDisplay_stub SceCtrl_stub SceTouch_stub SceAudio_stub ScePower_stub)
vita_create_self(evgenci.self evgenci)
# Menu muzigi varsa pakete girer; yoksa oyun kendi muzigini calar
set(MUZIK)
if(EXISTS "${CMAKE_SOURCE_DIR}/muzik/menu.wav")
  set(MUZIK FILE muzik/menu.wav muzik/menu.wav)
endif()
vita_create_vpk(evgenci.vpk ${VITA_TITLEID} evgenci.self VERSION ${VITA_VERSION} NAME "Ev Genci"
  FILE sce_sys/icon0.png sce_sys/icon0.png
  FILE sce_sys/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE sce_sys/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
  FILE sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml
  ${MUZIK})
