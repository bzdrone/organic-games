# Builds src/game (with src/lib1 and src/moveserv) using MSYS2 (UCRT64: g++, cmake, ninja).
#   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
#   cmake -S tools -B build -G Ninja && cmake --build build
#   (build/ is a throwaway output folder and is git-ignored)
# The file list follows game.sln: the game, the shared lib1 and the embedded move server.
cmake_minimum_required(VERSION 3.10)
project(organic_game CXX)

set(SRC ${CMAKE_SOURCE_DIR}/../src)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS ON)

file(GLOB GAME_FILES ${SRC}/game/*.cpp)
# Not part of the Windows game: Font.cpp is the older font (WinFont.cpp replaces it),
# PngVideo.cpp and test.cpp are a Linux test harness, Test2.cpp is a test.
list(FILTER GAME_FILES EXCLUDE REGEX "/(Font|PngVideo|test|Test2)\.cpp$")

set(LIB_FILES "")
foreach(n Common Log Options Record Sync WinClock WinConnection WinError)
  list(APPEND LIB_FILES ${SRC}/lib1/${n}.cpp)
endforeach()

# The move server's own Game.cpp and Player.cpp share names with the game's, so they
# are built as a separate library.
set(MS_FILES "")
foreach(n Game GameController MoveDB MoveServer Player WinServer WinFileSet)
  list(APPEND MS_FILES ${SRC}/moveserv/${n}.cpp)
endforeach()
add_library(moveserv_lib STATIC ${MS_FILES})
target_include_directories(moveserv_lib PRIVATE ${SRC}/moveserv ${SRC}/lib1)
target_compile_options(moveserv_lib PRIVATE -fpermissive -w)

add_executable(game WIN32 ${GAME_FILES} ${LIB_FILES})
target_include_directories(game PRIVATE ${SRC}/game ${SRC}/lib1)
target_compile_options(game PRIVATE -fpermissive -w)
target_link_libraries(game moveserv_lib gdi32 wsock32 ws2_32 winmm xinput)

# The stand-alone move server: its own main, the library above, its own Options, Record and
# WinError (lib1 has newer copies the game uses), and lib1's Log, Sync and WinConnection.
set(MS_EXE_FILES ${SRC}/moveserv/Main.cpp ${SRC}/moveserv/Options.cpp ${SRC}/moveserv/Record.cpp
  ${SRC}/moveserv/WinError.cpp ${SRC}/lib1/Log.cpp ${SRC}/lib1/Sync.cpp ${SRC}/lib1/WinConnection.cpp
  ${CMAKE_SOURCE_DIR}/memory_shim.cpp)
add_executable(moveserv ${MS_EXE_FILES})
target_include_directories(moveserv PRIVATE ${SRC}/moveserv ${SRC}/lib1)
target_compile_options(moveserv PRIVATE -fpermissive -w)
target_link_libraries(moveserv moveserv_lib ws2_32 wsock32)
# It reads data\options.ini from its working directory, so it gets its own folder.
set_target_properties(moveserv PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/moveserv)
add_custom_command(TARGET moveserv POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${SRC}/moveserv/data ${CMAKE_BINARY_DIR}/moveserv/data)

# The game reads data\*.ini and data\*.pcx relative to its working directory.
add_custom_command(TARGET game POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${SRC}/game/data ${CMAKE_BINARY_DIR}/data)
# The replacement sprite sheet is redrawn whenever the script or sprites.ini changes.
add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/data/sprites.pcx
  COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/data
  COMMAND python ${CMAKE_SOURCE_DIR}/make_sprites.py ${CMAKE_BINARY_DIR}/data/sprites.pcx
  DEPENDS ${CMAKE_SOURCE_DIR}/make_sprites.py ${SRC}/game/data/sprites.ini)
add_custom_target(sprites ALL DEPENDS ${CMAKE_BINARY_DIR}/data/sprites.pcx)

# Runtime DLLs from the compiler's folder, so game.exe runs without MSYS2 on PATH.
get_filename_component(TOOLBIN ${CMAKE_CXX_COMPILER} DIRECTORY)
foreach(dll libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll)
  add_custom_command(TARGET moveserv POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${TOOLBIN}/${dll} ${CMAKE_BINARY_DIR}/moveserv)
  add_custom_command(TARGET game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${TOOLBIN}/${dll} ${CMAKE_BINARY_DIR})
endforeach()
