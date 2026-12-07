#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "huffman.h"

#define MAX_LINE 4096

static void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

int main(void) {
    t_huffman *huff = huffman_create();
    if (huff == NULL) {
        fprintf(stderr, "Erro ao alocar memoria.\n");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_newline(line);

        char *cmd = line;
        if (strncmp(cmd, "->", 2) == 0) {
            cmd += 2;
        }

        if (strcmp(cmd, "exit") == 0) {
            break;
        } else if (strncmp(cmd, "add ", 4) == 0) {
            char ch;
            int freq;
            if (sscanf(cmd + 4, " %c %d", &ch, &freq) == 2) {
                huffman_add_freq(huff, (unsigned char)ch, freq);
            }
        } else if (strcmp(cmd, "calc") == 0) {
            huffman_calculate(huff);
        } else if (strcmp(cmd, "print") == 0) {
            huffman_print_table(huff);
        } else if (strncmp(cmd, "cod ", 4) == 0) {
            char *arg = cmd + 4;
            while (*arg != '\0' && isspace((unsigned char)*arg)) arg++;
            huffman_encode(huff, arg);
        } else if (strncmp(cmd, "dec ", 4) == 0) {
            char *arg = cmd + 4;
            while (*arg != '\0' && isspace((unsigned char)*arg)) arg++;
            huffman_decode(huff, arg);
        } else if (strcmp(cmd, "clear") == 0) {
            huffman_clear(huff);
        }
    }

    huffman_destroy(huff);
    return EXIT_SUCCESS;
}