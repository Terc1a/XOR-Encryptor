cmake_minimum_required(VERSION 3.8)
project(XorEncryptor C)

set(CMAKE_C_STANDARD 11)

# --- Цель для GUI-версии ---
add_executable(XorEncryptor_GUI WIN32
    WinMiniApp/gui.c
    WinMiniApp/xor_logic.c
    WinMiniApp/xor_logic.h
)

# Подключаем библиотеки, необходимые для GUI
target_link_libraries(XorEncryptor_GUI PRIVATE user32 gdi32 comdlg32)

# --- Цель для консольной версии ---
add_executable(XorEncryptor_Console
    WinMiniApp/main.c
)

# --- Инструкции для пользователя ---
message(STATUS "Project configured. You can now build the targets:")
message(STATUS "  - XorEncryptor_GUI: The graphical version of the application.")
message(STATUS "  - XorEncryptor_Console: The command-line version of the application.")
