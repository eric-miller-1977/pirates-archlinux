# The Miles Sound System calls the game makes, as a software mixer on an SDL3 audio stream.
add_library(miles STATIC src/miles.cpp src/decoder.cpp src/hrtf.cpp)
target_include_directories(miles PRIVATE include third_party)
target_link_libraries(miles PRIVATE win_compat)

if(BUILD_TESTING)
  add_executable(miles_test test/miles_test.cpp)
  target_include_directories(miles_test PRIVATE include src)
  target_link_libraries(miles_test PRIVATE miles SDL3::SDL3 pthread m)
endif()
