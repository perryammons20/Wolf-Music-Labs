cmake_minimum_required(VERSION 3.24)
project(WolfMusicLabs VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# SDL3 supplies the initial cross-platform application shell.
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.10
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)

# miniaudio is a single-header audio I/O library.
FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.22
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(miniaudio)
if(NOT miniaudio_POPULATED)
    FetchContent_Populate(miniaudio)
endif()

add_library(wml_audio
    Source/AudioEngine.cpp
    Source/BasicSynth.cpp
    Source/miniaudio_impl.cpp
)
target_include_directories(wml_audio
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source
    PRIVATE ${miniaudio_SOURCE_DIR}
)
target_compile_features(wml_audio PUBLIC cxx_std_17)

if(WIN32)
    target_link_libraries(wml_audio PRIVATE ole32 uuid winmm)
elseif(APPLE)
    target_link_libraries(wml_audio PRIVATE
        "-framework CoreFoundation"
        "-framework AudioToolbox"
        "-framework CoreAudio"
    )
elseif(ANDROID)
    target_link_libraries(wml_audio PRIVATE log android OpenSLES)
endif()

add_executable(WolfMusicLabs Source/main.cpp)
target_link_libraries(WolfMusicLabs PRIVATE wml_audio SDL3::SDL3)

if(MSVC)
    target_compile_options(wml_audio PRIVATE /W4 /permissive-)
    target_compile_options(WolfMusicLabs PRIVATE /W4 /permissive-)
else()
    target_compile_options(wml_audio PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(WolfMusicLabs PRIVATE -Wall -Wextra -Wpedantic)
endif()
