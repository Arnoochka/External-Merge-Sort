#ifndef IP_ADDRESS_H
#define IP_ADDRESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define IPV6_SIZE 16        // размер IPV6 при переводе в байтовый формат
#define IPV6_STR_LEN 40     // размер IPV6 строки в каноническом виде

// Структура для хранения сырых байтов IP-адреса
typedef struct {
    unsigned char bytes[IPV6_SIZE];
} IPAddress;

// каннонизация IP адресов
void canonicalize(const char *ip, unsigned short *groups);
// оптимизация: конвертация в байты для небольшого ускорения и записи в файлы
void convert_bytes(const unsigned short *groups, unsigned char *out);
// компаратор для ip адресов в байтово представлении
int comp_ip(const void *a, const void *b);

#endif