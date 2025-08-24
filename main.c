#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define MAX_FILE_SIZE 512

void replace_latin_with_cyrillic(const char* input, char* output) {
    int i = 0, j = 0;
    
    while (input[i] != '\0') {
        char c = input[i];
        
        switch (c) {
            case 'A':
                output[j++] = 0xD0; output[j++] = 0x90; break;
            case 'a':
                output[j++] = 0xD0; output[j++] = 0xB0; break;
            case 'B':
                output[j++] = 0xD0; output[j++] = 0x92; break;
            case 'C':
                output[j++] = 0xD0; output[j++] = 0xA1; break;
            case 'c':
                output[j++] = 0xD1; output[j++] = 0x81; break;
            case 'E':
                output[j++] = 0xD0; output[j++] = 0x95; break;
            case 'e':
                output[j++] = 0xD0; output[j++] = 0xB5; break;
            case 'H':
                output[j++] = 0xD0; output[j++] = 0x9D; break;
            case 'K':
                output[j++] = 0xD0; output[j++] = 0x9A; break;
            case 'M':
                output[j++] = 0xD0; output[j++] = 0x9C; break;
            case 'O':
                output[j++] = 0xD0; output[j++] = 0x9E; break;
            case 'o':
                output[j++] = 0xD0; output[j++] = 0xBE; break;
            case 'P':
                output[j++] = 0xD0; output[j++] = 0xA0; break;
            case 'p':
                output[j++] = 0xD1; output[j++] = 0x80; break;
            case 'T':
                output[j++] = 0xD0; output[j++] = 0xA2; break;
            case 'X':
                output[j++] = 0xD0; output[j++] = 0xA5; break;
            case 'x':
                output[j++] = 0xD1; output[j++] = 0x85; break;
            case 'Y':
                output[j++] = 0xD0; output[j++] = 0xA3; break;
            default:
                output[j++] = c;
                break;
        }
        i++;
    }
    output[j] = '\0';
}

int main(int argc, char **argv) {
    if (argc < 2) {
        return -2;
    }
    
    FILE *inF = fopen(argv[1], "r");
    if (inF == NULL) {
        return -1;    
    }
    
    char Nname[128];
    sprintf(Nname, "kiri-%s", argv[1]);
    FILE *outF = fopen(Nname, "w");
    if (outF == NULL) {
        fclose(inF);
        return -1;
    }
    
    char buffer[MAX_FILE_SIZE];
    char *original_content = malloc(MAX_FILE_SIZE * 10);
    char *outbuffer = malloc(MAX_FILE_SIZE * 10);
    char *converted_line = malloc(MAX_FILE_SIZE * 4);
    
    if (!original_content || !outbuffer || !converted_line) {
        if (original_content) free(original_content);
        if (outbuffer) free(outbuffer);
        if (converted_line) free(converted_line);
        fclose(inF);
        fclose(outF);
        return -1;
    }
    
    original_content[0] = '\0';
    outbuffer[0] = '\0';
    
    while (fgets(buffer, MAX_FILE_SIZE, inF)) {
        strcat(original_content, buffer);
        replace_latin_with_cyrillic(buffer, converted_line);
        strcat(outbuffer, converted_line);
    }
    
    fprintf(outF, "%s%s", original_content, outbuffer);
    
    free(original_content);
    free(outbuffer);
    free(converted_line);
    fclose(inF);
    fclose(outF);
    
    return 0;
}
