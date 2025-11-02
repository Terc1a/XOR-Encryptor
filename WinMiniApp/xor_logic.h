#ifndef XOR_LOGIC_H
#define XOR_LOGIC_H

// Коды возврата для нашей функции
#define XOR_SUCCESS 0
#define XOR_ERROR_CANT_READ_KEY 1
#define XOR_ERROR_CANT_READ_INPUT 2
#define XOR_ERROR_CANT_WRITE_OUTPUT 3
#define XOR_ERROR_EMPTY_KEY 4

int perform_xor_operation(const char* key_filename, const char* input_filename, const char* output_filename);

#endif //XOR_LOGIC_H