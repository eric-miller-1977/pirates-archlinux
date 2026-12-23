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

# Physical US-layout character translation used by the WASD and Vim custom maps.
add_executable(keycharcheck keycharcheck.cpp)
target_include_directories(keycharcheck PRIVATE ${ROOT}/src)
target_link_libraries(keycharcheck PRIVATE win_compat SDL3::SDL3)
add_test(NAME linux.keycharcheck COMMAND keycharcheck)
set_tests_properties(linux.keycharcheck PROPERTIES LABELS "linux;unit" TIMEOUT 30)

# Microsoft CRT dialect used by the game for config, save and UI text formatting.
add_executable(crtcheck crtcheck.cpp)
target_link_libraries(crtcheck PRIVATE win_compat winshim SDL3::SDL3 pthread dl)
add_test(NAME winshim.microsoft_crt COMMAND crtcheck)
set_tests_properties(winshim.microsoft_crt PROPERTIES LABELS "linux;unit" TIMEOUT 30)

# Production-linked UTF-8 user-text core API.
add_executable(utf8_text_check utf8_text.cpp ${ROOT}/src/core/Utf8.cpp ${ROOT}/src/core/Utf8Text.cpp)
target_include_directories(utf8_text_check PRIVATE ${ROOT}/src)
add_test(NAME core.utf8_text COMMAND utf8_text_check)
set_tests_properties(core.utf8_text PROPERTIES LABELS "linux;unit" TIMEOUT 30)
