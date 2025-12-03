#include "huffman.h"
#include "heap.h"
#include "bitio.h"

Node* create_node(unsigned char symbol, unsigned long freq) {
    Node* n = (Node*)calloc(1, sizeof(Node));
    n->symbol = symbol;
    n->freq = freq;
    return n;
}

void free_tree(Node* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

unsigned long* build_frequency_table(FILE* file) {
    unsigned long* freq = (unsigned long*)calloc(MAX_SYMBOLS, sizeof(unsigned long));
    int c;
    while ((c = fgetc(file)) != EOF) {
        freq[(unsigned char)c]++;
    }
    rewind(file);
    return freq;
}

Node* build_huffman_tree(unsigned long* freq) {
    MinHeap* heap = create_min_heap(MAX_SYMBOLS);
    int symbol_count = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (freq[i] > 0) {
            insert_heap(heap, create_node((unsigned char)i, freq[i]));
            symbol_count++;
        }
    }
    if (symbol_count == 0) return NULL;
    if (symbol_count == 1) {
        Node* only = extract_min(heap);
        Node* dummy = create_node(0, 0);
        Node* root = create_node(0, only->freq);
        root->left = only;
        root->right = dummy;
        free(heap);
        return root;
    }
    return build_tree_from_heap(heap);
}

void generate_codes(Node* root, char* code, int depth, char** codes) {
    if (!root) return;
    if (!root->left && !root->right) {
        code[depth] = '\0';
        codes[root->symbol] = strdup(code);
        return;
    }
    if (root->left) {
        code[depth] = '0';
        generate_codes(root->left, code, depth + 1, codes);
    }
    if (root->right) {
        code[depth] = '1';
        generate_codes(root->right, code, depth + 1, codes);
    }
}

void write_header(FILE* out, unsigned long* freq) {
    fwrite(freq, sizeof(unsigned long), MAX_SYMBOLS, out);
}

void read_header(FILE* in, unsigned long* freq) {
    fread(freq, sizeof(unsigned long), MAX_SYMBOLS, in);
}

void encode_file(const char* input_filename, const char* output_filename) {
    FILE* in = fopen(input_filename, "rb");
    if (!in) { perror("Input file"); exit(1); }

    unsigned long* freq = build_frequency_table(in);
    unsigned long total = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) total += freq[i];

    // === ОБРАБОТКА ПУСТОГО ФАЙЛА ===
    if (total == 0) {
        FILE* out = fopen(output_filename, "wb");
        if (!out) { perror("Output file"); exit(1); }
        unsigned long empty[MAX_SYMBOLS] = {0};
        fwrite(empty, sizeof(unsigned long), MAX_SYMBOLS, out);
        fclose(out);
        fclose(in);
        free(freq);
        printf("File is empty. Compressed file created.\n");
        return;
    }

    Node* root = build_huffman_tree(freq);
    char** codes = (char**)calloc(MAX_SYMBOLS, sizeof(char*));
    char buf[MAX_SYMBOLS];
    generate_codes(root, buf, 0, codes);

    // === ГАРАНТИЯ КОДА "0" ДЛЯ ОДНОГО СИМВОЛА ===
    int unique_count = 0;
    unsigned char sym = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (freq[i] > 0) {
            unique_count++;
            sym = (unsigned char)i;
        }
    }
    if (unique_count == 1) {
        free(codes[sym]);
        codes[sym] = strdup("0");
    }

    FILE* out = fopen(output_filename, "wb");
    write_header(out, freq);

    int c;
    while ((c = fgetc(in)) != EOF) {
        char* code = codes[(unsigned char)c];
        for (int i = 0; code[i]; i++) {
            write_bit(out, code[i] - '0');
        }
    }
    flush_bits(out);

    fclose(in);
    fclose(out);

    // Статистика
    in = fopen(input_filename, "rb");
    fseek(in, 0, SEEK_END);
    long in_size = ftell(in);
    fclose(in);

    out = fopen(output_filename, "rb");
    fseek(out, 0, SEEK_END);
    long out_size = ftell(out);
    fclose(out);

    printf("Input: %ld bytes\n", in_size);
    printf("Output: %ld bytes\n", out_size);
    printf("Ratio: %.3f\n", (double)out_size / (double)in_size);

    for (int i = 0; i < MAX_SYMBOLS; i++) free(codes[i]);
    free(codes);
    free_tree(root);
    free(freq);
}

void decode_file(const char* input_filename, const char* output_filename) {
    FILE* in = fopen(input_filename, "rb");
    if (!in) { perror("Compressed file"); exit(1); }

    unsigned long* freq = (unsigned long*)calloc(MAX_SYMBOLS, sizeof(unsigned long));
    read_header(in, freq);

    unsigned long total = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) total += freq[i];

    // === ОБРАБОТКА ПУСТОГО ФАЙЛА ===
    if (total == 0) {
        FILE* out = fopen(output_filename, "wb");
        if (!out) { perror("Output file"); exit(1); }
        fclose(out);
        free(freq);
        printf("Decoded empty file.\n");
        fclose(in);
        return;
    }

    Node* root = build_huffman_tree(freq);
    // === Проверка для одного символа ===
    int unique_count = 0;
    unsigned char unique_symbol = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (freq[i] > 0) {
            unique_count++;
            unique_symbol = (unsigned char)i;
        }
    }

    if (unique_count == 1) {
        // Специальный случай: только один символ
        FILE* out = fopen(output_filename, "wb");
        if (!out) { perror("Cannot create output file"); exit(1); }

        // Записываем символ столько раз, сколько он встречался
        for (unsigned long i = 0; i < freq[unique_symbol]; i++) {
            fputc(unique_symbol, out);
        }

        fclose(out);
        free(freq);
        free_tree(root);
        printf("Decoded a file with single symbol.\n");
        return;
    }
    FILE* out = fopen(output_filename, "wb");
    if (!out) { perror("Output file"); exit(1); }

    BitReader* br = create_bit_reader(in);
    Node* cur = root;
    int bit;
    while ((bit = read_bit(br)) != -1) {
        cur = (bit == 0) ? cur->left : cur->right;
        if (!cur->left && !cur->right) {
            fputc(cur->symbol, out);
            cur = root;
        }
    }

    fclose(out);
    destroy_bit_reader(br);
    fclose(in);
    free_tree(root);
    free(freq);
}