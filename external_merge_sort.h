#ifndef EXTERNAL_MERGE_SORT_H
#define EXTERNAL_MERGE_SORT_H

#include <stdio.h>
#include <stdlib.h>

#include "ip_adress.h"
#include "heap.h"

#define CHUNK_SIZE 10000000 // размер чанка, помещаемого в оперативную память

// разделяем на чанки
int split_sort_chunks(const char *filename);
// читаем из файлов адреса и считаем уникальные
unsigned long long merge_chunks(int num_chunks);

// оптимизация: чтение сразу нескольких ip в буфер для уменьшения обращений к диску
typedef struct {
    FILE *file;
    IPAddress *buffer;
    size_t size;      // сколько элементов в буфере
    size_t pos;       // текущая позиция
} FileBuffer;

#endif