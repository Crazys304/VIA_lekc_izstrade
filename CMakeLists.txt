cmake_minimum_required(VERSION 3.20)
project(VIA_lekc_izstrade)

set(CMAKE_CXX_STANDARD 14)

# SQLite bibliotēka
find_package(Threads REQUIRED)
add_library(sqlite3 third_party/sqlite/sqlite3.c)
target_include_directories(sqlite3 PUBLIC third_party/sqlite)
target_link_libraries(sqlite3 PUBLIC Threads::Threads ${CMAKE_DL_LIBS})

# Kopīgās funkcijas vienā bibliotēkā
add_library(core functions.cpp database.cpp)
target_include_directories(core PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(core PUBLIC sqlite3)

# Galvenā programma
add_executable(VIA_lekc_izstrade main.cpp)
target_link_libraries(VIA_lekc_izstrade core)

# Testu programma
enable_testing()
add_executable(tests tests.cpp)
target_link_libraries(tests core)
add_test(NAME unit_tests COMMAND tests)