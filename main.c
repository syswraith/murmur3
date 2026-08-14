#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define C1 0xcc9e2d51
#define C2 0x1b873593
#define R1 15
#define R2 13
#define M 5
#define N 0xe6546b64
#define FINAL_C1 0x85ebca6b
#define FINAL_C2 0xc2b2ae35

int main(void)
{
    char chunk[1024] = {0};
    uint32_t seed = 0;

    if (scanf("%u ", &seed) != 1) return 1;

    if (fgets(chunk, sizeof(chunk), stdin) == NULL) return 1;

    chunk[strcspn(chunk, "\r\n")] = '\0';

    size_t length = strlen(chunk);
    uint32_t hash = seed;

    for (size_t i = 0; i + 4 <= length; i += 4) {
        uint32_t key = (uint8_t)chunk[i]
                     | ((uint8_t)chunk[i + 1] << 8)
                     | ((uint8_t)chunk[i + 2] << 16)
                     | ((uint8_t)chunk[i + 3] << 24);

        key *= C1;
        key = (key << R1) | (key >> (32 - R1));
        key *= C2;

        hash ^= key;
        hash = (hash << R2) | (hash >> (32 - R2));
        hash = hash * M + N;
    }

    size_t tail_len = length & 3;
    size_t tail_start = length - tail_len;

    if (tail_len > 0) {
        uint32_t k1 = 0;

        switch (tail_len) {
            case 3:
                k1 ^= (uint8_t)chunk[tail_start + 2] << 16;
            case 2:
                k1 ^= (uint8_t)chunk[tail_start + 1] << 8;
            case 1:
                k1 ^= (uint8_t)chunk[tail_start];

                k1 *= C1;
                k1 = (k1 << R1) | (k1 >> (32 - R1));
                k1 *= C2;

                hash ^= k1;
                break;
        }
    }

    hash ^= length;
    hash ^= (hash >> 16);
    hash *= FINAL_C1;
    hash ^= (hash >> 13);
    hash *= FINAL_C2;
    hash ^= (hash >> 16);

    printf("%X\n", hash);

    return 0;
}
