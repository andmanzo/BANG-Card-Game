cmake_minimum_required(VERSION 3.24)
project(BANG C)

set(CMAKE_C_STANDARD 99)

add_executable(BANG main.c "Librerie/Libreria Bang.c" "Librerie/Libreria Bang.h" "Librerie/Utility Stampa.c" "Librerie/Utility Stampa.h" "Librerie/Tipi e Macro.h" "Librerie/Allocazioni e Gestione File.c" "Librerie/Allocazioni e Gestione File.h" "Librerie/Input e Interazione.c" "Librerie/Input e Interazione.h" Librerie/Carte.c Librerie/Carte.h "Librerie/Funzioni Primarie.c" "Librerie/Funzioni Primarie.h" "Librerie/Manuale.c" "Librerie/Manuale.h" "Librerie/Automatica.c" "Librerie/Automatica.h" "Librerie/Funzioni AI.c" "Librerie/Funzioni AI.h")
