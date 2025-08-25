#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_LINE 1024

typedef struct { char latin; const char *cyr; } Map;

Map table[] = {
    {'A', "\xD0\x90"}, {'a', "\xD0\xB0"},
    {'B', "\xD0\x92"},
    {'C', "\xD0\xA1"}, {'c', "\xD1\x81"},
    {'E', "\xD0\x95"}, {'e', "\xD0\xB5"},
    {'H', "\xD0\x9D"},
    {'K', "\xD0\x9A"},
    {'M', "\xD0\x9C"},
    {'O', "\xD0\x9E"}, {'o', "\xD0\xBE"},
    {'P', "\xD0\xA0"}, {'p', "\xD1\x80"},
    {'T', "\xD0\xA2"},
    {'X', "\xD0\xA5"}, {'x', "\xD1\x85"},
    {'Y', "\xD0\xA3"},
    {'I', "\xD0\x86"},
    {'i', "\xD1\x96"},
    {'J', "\xD0\x87"},
    {'j', "\xD1\x97"},
};
const int MAP_SIZE = sizeof(table)/sizeof(table[0]);

int find_map(char ch) {
    for (int i = 0; i < MAP_SIZE; ++i)
        if (table[i].latin == ch) return i;
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 2) return -2;

    FILE *inF = fopen(argv[1], "r");
    if (!inF) {
        perror("fopen input");
        return -1;
    }

    char outname[256];
    snprintf(outname, sizeof(outname), "kiri-%s", argv[1]);
    FILE *outF = fopen(outname, "w");
    if (!outF) {
        perror("fopen output");
        fclose(inF);
        return -1;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), inF)) {
        line[strcspn(line, "\r\n")] = '\0';
        size_t len = strlen(line);

        int positions[128];
        int posCount = 0;
        int posIndexOf[MAX_LINE];
        for (size_t i = 0; i <= len; ++i) posIndexOf[i] = -1;

        for (size_t i = 0; i < len; ++i) {
            if (find_map(line[i]) != -1) {
                if (posCount < (int)(sizeof(positions)/sizeof(positions[0]))) {
                    positions[posCount] = (int)i;
                    posIndexOf[i] = posCount;
                    posCount++;
                }
            }
        }

        if (posCount == 0) {
            fprintf(outF, "%s\n", line);
            continue;
        }

        if (posCount > 62) {
            fprintf(stderr, "Too many replacable characters (%d) in line, skipping.\n", posCount);
            continue;
        }

        fprintf(outF, "%s\n", line);

        uint64_t total = 1ULL << posCount;
        for (uint64_t mask = 0; mask < total; ++mask) {
            for (size_t i = 0; i < len; ++i) {
                int idx = posIndexOf[i];
                if (idx != -1 && (mask & (1ULL << idx))) {
                    int m = find_map(line[i]);
                    fputs(table[m].cyr, outF);
                } else {
                    fputc(line[i], outF);
                }
            }
            fputc('\n', outF);
        }
    }

    fclose(inF);
    fclose(outF);
    return 0;
}
