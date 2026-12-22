# Bink compatibility layer, using the system FFmpeg libraries for video and audio decoding.
add_library(bink STATIC bink.cpp)
target_include_directories(bink PUBLIC include)
target_include_directories(bink PRIVATE ../miles/src)
target_compile_options(bink PRIVATE -Wall -Wextra)
target_link_libraries(bink PUBLIC PkgConfig::FFMPEG SDL3::SDL3 pthread m atomic)

if(BUILD_TESTING)
  add_executable(bink_test test/bink_test.cpp)
  target_include_directories(bink_test PRIVATE ../miles/include ../miles/src)
  target_compile_options(bink_test PRIVATE -Wall -Wextra)
  target_link_libraries(bink_test PRIVATE bink miles)
endif()
