#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdbool.h>

#define ASCII_SIZE 256
#define MAX_CODE_LEN 256

typedef struct huff_node {
    unsigned char ch;
    int freq;
    int order;
    struct huff_node *left;
    struct huff_node *right;
} t_huff_node;

typedef struct {
    int freq[ASCII_SIZE];
    char codes[ASCII_SIZE][MAX_CODE_LEN];
    t_huff_node *root;
    bool is_built;
} t_huffman;

t_huffman* huffman_create(void);
void huffman_destroy(t_huffman *huff);

void huffman_add_freq(t_huffman *huff, unsigned char ch, int freq);
void huffman_calculate(t_huffman *huff);
void huffman_print_table(const t_huffman *huff);
void huffman_encode(const t_huffman *huff, const char *str);
void huffman_decode(const t_huffman *huff, const char *bits);
void huffman_clear(t_huffman *huff);

#endif