#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Максимальное количество символов (все возможные байты: 0–255)
#define MAX_SYMBOLS 256

/**
 * Структура узла дерева Хаффмана
 * - symbol: символ (только для листьев)
 * - freq: частота символа (или суммарная частота для внутренних узлов)
 * - left, right: указатели на дочерние узлы
 */
typedef struct Node {
    unsigned char symbol;
    unsigned long freq;
    struct Node *left, *right;
} Node;

// === Функции для работы с деревом ===

/**
 * Создаёт новый узел дерева
 * symbol — символ (для листьев); для внутренних узлов не используется
 * freq — частота (вес) узла
 * Указатель на созданный узел
 */
Node* create_node(unsigned char symbol, unsigned long freq);

/**
 * Освобождает память, занимаемую деревом
 */
void free_tree(Node* root);

/**
 * Генерирует коды Хаффмана для всех символов
 * root — корень дерева
 * code — буфер для текущего кода
 * depth — текущая глубина в дереве
 * codes — массив указателей на строки кодов (индекс — символ)
 */
void generate_codes(Node* root, char* code, int depth, char** codes);

// === Основные функции кодирования/декодирования ===

/**
 * Кодирует входной файл и сохраняет результат в сжатый файл
 * Формат выходного файла:
 *   - Заголовок: 256 × unsigned long (таблица частот)
 *   - Закодированный битовый поток
 */
void encode_file(const char* input_filename, const char* output_filename);

/**
 * Декодирует сжатый файл по таблице частот и сохраняет восстановленный файл
 */
void decode_file(const char* input_filename, const char* output_filename);

// === Вспомогательные функции ===

/**
 * Считывает входной файл и строит таблицу частот (массив из 256 элементов)
 */
unsigned long* build_frequency_table(FILE* file);

/**
 * Строит дерево Хаффмана на основе таблицы частот
 */
Node* build_huffman_tree(unsigned long* freq);

/**
 * Записывает таблицу частот в выходной файл (заголовок сжатого файла)
 */
void write_header(FILE* out, unsigned long* freq);

/**
 * Читает таблицу частот из заголовка сжатого файла
 */
void read_header(FILE* in, unsigned long* freq);

#endif