# Builds src/game with MSYS2 (UCRT64: g++, cmake, ninja). The sources are not modified.
#   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
#   cmake -S tools -B build -G Ninja && cmake --build build
#   (build/ is a throwaway output folder and is git-ignored)
cmake_minimum_required(VERSION 3.10)
project(organic_game2 CXX)

set(SRC ${CMAKE_SOURCE_DIR}/../src/game)
set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_EXTENSIONS ON)

# Same file list as bcc.mak, plus Record/Sync/Interface/Team that it leaves out.
set(NAMES WinMain App Input WinClock WinVideo Log WinError Random Options Image
  ImageFile Palette Camera World Sprite Object Collision Mission Mission1 WinFont
  Session Player Move WinConnection Server StaticObject Ship Cargo Tree Bullet
  Record Sync Interface Team)
set(FILES "")
foreach(n ${NAMES})
  list(APPEND FILES ${SRC}/${n}.cpp)
endforeach()

add_executable(game2 WIN32 ${FILES})
target_compile_options(game2 PRIVATE -fpermissive -w)
target_link_libraries(game2 gdi32 wsock32 winmm)

# The game reads data\*.ini and data\sprites.pcx relative to its working directory.
set(DATA ${CMAKE_BINARY_DIR}/data)
add_custom_command(TARGET game2 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${SRC}/data ${DATA}/../data
  COMMAND python ${CMAKE_SOURCE_DIR}/make_sprites.py ${CMAKE_BINARY_DIR}/data/sprites.pcx)

# Runtime DLLs from the compiler's folder, so game2.exe runs without MSYS2 on PATH.
get_filename_component(TOOLBIN ${CMAKE_CXX_COMPILER} DIRECTORY)
foreach(dll libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll)
  add_custom_command(TARGET game2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${TOOLBIN}/${dll} ${CMAKE_BINARY_DIR})
endforeach()
