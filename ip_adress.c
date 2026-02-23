#include "ip_adress.h"
// каннонизация IP адресов
void canonicalize(const char *ip, unsigned short *groups) {
    char temp_ip[IPV6_STR_LEN];
    strncpy(temp_ip, ip, IPV6_STR_LEN - 1);
    temp_ip[IPV6_STR_LEN - 1] = '\0';
    int group_count = 0;

    char *double_colon = strstr(temp_ip, "::");

    if (double_colon) {
        *double_colon = '\0';
        char *left_part = temp_ip;
        char *right_part = double_colon + 2;

        unsigned short left_groups[8];
        int l_count = 0;
        unsigned short right_groups[8];
        int r_count = 0;

        // разделяем на группы левую часть
        if (*left_part) {
            char *left_ptr;
            char *token = strtok_r(left_part, ":", &left_ptr);
            while (token) {
                left_groups[l_count++] = (unsigned short)strtoul(token, NULL, 16);
                token = strtok_r(NULL, ":", &left_ptr);
            }
        }

        // разделяем на группы правую часть
        if (*right_part) {
            char *right_ptr;
            char *token = strtok_r(right_part, ":", &right_ptr);
            while (token) {
                right_groups[r_count++] = (unsigned short)strtoul(token, NULL, 16);
                token = strtok_r(NULL, ":", &right_ptr);
            }
        }

        // количество нулевых групп
        int missing = 8 - (l_count + r_count);
        
        // заполняем groups
        int i = 0;
        for (int k = 0; k < l_count; k++) groups[i++] = left_groups[k];
        for (int k = 0; k < missing; k++) groups[i++] = 0;
        for (int k = 0; k < r_count; k++) groups[i++] = right_groups[k];

    } else {
        // просто делим по группам
        char *ptr;
        char *token = strtok_r(temp_ip, ":", &ptr);
        int i = 0;
        while (token && i < 8) {
            groups[i++] = (unsigned short)strtoul(token, NULL, 16);
            token = strtok_r(NULL, ":", &ptr);
        }
    }
}


// оптимизация: конвертация в байты для небольшого ускорения и записи в файлы
void convert_bytes(const unsigned short *groups, unsigned char *out) {
    for (int i = 0; i < 8; i++) {
        out[2*i] = (groups[i] >> 8) & 0xFF;
        out[2*i + 1] = groups[i] & 0xFF;
    }
}

// компаратор для ip адресов в байтово представлении
int comp_ip(const void *a, const void *b) {
    return memcmp(((IPAddress*)a)->bytes, ((IPAddress*)b)->bytes, IPV6_SIZE);
}