cmake_minimum_required(VERSION 3.14)
project(MusicLibrarySystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include headers from the include/ directory
include_directories(${PROJECT_SOURCE_DIR}/include)

# Gather all source files
set(SOURCES
    src/main.cpp
    src/Song.cpp
    src/Playlist.cpp
    src/ManualPlaylist.cpp
    src/SmartPlaylist.cpp
    src/MusicLibrary.cpp
    src/PlaylistManager.cpp
    src/MusicPlayer.cpp
    src/FileStorage.cpp
    src/UI.cpp
)

add_executable(music_library ${SOURCES})

# Ensure data directory exists at build time
file(MAKE_DIRECTORY ${PROJECT_SOURCE_DIR}/data)
