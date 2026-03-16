#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void swap(int *pX, int *pY);

void shuffle(int *vec, int len);

void str_count_sort(char **vec, int len, int *count, char **aux, int d, int offset);

#define str_count_sort_lsb(vec, len, count, aux, d) str_count_sort(vec, len, count, aux, d, 1)

#define str_count_sort_msb(vec, len, count, aux, d) str_count_sort(vec, len, count, aux, d, 2)

int get_char_at(char *str, int d) {
    if (strlen(str) <= d)
        return -1;
    return (unsigned char)str[d];
}

void lsb_radix_sort(char **vec, int len, int str_len);

void msb_radix_sort(char **vec, int len);

int main(int argc, char **argv) {
    srand(time(NULL));
    int len = 5;

    char *vec[] = {"Paulo", "João", "Carla", "Alice", "Joe"};

    msb_radix_sort(vec, len);
    // lsb_radix_sort(vec, len, 5);

    printf("[ ");
    for (int i = 0; i < len; i++) {
        printf("%s, ", vec[i]);
    }

    printf("]\n");
    return 0;
}

void str_count_sort(char **vec, int len, int *count, char **aux, int d, int offset) {
    memset(count, 0, (UCHAR_MAX + 3) * sizeof(*count));

    for (int i = 0; i < len; i++) {
        count[get_char_at(vec[i], d) + offset]++;
    }

    for (int i = 0; i < UCHAR_MAX + 2; i++) {
        count[i + 1] += count[i];
    }

    for (int i = 0; i < len; i++) {
        aux[i] = vec[i];
    }

    for (int i = 0; i < len; i++) {
        aux[count[get_char_at(vec[i], d) + offset - 1]++] = vec[i];
    }

    for (int i = 0; i < len; i++) {
        vec[i] = aux[i];
    }
}

void swap(int *pX, int *pY) {
    int temp = *pX;
    *pX = *pY;
    *pY = temp;
}

void shuffle(int *vec, int len) {
    for (int i = 0; i < len; i++) {
        int j = rand() % (i + 1);
        swap(vec + i, vec + j);
    }
}

void lsb_radix_sort(char **vec, int len, int str_len) {
    int *count = calloc(UCHAR_MAX + 1, sizeof(*count));
    char **aux = malloc(len * sizeof(*aux));
    for (int i = str_len - 1; i >= 0; i--) {
        str_count_sort_lsb(vec, len, count, aux, i);
    }
    free(aux);
    free(count);
}

void rec_msb_radix_sort(char **vec, int len, char **aux, int d) {
    if (len <= 0)
        return;
    int *count = malloc((UCHAR_MAX + 3) * sizeof(*count));
    str_count_sort_msb(vec, len, count, aux, d);
    for (int i = 1; i < UCHAR_MAX + 1; i++) {
        rec_msb_radix_sort(vec + count[i + 1], count[i + 2] - count[i + 1], aux, d + 1);
    }
    free(count);
}

void msb_radix_sort(char **vec, int len) {
    char **aux = malloc(len * sizeof(*aux));
    rec_msb_radix_sort(vec, len, aux, 0);
    free(aux);
}
