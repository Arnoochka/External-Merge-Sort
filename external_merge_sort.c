#include <stdio.h>
#include <stdlib.h>

#include "ip_adress.h"
#include "heap.h"
#include "external_merge_sort.h"

void process_chunk(int count, char lines[][IPV6_STR_LEN], IPAddress *buffer){
    // оптимизация: параллельная обработка
    #pragma omp parallel for
    for (int i = 0; i < count; ++i) {
        unsigned short groups[8];
        char *p = lines[i];
        while (*p) {
            if (*p == '\n' || *p == '\r') *p = 0;
            else *p = tolower((unsigned char)*p);
            p++;
        }
        // производим каннонизацию
        canonicalize(lines[i], groups);
        // конвертируем в байты
        convert_bytes(groups, buffer[i].bytes);
    }
}

void write_unique_chunk(IPAddress *buffer, int count, int chunk_id, char lines[][IPV6_STR_LEN]) {

    process_chunk(count, lines, buffer);
    qsort(buffer, count, sizeof(IPAddress), comp_ip);

    // удаляем дубликаты внутри отсортированного буфера
    int unique_count = 1;

    for (int i = 1; i < count; ++i) {
        if (comp_ip(&buffer[i], &buffer[unique_count - 1]) != 0) {
            buffer[unique_count++] = buffer[i];
        }
    }

    char chunk_name[32];
    sprintf(chunk_name, "chunk_%d.bin", chunk_id);

    FILE *f = fopen(chunk_name, "wb");
    if (f) {
        fwrite(buffer, sizeof(IPAddress), unique_count, f);
        fclose(f);
    }
}


// разделяем на чанки
int split_sort_chunks(const char *filename) {
    FILE *file = fopen(filename, "r");
    char (*lines)[IPV6_STR_LEN] = malloc(sizeof(*lines) * CHUNK_SIZE);

    IPAddress *buffer = (IPAddress*)malloc(sizeof(IPAddress) * CHUNK_SIZE);
    int count = 0;
    int chunk_id = 0;

    // читаем из файла строки и разделяем на чанки
    while (fgets(lines[count], IPV6_STR_LEN, file)) {
        if (strlen(lines[count]) <= 1) continue;
        count++;
        if (count == CHUNK_SIZE) {
            write_unique_chunk(buffer, count, chunk_id, lines);
            chunk_id++;
            count = 0;
        }
    }
    // последний чанк может быть заполнен не до конца => его нужно также отсортировать
    if (count > 0) {
        write_unique_chunk(buffer, count, chunk_id, lines);
        chunk_id++;
    }
    free(lines);
    free(buffer);
    fclose(file);
    return chunk_id;
}


// читаем из файлов адреса и считаем уникальные
// оптимизация: чтение сразу нескольких ip в буфер для уменьшения обращений к диску
unsigned long long merge_chunks(int num_chunks) {
    if (num_chunks == 0) return 0;
    
    // открываем все файлы и создаем кучу, в которой будет храниться элементы из каждого файла
    FileBuffer *buffers = (FileBuffer*)malloc(sizeof(FileBuffer) * num_chunks);
    MinHeap *heap = create_heap(num_chunks);

    size_t buffer_capacity = CHUNK_SIZE / num_chunks;
    if (buffer_capacity == 0) buffer_capacity = 1;

    for (int i = 0; i < num_chunks; i++) {
        char chunk_name[32];
        sprintf(chunk_name, "chunk_%d.bin", i);

        buffers[i].file = fopen(chunk_name, "rb");
        buffers[i].pos = 0;
        buffers[i].size = 0;
        buffers[i].buffer = (IPAddress*)malloc(sizeof(IPAddress) * buffer_capacity);

        if (buffers[i].file) {
            // читаем первый блок адресов в кэш
            buffers[i].size = fread(
                buffers[i].buffer,
                sizeof(IPAddress),
                buffer_capacity,
                buffers[i].file
            );

            if (buffers[i].size > 0) {
                HeapNode node = {buffers[i].buffer[0], i};
                buffers[i].pos = 1;
                heap_push(heap, node);
            }
        }
    }

    unsigned long long unique_count = 0;
    IPAddress prev_ip = {0};
    int first = 1;

    while (heap->size > 0) {
        HeapNode curr = heap_pop(heap); // получаем минимальный элемент

        if (first || comp_ip(&curr.ip, &prev_ip) != 0) {
            unique_count++;
            prev_ip = curr.ip;
            first = 0;
        } // проверяем, был ли такой же ip адрес предыдущим (если не был, то гарантировано это новый адрес, так как в файлах они отсортированы)
        
        // получаем следующий адрес из файла, из которого был взят адрес, добавленный в кучу и добавляем в кучу
        int idx = curr.file_index;

        // если кэш закончился — дочитываем следующий блок
        if (buffers[idx].pos >= buffers[idx].size) {
            buffers[idx].size = fread(
                buffers[idx].buffer,
                sizeof(IPAddress),
                buffer_capacity,
                buffers[idx].file
            );
            buffers[idx].pos = 0;
        }

        // если в кэше есть данные — добавляем следующий адрес в кучу
        if (buffers[idx].pos < buffers[idx].size) {
            HeapNode next_node = {
                buffers[idx].buffer[buffers[idx].pos++],
                idx
            };
            heap_push(heap, next_node);
        }
    }

    // закрываем все файлы и очищаем память
    for (int i = 0; i < num_chunks; i++) {
        if (buffers[i].file) fclose(buffers[i].file);
        free(buffers[i].buffer);

        char chunk_name[32];
        sprintf(chunk_name, "chunk_%d.bin", i);
        remove(chunk_name);
    }

    free(buffers);
    free(heap->data);
    free(heap);
    
    return unique_count;
}
