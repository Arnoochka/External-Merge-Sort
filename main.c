#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "external_merge_sort.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    int chunks = split_sort_chunks(argv[1]);

    
    long long result = merge_chunks(chunks);
    
    // Сохраняем результат в выходной файл
    FILE *output_file = fopen(argv[2], "w");
    
    fprintf(output_file, "%lld\n", result);
    fclose(output_file);

    return 0;
}