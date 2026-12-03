add_executable(cipl_flasher)

target_sources(cipl_flasher PRIVATE crt0.c main.c flasher.c)
target_compile_options(cipl_flasher PRIVATE -O2 -G0 -Wall -fshort-wchar)
target_link_options(cipl_flasher PRIVATE -nostartfiles -nostdlib)
target_link_libraries(cipl_flasher PRIVATE
   pspsdk
   vlfgui
   vlfgu
   vlfutils
   vlflibc
   pspgum
   pspgu
   psppower
   pspkubridge
   pspsystemctrl_user
   arkctrl
   pspiplupdate
   pspkbootiupdate
   kpspident
   pspdebug
   pspdisplay
   pspge
   pspctrl
   pspnet
   pspnet_apctl
   pspuser
   pspmodinfo
   gcc
)

create_pbp_file(
   TARGET cipl_flasher
   TITLE "ARK cIPL Flasher"
   ICON_PATH ${CMAKE_CURRENT_SOURCE_DIR}/res/icon0.png
   BACKGROUND_PATH ${CMAKE_CURRENT_SOURCE_DIR}/res/pic1.png
   BUILD_PRX
)