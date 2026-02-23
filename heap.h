#ifndef HEAP_H
#define HEAP_H
#include "ip_adress.h"

// оптимизация: использование двоичной кучи для получения самого малого элемента за log(n)

typedef struct {
    IPAddress ip;
    int file_index;
} HeapNode;

typedef struct {
    HeapNode *data;
    int size;
    int capacity;
} MinHeap;

// создание кучи
MinHeap* create_heap(int capacity);
// свап двух нод
void swap_nodes(HeapNode *a, HeapNode *b);
// нахождение минимального элемента в куче
void min_heapify(MinHeap *heap, int idx);
// добавление в кучу
void heap_push(MinHeap *heap, HeapNode node);
// извлечение элемента из кучи
HeapNode heap_pop(MinHeap *heap) ;
#endif 