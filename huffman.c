#include "huffman.h"
#include "heap.h"
#include "bitio.h"

static unsigned int total_bits_written = 0;

Node* create_node(unsigned char symbol, unsigned long freq) {
    Node* node = (Node*)calloc(1, sizeof(Node));
    node->symbol = symbol;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

void free_tree(Node* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void generate_codes(Node* root, char* code, int depth, char** codes) {
    if (!root) return;
    if (!root->left && !root->right) {
        code[depth] = '\0';
        codes[root->symbol] = strdup(code);
        return;
    }
    code[depth] = '0';
    generate_codes(root->left, code, depth + 1, codes);
    code[depth] = '1';
    generate_codes(root->right, code, depth + 1, codes);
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

void write_header(FILE* out, unsigned long* freq) {
    fwrite(freq, sizeof(unsigned long), MAX_SYMBOLS, out);
}

void read_header(FILE* in, unsigned long* freq) {
    fread(freq, sizeof(unsigned long), MAX_SYMBOLS, in);
}

void encode_file(const char* input_filename, const char* output_filename) {
    FILE* in = fopen(input_filename, "rb");
    if (!in) { perror("Cannot open input file"); exit(1); }

    unsigned long* freq = build_frequency_table(in);
    Node* root = build_huffman_tree(freq);
    if (!root) {
        fclose(in);
        free(freq);
        return;
    }

    char** codes = (char**)calloc(MAX_SYMBOLS, sizeof(char*));
    char code_buffer[MAX_SYMBOLS];
    generate_codes(root, code_buffer, 0, codes);

    FILE* out = fopen(output_filename, "wb");
    if (!out) { perror("Cannot open output file"); exit(1); }
    write_header(out, freq);

    int c;
    total_bits_written = 0;
    while ((c = fgetc(in)) != EOF) {
        char* code = codes[(unsigned char)c];
        for (int i = 0; code[i]; i++) {
            write_bit(out, code[i] - '0');
            total_bits_written++;
        }
    }
    flush_bits(out);

    fclose(in);
    fclose(out);

    // Вывод статистики
    long input_size = 0;
    in = fopen(input_filename, "rb");
    fseek(in, 0, SEEK_END);
    input_size = ftell(in);
    fclose(in);

    long output_size = 0;
    out = fopen(output_filename, "rb");
    fseek(out, 0, SEEK_END);
    output_size = ftell(out);
    fclose(out);

    double ratio = (double)output_size / (double)input_size;
    printf("Input size: %ld bytes\n", input_size);
    printf("Output size: %ld bytes\n", output_size);
    printf("Compression ratio: %.3f\n", ratio);

    // Очистка
    for (int i = 0; i < MAX_SYMBOLS; i++) free(codes[i]);
    free(codes);
    free_tree(root);
    free(freq);
}

void decode_file(const char* input_filename, const char* output_filename) {
    FILE* in = fopen(input_filename, "rb");
    if (!in) { perror("Cannot open compressed file"); exit(1); }

    unsigned long* freq = (unsigned long*)calloc(MAX_SYMBOLS, sizeof(unsigned long));
    read_header(in, freq);

    Node* root = build_huffman_tree(freq);
    if (!root) {
        fclose(in);
        free(freq);
        return;
    }

    FILE* out = fopen(output_filename, "wb");
    if (!out) { perror("Cannot create decoded file"); exit(1); }

    BitReader* br = create_bit_reader(in);
    Node* current = root;
    int bit;
    while ((bit = read_bit(br)) != -1) {
        current = (bit == 0) ? current->left : current->right;
        if (!current->left && !current->right) {
            fputc(current->symbol, out);
            current = root;
        }
    }
    fclose(out);
    destroy_bit_reader(br);
    fclose(in);
    free_tree(root);
    free(freq);
}