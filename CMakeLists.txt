cmake_minimum_required(VERSION 3.14)
project(long C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_CONFIGURATION_TYPES)
  message(STATUS "Multi-config generator detected. Build with: cmake --build . --config Release")
else()
  if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
  endif()
endif()

set(RAYLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(RAYLIB_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(RAYLIB_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory(raylib)

file(GLOB_RECURSE SOURCES src/*.c)
add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE include)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR}/assets)

if(EMSCRIPTEN)
  set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "-s USE_GLFW=3 -s ASYNCIFY --preload-file ${CMAKE_SOURCE_DIR}/assets@/assets"
    )
  set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()
