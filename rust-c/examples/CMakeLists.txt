# Builds the C and C++ examples where there is no make. It is used from
# ../unetsocket-c/CMakeLists.txt, which builds the library and defines
# `unetsocket`.

foreach(example tx rx lookup param plvl txsignal rxsignal)
  add_executable(example_c_${example} c/${example}.c c/support.c)
  add_executable(example_cpp_${example} cpp/${example}.cpp cpp/support.cpp)
  foreach(program example_c_${example} example_cpp_${example})
    target_link_libraries(${program} PRIVATE unetsocket)
    unetsocket_program(${program})
  endforeach()
endforeach()
