cmake_minimum_required(VERSION 3.21)

project(libprg
        LANGUAGES C
        VERSION 0.0.1
        DESCRIPTION "Classic data structures in C: lists, queue, stack, hash table and BST")

set(CMAKE_C_STANDARD 11)

add_subdirectory(libprg)

# Example and tests are only built when this is the main project,
# not when it is pulled in by another project via FetchContent
if(PROJECT_IS_TOP_LEVEL)
  add_executable(hash_table_keys examples/hash_table_keys.c)
  target_link_libraries(hash_table_keys libprg)

  enable_testing()
  add_executable(smoke_test tests/smoke_test.c)
  target_link_libraries(smoke_test libprg)
  add_test(NAME smoke_test COMMAND smoke_test)
endif()

# https://cmake.org/cmake/help/book/mastering-cmake/chapter/Packaging%20With%20CPack.html
set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
  # For IDEs indexing
  set_property(GLOBAL PROPERTY USE_FOLDERS ON)
endif()

