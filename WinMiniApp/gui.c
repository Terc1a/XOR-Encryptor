#include <windows.h>
#include <stdio.h> // для sprintf_s
#include <Commdlg.h>
#include "xor_logic.h" // Подключаем нашу логику

// Идентификаторы для наших элементов управления
#define IDC_KEY_BUTTON 101
#define IDC_FILE_BUTTON 102
#define IDC_EXECUTE_BUTTON 103
#define IDC_KEY_EDIT 104
#define IDC_FILE_EDIT 105

void OpenFileDialog(HWND hwnd, int edit_control_id) {
    OPENFILENAME ofn;
    char szFile[MAX_PATH] = { 0 };

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileName(&ofn) == TRUE) {
        SetDlgItemText(hwnd, edit_control_id, ofn.lpstrFile);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg)
    {
        case WM_CREATE: {
            CreateWindow("STATIC", "Key File:", WS_VISIBLE | WS_CHILD, 10, 10, 80, 20, hwnd, NULL, NULL, NULL);
            CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 100, 10, 280, 20, hwnd, (HMENU)IDC_KEY_EDIT, NULL, NULL);
            CreateWindow("BUTTON", "...", WS_VISIBLE | WS_CHILD, 390, 10, 30, 20, hwnd, (HMENU)IDC_KEY_BUTTON, NULL, NULL);

            CreateWindow("STATIC", "Input File:", WS_VISIBLE | WS_CHILD, 10, 40, 80, 20, hwnd, NULL, NULL, NULL);
            CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 100, 40, 280, 20, hwnd, (HMENU)IDC_FILE_EDIT, NULL, NULL);
            CreateWindow("BUTTON", "...", WS_VISIBLE | WS_CHILD, 390, 40, 30, 20, hwnd, (HMENU)IDC_FILE_BUTTON, NULL, NULL);

            CreateWindow("BUTTON", "Encrypt / Decrypt", WS_VISIBLE | WS_CHILD, 150, 80, 150, 30, hwnd, (HMENU)IDC_EXECUTE_BUTTON, NULL, NULL);
            break;
        }
        case WM_COMMAND: {
            switch (LOWORD(wParam)) {
                case IDC_KEY_BUTTON:
                    OpenFileDialog(hwnd, IDC_KEY_EDIT);
                    break;
                case IDC_FILE_BUTTON:
                    OpenFileDialog(hwnd, IDC_FILE_EDIT);
                    break;
                case IDC_EXECUTE_BUTTON: {
                    char key_path[MAX_PATH];
                    char file_path[MAX_PATH];
                    GetDlgItemText(hwnd, IDC_KEY_EDIT, key_path, MAX_PATH);
                    GetDlgItemText(hwnd, IDC_FILE_EDIT, file_path, MAX_PATH);

                    if (key_path[0] == '\0' || file_path[0] == '\0') {
                        MessageBox(hwnd, "Please select both key file and input file.", "Input Error", MB_OK | MB_ICONWARNING);
                        break;
                    }

                    // 1. Генерируем ПРЕДЛАГАЕМОЕ имя файла
                    char suggested_path[MAX_PATH];
                    const char* extension = strrchr(file_path, '.');
                    if (extension != NULL && strcmp(extension, ".xor") == 0) {
                        size_t basename_len = extension - file_path;
                        strncpy_s(suggested_path, sizeof(suggested_path), file_path, basename_len);
                        strcat_s(suggested_path, sizeof(suggested_path), "_decrypted.txt");
                    } else {
                        strcpy_s(suggested_path, sizeof(suggested_path), file_path);
                        strcat_s(suggested_path, sizeof(suggested_path), ".xor");
                    }

                    // 2. Вызываем диалог "Сохранить как..."
                    OPENFILENAME ofn;
                    char chosen_path[MAX_PATH];
                    strcpy_s(chosen_path, sizeof(chosen_path), suggested_path); // Копируем предлагаемый путь
                    ZeroMemory(&ofn, sizeof(ofn));
                    ofn.lStructSize = sizeof(ofn);
                    ofn.hwndOwner = hwnd;
                    ofn.lpstrFile = chosen_path;
                    ofn.nMaxFile = sizeof(chosen_path);
                    ofn.lpstrFilter = "All Files\0*.*\0";
                    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT; // Спрашивать, если файл существует

                    // 3. Если пользователь выбрал файл и нажал "Сохранить"
                    if (GetSaveFileName(&ofn) == TRUE) {
                        int result = perform_xor_operation(key_path, file_path, chosen_path);

                        char message[512];
                        if (result == XOR_SUCCESS) {
                            sprintf_s(message, sizeof(message), "Operation successful!\nOutput file: %s", chosen_path);
                            MessageBox(hwnd, message, "Success", MB_OK | MB_ICONINFORMATION);
                        } else {
                            const char* error_text = "An unknown error occurred.";
                            if (result == XOR_ERROR_CANT_READ_KEY) error_text = "Failed to read key file.";
                            if (result == XOR_ERROR_CANT_READ_INPUT) error_text = "Failed to read input file.";
                            if (result == XOR_ERROR_CANT_WRITE_OUTPUT) error_text = "Failed to write output file.";
                            if (result == XOR_ERROR_EMPTY_KEY) error_text = "Key file cannot be empty.";
                            MessageBox(hwnd, error_text, "Operation Failed", MB_OK | MB_ICONERROR);
                        }
                    }
                    break;
                }
            }
            break;
        }
        case WM_CLOSE:
            DestroyWindow(hwnd);
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "XorAppClass";

    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(0, CLASS_NAME, "XOR Encryptor", WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 450, 160,
        NULL, NULL, hInstance, NULL);

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);

    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}