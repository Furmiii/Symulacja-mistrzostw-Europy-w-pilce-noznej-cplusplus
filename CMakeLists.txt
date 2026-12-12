cmake_minimum_required(VERSION 3.10)
project(EuroSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Domyślnie budujemy wersję zoptymalizowaną (dla generatorów jednokonfiguracyjnych, np. Makefile, Ninja).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(euro_simulation
    src/main.cpp
    src/CommandLineOptions.cpp
    src/GroupStage.cpp
    src/KnockoutStage.cpp
    src/MatchSimulator.cpp
    src/ReportPrinter.cpp
    src/TeamLoader.cpp
    src/Tournament.cpp
    src/TournamentStatistics.cpp
)

target_include_directories(euro_simulation PRIVATE include)

if(MSVC)
    # /utf-8 - pliki źródłowe zawierają polskie znaki
    target_compile_options(euro_simulation PRIVATE /W4 /utf-8)
else()
    target_compile_options(euro_simulation PRIVATE -Wall -Wextra -pedantic)
endif()
