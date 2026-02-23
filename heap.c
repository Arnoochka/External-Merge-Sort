#include "heap.h"

// создание кучи
MinHeap* create_heap(int capacity) {
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->data = (HeapNode*)malloc(sizeof(HeapNode) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

// свап двух нод
void swap_nodes(HeapNode *a, HeapNode *b) {
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

// нахождение минимального элемента в куче
void min_heapify(MinHeap *heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && comp_ip(&heap->data[left].ip, &heap->data[smallest].ip) < 0)
        smallest = left;
    if (right < heap->size && comp_ip(&heap->data[right].ip, &heap->data[smallest].ip) < 0)
        smallest = right;

    if (smallest != idx) {
        swap_nodes(&heap->data[idx], &heap->data[smallest]);
        min_heapify(heap, smallest);
    }
}

// добавление в кучу
void heap_push(MinHeap *heap, HeapNode node) {
    if (heap->size == heap->capacity) return;
    int i = heap->size++;
    heap->data[i] = node;
    while (i != 0 && comp_ip(&heap->data[(i - 1) / 2].ip, &heap->data[i].ip) > 0) {
        swap_nodes(&heap->data[i], &heap->data[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// извлечение элемента из кучи
HeapNode heap_pop(MinHeap *heap) {
    HeapNode root = heap->data[0];
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;
    min_heapify(heap, 0);
    return root;
}