# XOR Encryptor

Простой инструмент для шифрования и дешифрования файлов с использованием алгоритма XOR.

Проект включает в себя две версии:
*   **GUI-приложение** (`XorEncryptor_GUI`)
*   **Консольная утилита** (`XorEncryptor_Console`)

## Сборка проекта

Проект использует CMake для сборки. Для компиляции вам понадобится компилятор C (например, GCC, Clang или MSVC) и установленный CMake.

1.  **Создайте директорию для сборки:**

    ```bash
    mkdir build
    cd build
    ```

2.  **Сконфигурируйте проект с помощью CMake:**

    ```bash
    cmake ..
    ```

3.  **Соберите проект:**

    ```bash
    cmake --build .
    ```

    После успешной сборки вы найдете два исполняемых файла в директории `build` (или в поддиректории, соответствующей вашей конфигурации, например `build/Debug`):
    *   `XorEncryptor_GUI.exe`
    *   `XorEncryptor_Console.exe`

## Использование

### GUI-версия (`XorEncryptor_GUI`)

1.  Запустите `XorEncryptor_GUI.exe`.
2.  С помощью кнопок `...` выберите **файл-ключ** и **файл для шифрования/дешифрования**.
3.  Нажмите кнопку **Encrypt / Decrypt**.
4.  В появившемся окне выберите, куда сохранить результат.

### Консольная версия (`XorEncryptor_Console`)

Консольная утилита принимает два аргумента командной строки:
*   `-k` — путь к файлу-ключу.
*   `-f` — путь к файлу, который нужно обработать.

**Пример шифрования:**

```bash
XorEncryptor_Console.exe -k my_secret.key -f document.txt
```

Эта команда создаст файл `document.txt_encrypted.xor`.

**Пример дешифрования:**

```bash
XorEncryptor_Console.exe -k my_secret.key -f document.txt_encrypted.xor
```

Эта команда создаст файл `document.txt_encrypted_decrypted.txt`.
