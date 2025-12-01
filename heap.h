#ifndef HEAP_H
#define HEAP_H

#include "huffman.h"

/**
 * Минимальная куча для эффективного построения дерева Хаффмана
 * Хранит указатели на узлы, упорядоченные по возрастанию частоты
 */
typedef struct {
    int size;        // текущее количество элементов
    int capacity;    // максимальная вместимость
    Node** array;    // массив указателей на узлы
} MinHeap;

MinHeap* create_min_heap(int capacity);
void insert_heap(MinHeap* heap, Node* node);
Node* extract_min(MinHeap* heap);
void heapify(MinHeap* heap, int i);
int parent(int i);
int left(int i);
int right(int i);

/**
 * Строит дерево Хаффмана из кучи: многократно извлекает два минимальных узла,
 * объединяет их и вставляет обратно, пока не останется один узел — корень
 */
Node* build_tree_from_heap(MinHeap* heap);

#endif