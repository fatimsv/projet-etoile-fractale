cmake_minimum_required(VERSION 3.29)
project(projet_geometrie)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

add_executable(projet_geometrie
        src/Etoile.cpp
        src/OutilsCreationImage.cpp
        src/TestEtoile4.cpp
)

