cmake_minimum_required(VERSION 3.16)
project(bst_vs_avl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_SOURCE_DIR}/src)

# Tất cả file .cpp trong src/ (trừ bench.cpp) dùng chung cho test và bench
file(GLOB_RECURSE LIB_SRC CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(FILTER LIB_SRC EXCLUDE REGEX "bench\\.cpp$")

if(MSVC)
  set(WARN_FLAGS /W4)
else()
  set(WARN_FLAGS -Wall -Wextra)
endif()

# ---- Các target test: KHÔNG đặt NDEBUG để assert luôn bật ----
enable_testing()
file(GLOB TEST_SRC CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.cpp)
foreach(test_file ${TEST_SRC})
  get_filename_component(test_name ${test_file} NAME_WE)
  add_executable(${test_name} ${test_file} ${LIB_SRC})
  target_compile_options(${test_name} PRIVATE ${WARN_FLAGS})
  if(NOT MSVC)
    target_compile_options(${test_name} PRIVATE -O1 -g -UNDEBUG)
  endif()
  add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# ---- Target bench: -O2, tắt assert ----
if(EXISTS ${CMAKE_SOURCE_DIR}/src/bench.cpp)
  add_executable(bench src/bench.cpp ${LIB_SRC})
  target_compile_options(bench PRIVATE ${WARN_FLAGS})
  if(MSVC)
    target_compile_options(bench PRIVATE /O2 /DNDEBUG)
  else()
    target_compile_options(bench PRIVATE -O2 -DNDEBUG)
  endif()
endif()
