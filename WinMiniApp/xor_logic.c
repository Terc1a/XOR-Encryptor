#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "xor_logic.h" // Подключаем наш контракт

char* readFileContents(const char* filename, long* out_size) {
    FILE* file = NULL;
    errno_t err = fopen_s(&file, filename, "rb");
    if (err != 0 || file == NULL) {
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    *out_size = ftell(file); // Получаем текущую позицию указателя(а так как он в самом конце, то получаем итоговый размер файла)
    fseek(file, 0, SEEK_SET);

    char* buffer = (char*)malloc(*out_size);
    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }
    fread(buffer, 1, *out_size, file);
    fclose(file);
    return buffer;
}

// Функция для записи данных в файл
int writeFileContents(const char* filename, const char* buffer, long size) {
    FILE* file = NULL;
    errno_t err = fopen_s(&file, filename, "wb");
    if (err != 0 || file == NULL) {
        return 1;
    }
    fwrite(buffer, 1, size, file);
    fclose(file);
    return 0;
}

int perform_xor_operation(const char* key_filename, const char* input_filename, const char* output_filename) {
    long key_size = 0;
    long input_size = 0;

    char* key_data = readFileContents(key_filename, &key_size);
    if (key_data == NULL) {
        return XOR_ERROR_CANT_READ_KEY;
    }
    if (key_size == 0) {
        free(key_data);
        return XOR_ERROR_EMPTY_KEY;
    }

    char* input_data = readFileContents(input_filename, &input_size);
    if (input_data == NULL) {
        free(key_data);
        return XOR_ERROR_CANT_READ_INPUT;
    }

    for (long i = 0; i < input_size; i++) {
        input_data[i] = input_data[i] ^ key_data[i % key_size];
    }

    if (writeFileContents(output_filename, input_data, input_size) != 0) {
        free(key_data);
        free(input_data);
        return XOR_ERROR_CANT_WRITE_OUTPUT;
    }

    free(key_data);
    free(input_data);
    return XOR_SUCCESS;
}
