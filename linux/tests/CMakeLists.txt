add_executable(pirates_ship_contracts ship_contracts.cpp)
target_include_directories(pirates_ship_contracts PRIVATE ${ROOT}/src)
target_link_libraries(pirates_ship_contracts PRIVATE win_compat)

add_test(NAME binary_contracts.ship_layout COMMAND pirates_ship_contracts)

add_executable(randcheck randcheck.cpp)
target_link_libraries(randcheck PRIVATE win_compat winshim SDL3::SDL3 pthread dl)

# Native winshim checks are part of the default test build when BUILD_TESTING is enabled.
add_executable(pathcheck pathcheck.cpp)
target_link_libraries(pathcheck PRIVATE win_compat winshim SDL3::SDL3 pthread dl)

add_test(NAME winshim.path_and_text COMMAND pathcheck)
add_test(NAME winshim.random COMMAND randcheck)

add_executable(iocheck iocheck.cpp)
target_link_libraries(iocheck PRIVATE win_compat winshim SDL3::SDL3 pthread dl)
add_test(NAME winshim.file_io COMMAND iocheck)

add_executable(synccheck synccheck.cpp)
target_link_libraries(synccheck PRIVATE win_compat winshim SDL3::SDL3 pthread dl)
add_test(NAME winshim.sync_and_time COMMAND synccheck)

add_executable(misccheck misccheck.cpp)
target_link_libraries(misccheck PRIVATE win_compat winshim SDL3::SDL3 pthread dl)
add_test(NAME winshim.misc_shell_com_version_mmio COMMAND misccheck)
