cmake_minimum_required(VERSION 3.16)
project(ScolariteGui VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# -------- Bibliothèque métier (fichiers dans le dossier parent) --------
add_library(core STATIC
    ../Ecole.cpp     ../Ecole.h
    ../Classe.cpp    ../Classe.h
    ../Etudiant.cpp  ../Etudiant.h
    ../Matiere.cpp   ../Matiere.h
    ../Exceptions.h
)
target_include_directories(core PUBLIC ..)

# -------- GUI Qt --------
qt_add_executable(scolarite-gui
    main_gui.cpp
    MainWindow.cpp
    MainWindow.h
)
target_link_libraries(scolarite-gui PRIVATE core Qt6::Widgets)

# -------- Console --------
add_executable(scolarite-console ../main.cpp)
target_link_libraries(scolarite-console PRIVATE core)