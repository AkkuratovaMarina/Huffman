#include "huffman.h"

/**
 * Выводит справку по использованию программы
 */
void print_usage(const char* prog) {
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s encode <input_file> <output_compressed>\n", prog);
    fprintf(stderr, "  %s decode <input_compressed> <output_restored>\n", prog);
}

/**
 * Основная функция
 * Принимает 3 аргумента: режим (encode/decode), входной файл, выходной файл
 */
int main(int argc, char* argv[]) {
    if (argc != 4) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "encode") == 0) {
        encode_file(argv[2], argv[3]);
    } else if (strcmp(argv[1], "decode") == 0) {
        decode_file(argv[2], argv[3]);
    } else {
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}