#include <stdio.h>
#include <string.h>
#include <stdlib.h>


// Функция чтения файла в память
char* readFileContents(const char* filename, long* out_size) {
    FILE* file = NULL;
    // Используем безопасную функцию fopen_s
    errno_t err = fopen_s(&file, filename, "rb");
    if (err != 0 || file == NULL) {
        perror("Error opening file");
        // file здесь закрывать не нужно, так как он не был успешно открыт
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    *out_size = ftell(file); // Получаем текущую позицию указателя(а так как он в самом конце, то получаем итоговый размер файла)
    fseek(file, 0, SEEK_SET);

    char* buffer = (char*)malloc(*out_size); // Выделяем память файлику
    if (buffer == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }
    fread(buffer, 1, *out_size, file); // Записываем файл в буффер
    fclose(file);
    return buffer;
}

// Функция для записи данных в файл
int writeFileContents(const char* filename, const char* buffer, long size) {
    FILE* file = NULL;
    errno_t err = fopen_s(&file, filename, "wb");
    if (err != 0 || file == NULL) {
        perror("Error opening file");
        return 1;
    }
    fwrite(buffer, 1, size, file);
    fclose(file);
    return 0;
}

// Главная функция для работы с файлом
int main(const int argc, char *argv[]) {

    char *key_filename = NULL;
    char *input_filename = NULL;

    if (argc != 5) {
        printf("Usage: %s -k key.txt -f file.txt\n", argv[0]);
        return 1;
    }
    for (int i = 1; i < argc; i+= 2) { // i = 1 потому что i = 0 это название исполняемого файла, которое нас не интересует, поэтому мы его скипаем сразу же
        if (strcmp(argv[i], "-k") == 0 ) {
            key_filename = argv[i+1];
        } else if (strcmp(argv[i], "-f") == 0) {
            input_filename = argv[i+1];
        }
        else {
            printf("Unknown arg: %s\n", argv[i]);
            printf("Usage: %s -k key.txt -f file.txt\n", argv[0]);
            return 1;
        }
    }
    if (key_filename == NULL || input_filename == NULL) {
        printf("Error: both flags are required\n");
        return 1;
    }
    printf("Key is %s\n", key_filename);
    printf("File is %s\n", input_filename);

    long key_size = 0;
    long input_size = 0;

    char* key_data = readFileContents(key_filename, &key_size);
    if (key_data == NULL) {
        return 1;
    }

    char* input_data = readFileContents(input_filename, &input_size);
    if (input_data == NULL) {
        free(key_data); // Это для тех ситуаций, когда у нас ключ ненулевой, а файл нулевой, тогда ключ будет записан, поэтому надо его удалить, чтобы он не забивал в память и не плодил ошибки
        return 1;
    }

    printf("Successfully read key '%s' (%ld bytes)\n", key_filename, key_size);
    printf("Successfully read file '%s' (%ld bytes)\n", input_filename, input_size);

    // Шифрование через XOR
    printf("Encrypting...\n");
    for (long i = 0; i < input_size; i++) {
        input_data[i] = input_data[i] ^ key_data[i % key_size];
    }
    printf("Encryption complete\n");

    char output_filename[260]; // Буфер для имени файла - по стандарту макс длиная пути в винде
    const char* extension = strrchr(input_filename, '.');
    // Проверяем, является ли файл .xor (ДЕШИФРОВАНИЕ)
    if (extension != NULL && strcmp(extension, ".xor") == 0) {
        size_t basename_len = extension - input_filename;
        strncpy_s(output_filename, sizeof(output_filename), input_filename, basename_len);
        strcat_s(output_filename, sizeof(output_filename), "_decrypted.txt");
    } else {
        strcpy_s(output_filename, sizeof(output_filename), input_filename);
        strcat_s(output_filename, sizeof(output_filename), "_encrypted.xor");
    }

    printf("Writing to '%s'...", output_filename);
    if (writeFileContents(output_filename, input_data, input_size) !=0) {
        free(key_data);
        free(input_data);
        return 1;
    }
    printf("Done\n");
    free(key_data);
    free(input_data);
    return 0;
}
