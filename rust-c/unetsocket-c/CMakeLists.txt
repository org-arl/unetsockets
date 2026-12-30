# Builds libunetsocket, the C and C++ tests and the examples where there is no
# make, which is to say on Windows. On other systems the Makefiles do the
# same job.
#
#   cmake -S . -B build/cmake
#   cmake --build build/cmake --config Release
#   ctest --test-dir build/cmake -C Release -V    (needs UNET_TEST_PORT)
#
# A program of your own can use this file with add_subdirectory(), and link
# the target `unetsocket` for the static library or `unetsocket_shared` for
# the shared one.

cmake_minimum_required(VERSION 3.21)
project(unetsocket_c C CXX)

set(RUST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(UNETSOCKET_CARGO_PROFILE release CACHE STRING "The cargo profile to build libunetsocket with: release or debug")
set(TARGET_DIR ${RUST_DIR}/target/${UNETSOCKET_CARGO_PROFILE})
if(UNETSOCKET_CARGO_PROFILE STREQUAL "release")
  set(CARGO_FLAGS --release)
endif()

if(WIN32)
  set(STATIC_LIB ${TARGET_DIR}/unetsocket_c.lib)
  set(SHARED_LIB ${TARGET_DIR}/unetsocket_c.dll.lib)
  set(SHARED_RUNTIME ${TARGET_DIR}/unetsocket_c.dll)
  set(SYSTEM_LIBS kernel32 advapi32 ntdll userenv ws2_32 dbghelp bcrypt synchronization)
elseif(APPLE)
  set(STATIC_LIB ${TARGET_DIR}/libunetsocket_c.a)
  set(SHARED_LIB ${TARGET_DIR}/libunetsocket_c.dylib)
  set(SYSTEM_LIBS m pthread)
else()
  set(STATIC_LIB ${TARGET_DIR}/libunetsocket_c.a)
  set(SHARED_LIB ${TARGET_DIR}/libunetsocket_c.so)
  set(SYSTEM_LIBS gcc_s util rt pthread m dl c)
endif()

# The headers of the fjåge C gateway come from the sources that Cargo builds the library with.
execute_process(
  COMMAND cargo metadata --format-version 1
  WORKING_DIRECTORY ${RUST_DIR}
  OUTPUT_VARIABLE metadata
  RESULT_VARIABLE failed)
if(failed)
  message(FATAL_ERROR "cargo metadata failed")
endif()
string(JSON packages LENGTH "${metadata}" packages)
math(EXPR last "${packages} - 1")
foreach(index RANGE ${last})
  string(JSON name GET "${metadata}" packages ${index} name)
  if(name STREQUAL "fjage-c")
    string(JSON manifest GET "${metadata}" packages ${index} manifest_path)
    cmake_path(GET manifest PARENT_PATH fjage_c)
    set(FJAGE_INCLUDE ${fjage_c}/include)
  endif()
endforeach()
if(NOT EXISTS ${FJAGE_INCLUDE}/fjage.h)
  message(FATAL_ERROR "headers of the fjage C gateway not found")
endif()

add_custom_target(unetsocket_build
  COMMAND cargo build ${CARGO_FLAGS} -p unetsocket-c
  WORKING_DIRECTORY ${RUST_DIR}
  BYPRODUCTS ${STATIC_LIB} ${SHARED_LIB})

add_library(unetsocket INTERFACE)
add_dependencies(unetsocket unetsocket_build)
target_include_directories(unetsocket INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${FJAGE_INCLUDE})
target_link_libraries(unetsocket INTERFACE ${STATIC_LIB} ${SYSTEM_LIBS})

add_library(unetsocket_shared INTERFACE)
add_dependencies(unetsocket_shared unetsocket_build)
target_include_directories(unetsocket_shared INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${FJAGE_INCLUDE})
target_link_libraries(unetsocket_shared INTERFACE ${SHARED_LIB})

# Without this option, Microsoft's compiler does not compile the macros in the headers.
if(MSVC)
  target_compile_options(unetsocket INTERFACE /Zc:preprocessor)
  target_compile_options(unetsocket_shared INTERFACE /Zc:preprocessor)
endif()

# What the tests and the examples are compiled with.
function(unetsocket_program name)
  set_target_properties(${name} PROPERTIES
    C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
  if(MSVC)
    target_compile_options(${name} PRIVATE /W3 /WX /utf-8 /Zc:preprocessor)
    target_compile_definitions(${name} PRIVATE _CRT_SECURE_NO_WARNINGS)
  else()
    target_compile_options(${name} PRIVATE -pedantic -Wall -Wextra -Werror)
    get_target_property(sources ${name} SOURCES)
    if(sources MATCHES "\\.c(;|$)")
      target_compile_options(${name} PRIVATE -Wno-override-init)
    endif()
  endif()
endfunction()

if(PROJECT_IS_TOP_LEVEL)
  add_executable(test_names tests/names.c)
  add_executable(test_c tests/test.c)
  add_executable(test_cpp tests/test.cpp)
  add_executable(test_c_shared tests/test.c)
  target_link_libraries(test_names PRIVATE unetsocket)
  target_link_libraries(test_c PRIVATE unetsocket)
  target_link_libraries(test_cpp PRIVATE unetsocket)
  target_link_libraries(test_c_shared PRIVATE unetsocket_shared)
  unetsocket_program(test_names)
  unetsocket_program(test_c)
  unetsocket_program(test_cpp)
  unetsocket_program(test_c_shared)
  if(WIN32)
    add_custom_command(TARGET test_c_shared POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SHARED_RUNTIME} $<TARGET_FILE_DIR:test_c_shared>)
  endif()

  enable_testing()
  add_test(NAME names COMMAND test_names)
  add_test(NAME c COMMAND test_c)
  add_test(NAME cpp COMMAND test_cpp)
  add_test(NAME c_shared COMMAND test_c_shared)

  add_subdirectory(${RUST_DIR}/examples examples)
endif()
