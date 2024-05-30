cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project(CepGenSuperChic)
enable_language(Fortran)

set(CEPGEN_PATH ${CEPGEN_PATH} $ENV{CEPGEN_PATH})
set(SUPERCHIC_PATH ${SUPERCHIC_PATH} $ENV{SUPERCHIC_PATH})
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake ${CEPGEN_PATH}/cmake)

find_package(CepGen REQUIRED)
find_package(SuperChic REQUIRED)

file(GLOB SOURCES src/*.cpp)
file(GLOB_RECURSE F77_SOURCES src/*.f)

add_library(CepGenSuperChic SHARED ${SOURCES} ${F77_SOURCES})
target_link_libraries(CepGenSuperChic PRIVATE ${SuperChic_LIBRARIES})
target_include_directories(CepGenSuperChic PRIVATE ${PROJECT_SOURCE_DIR} ${CepGen_INCLUDE_DIRS})

file(GLOB_RECURSE input_cards RELATIVE ${PROJECT_SOURCE_DIR} cards/*)
foreach(_files ${input_cards})
  configure_file(${_files} ${_files} COPYONLY)
endforeach()
