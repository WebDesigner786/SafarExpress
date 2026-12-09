cmake_minimum_required(VERSION 3.16)
project(SafarExpress C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# raylib is the library we use to draw the window, shapes and text.
# CMake downloads it automatically the first time we build.
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(SafarExpress
    src/main.cpp
    src/logic.cpp
    src/filehandler.cpp
    src/widgets.cpp
    src/screens.cpp
)
target_include_directories(SafarExpress PRIVATE include)
target_link_libraries(SafarExpress raylib)

# put the .exe in the project folder so it finds data/ and assets/
set_target_properties(SafarExpress PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}
)

# MinGW (MSYS2): no black console window, and no extra DLLs needed
if(MINGW)
    target_link_options(SafarExpress PRIVATE -mwindows -static)
endif()
