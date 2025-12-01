#include "heap.h"

MinHeap* create_min_heap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (Node**)malloc(capacity * sizeof(Node*));
    return heap;
}

int parent(int i) { return (i - 1) / 2; }
int left(int i) { return 2 * i + 1; }
int right(int i) { return 2 * i + 2; }

void swap_nodes(Node** a, Node** b) {
    Node* tmp = *a;
    *a = *b;
    *b = tmp;
}

void heapify(MinHeap* heap, int i) {
    int l = left(i), r = right(i), smallest = i;
    if (l < heap->size && heap->array[l]->freq < heap->array[smallest]->freq)
        smallest = l;
    if (r < heap->size && heap->array[r]->freq < heap->array[smallest]->freq)
        smallest = r;
    if (smallest != i) {
        swap_nodes(&heap->array[i], &heap->array[smallest]);
        heapify(heap, smallest);
    }
}

void insert_heap(MinHeap* heap, Node* node) {
    if (heap->size == heap->capacity) return;
    heap->array[heap->size] = node;
    int i = heap->size++;
    while (i != 0 && heap->array[parent(i)]->freq > heap->array[i]->freq) {
        swap_nodes(&heap->array[i], &heap->array[parent(i)]);
        i = parent(i);
    }
}

Node* extract_min(MinHeap* heap) {
    if (heap->size <= 0) return NULL;
    if (heap->size == 1) return heap->array[--heap->size];
    Node* root = heap->array[0];
    heap->array[0] = heap->array[--heap->size];
    heapify(heap, 0);
    return root;
}

Node* build_tree_from_heap(MinHeap* heap) {
    while (heap->size != 1) {
        Node* left = extract_min(heap);
        Node* right = extract_min(heap);
        Node* merged = create_node(0, left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        insert_heap(heap, merged);
    }
    Node* root = extract_min(heap);
    free(heap->array);
    free(heap);
    return root;
}