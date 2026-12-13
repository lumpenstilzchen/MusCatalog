cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(MusicCatalog VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(catalog_lib STATIC lib/catalog.cpp lib/catalog.h)

target_include_directories(catalog_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/lib)

add_executable(music_catalog main.cpp)

target_link_libraries(music_catalog PRIVATE catalog_lib)
