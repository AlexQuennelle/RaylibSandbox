cmake_minimum_required(VERSION 4.2.1)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_COLOR_DIAGNOSTICS ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
message("Build type: ${CMAKE_BUILD_TYPE}")

option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(CONFIG_USE_ASAN "Whether to enable address sanitizer" ON)
option(CONFIG_USE_UBSAN "Whether to enable undefined behavior sanitizer" ON)

if(NOT EMSCRIPTEN)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION OFF)
else()
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION OFF)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
endif()

if(LINUX AND CONFIG_USE_UBSAN AND NOT EMSCRIPTEN)
    add_compile_options("-fsanitize=undefined")
elseif(LINUX AND CONFIG_USE_ASAN AND NOT EMSCRIPTEN)
    add_compile_options("-fsanitize=address")
endif()

# Change this to match the name of the project directory
project(
    RaylibKickstart
    LANGUAGES CXX C
    VERSION 0.0
)
add_executable("${CMAKE_PROJECT_NAME}")

if(LINUX AND CONFIG_USE_UBSAN AND NOT EMSCRIPTEN)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=undefined")
elseif(LINUX AND CONFIG_USE_ASAN AND NOT EMSCRIPTEN)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
endif()

set(RAYLIB_VERSION 6.0)
find_package(raylib ${RAYLIB_VERSION} QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        URL
        https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
    )
    FetchContent_GetProperties(raylib)
    if (NOT raylib_POPULATED)
        set(FETCHCONTENT_QUIET NO)
        FetchContent_MakeAvailable(raylib)
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    endif()
    target_compile_options(raylib PRIVATE "-w")
endif()

set(IMGUI_VERSION 1.92.7)
find_package(ImGui ${IMGUI_VERSION} QUIET)
if(NOT ImGui_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        ImGui
        GIT_REPOSITORY https://github.com/ocornut/imgui
        GIT_TAG v${IMGUI_VERSION}
    )
    FetchContent_MakeAvailable(ImGui)
    FetchContent_GetProperties(ImGui SOURCE_DIR IMGUI_DIR)
    add_library(
        ImGui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
    )
    target_include_directories(ImGui INTERFACE ${imgui_SOURCE_DIR})
endif()

include(FetchContent)
FetchContent_Declare(
    rlImGui
    GIT_REPOSITORY https://github.com/raylib-extras/rlImGui
    GIT_TAG Raylib_6_0
)
FetchContent_MakeAvailable(rlImGui)
FetchContent_GetProperties(rlImGui SOURCE_DIR RLIMGUI_DIR)

add_library(rlImGui STATIC ${rlimgui_SOURCE_DIR}/rlImGui.cpp)
target_link_libraries(rlImGui PRIVATE ImGui raylib)
target_include_directories(rlImGui INTERFACE ${rlimgui_SOURCE_DIR})
set_target_properties(
    rlImGui
    PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY_DEBUG
    "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE
    "${CMAKE_CURRENT_SOURCE_DIR}/bin/\
${CMAKE_PROJECT_NAME}_${CMAKE_PROJECT_VERSION}"
)

if(NOT EMSCRIPTEN)
    set(CMAKE_CXX_FLAGS
        "-Wall -Wextra -Wnon-virtual-dtor -Wold-style-cast -Wcast-align\
        -Wunused -Woverloaded-virtual -Wpedantic -Wconversion -Wsign-conversion\
        -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wduplicated-cond\
        -Wduplicated-branches -Wlogical-op -Wuseless-cast"
    )
endif()

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

if(EMSCRIPTEN)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS}\
 --shell-file ${CMAKE_CURRENT_SOURCE_DIR}/src/template.html"
  )
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS}\
 --js-library ${CMAKE_CURRENT_SOURCE_DIR}/src/lib.js"
  )
    file(GLOB_RECURSE DATAFILES CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/resources/*"
    )
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    set_target_properties(
        ${CMAKE_PROJECT_NAME}
        PROPERTIES
            LINK_FLAGS
            "--preload-file ../resources@./resources -sALLOW_MEMORY_GROWTH"
    )
endif()

target_compile_definitions(
    ${CMAKE_PROJECT_NAME} PUBLIC $<$<CONFIG:Release>:PRODUCTION_BUILD>
    NAME="${CMAKE_PROJECT_NAME}"
)

set_target_properties(
    "${CMAKE_PROJECT_NAME}"
    PROPERTIES RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin"
               RUNTIME_OUTPUT_DIRECTORY_RELEASE
               "${CMAKE_CURRENT_SOURCE_DIR}/bin/\
${CMAKE_PROJECT_NAME}_${CMAKE_PROJECT_VERSION}"
)
if(EMSCRIPTEN)
    set_target_properties(
        ${CMAKE_PROJECT_NAME}
        PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE
                   "${CMAKE_CURRENT_SOURCE_DIR}/bin/\
${CMAKE_PROJECT_NAME}_${CMAKE_PROJECT_VERSION}_web"
    )
endif()

set(RELEASE_RESOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/bin/\
${CMAKE_PROJECT_NAME}_${CMAKE_PROJECT_VERSION}/resources/"
)
set(DEBUG_RESOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resources/")
if(EMSCRIPTEN)
    set(DEBUG_RESOURCE_DIR "./resources/")
endif()

target_compile_definitions(
    ${CMAKE_PROJECT_NAME}
    PUBLIC
    RESOURCES_PATH=$<IF:$<CONFIG:Release>,"./resources/","${DEBUG_RESOURCE_DIR}">
)

target_compile_features("${CMAKE_PROJECT_NAME}" PRIVATE cxx_std_26)

target_sources("${CMAKE_PROJECT_NAME}" PRIVATE ${MY_SOURCES} )

target_link_libraries(${PROJECT_NAME} raylib ImGui rlImGui)

target_include_directories(
    "${CMAKE_PROJECT_NAME}" PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include/"
)
target_include_directories(
    "${CMAKE_PROJECT_NAME}" PUBLIC SYSTEM "${PROJECT_BINARY_DIR}"
)

if(NOT EMSCRIPTEN)
    add_custom_command(
        TARGET ${CMAKE_PROJECT_NAME}
        POST_BUILD
        COMMAND
        ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        $<IF:$<CONFIG:Release>,"${RELEASE_RESOURCE_DIR}","${DEBUG_RESOURCE_DIR}">
    )
endif()
