#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "huffman.h"

typedef struct {
    t_huff_node **data;
    int size;
    int capacity;
} t_min_heap;

static t_huff_node* node_create(unsigned char ch, int freq, int order, t_huff_node *left, t_huff_node *right) {
    t_huff_node *node = (t_huff_node*) malloc(sizeof(t_huff_node));
    if (node != NULL) {
        node->ch = ch;
        node->freq = freq;
        node->order = order;
        node->left = left;
        node->right = right;
    }
    return node;
}

static void tree_free(t_huff_node *node) {
    if (node == NULL) return;
    tree_free(node->left);
    tree_free(node->right);
    free(node);
}

static bool node_is_leaf(const t_huff_node *node) {
    return (node != NULL && node->left == NULL && node->right == NULL);
}

static bool node_less_than(const t_huff_node *a, const t_huff_node *b) {
    if (a->freq != b->freq) {
        return a->freq < b->freq;
    }
    return a->order < b->order;
}

static t_min_heap* heap_create(int capacity) {
    t_min_heap *heap = (t_min_heap*) malloc(sizeof(t_min_heap));
    if (heap == NULL) return NULL;
    heap->data = (t_huff_node**) malloc(sizeof(t_huff_node*) * capacity);
    if (heap->data == NULL) {
        free(heap);
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

static void heap_destroy(t_min_heap *heap) {
    if (heap == NULL) return;
    free(heap->data);
    free(heap);
}

static void heap_swap(t_huff_node **a, t_huff_node **b) {
    t_huff_node *temp = *a;
    *a = *b;
    *b = temp;
}

static void heap_push(t_min_heap *heap, t_huff_node *node) {
    int i = heap->size++;
    heap->data[i] = node;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (node_less_than(heap->data[i], heap->data[parent])) {
            heap_swap(&heap->data[i], &heap->data[parent]);
            i = parent;
        } else {
            break;
        }
    }
}

static t_huff_node* heap_pop(t_min_heap *heap) {
    if (heap->size == 0) return NULL;

    t_huff_node *top = heap->data[0];
    heap->data[0] = heap->data[--heap->size];

    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heap->size && node_less_than(heap->data[left], heap->data[smallest])) {
            smallest = left;
        }
        if (right < heap->size && node_less_than(heap->data[right], heap->data[smallest])) {
            smallest = right;
        }
        if (smallest != i) {
            heap_swap(&heap->data[i], &heap->data[smallest]);
            i = smallest;
        } else {
            break;
        }
    }
    return top;
}

static void generate_codes_rec(const t_huff_node *node, char *buffer, int depth, char codes[ASCII_SIZE][MAX_CODE_LEN]) {
    if (node == NULL) return;

    if (node_is_leaf(node)) {
        if (depth == 0) {
            buffer[0] = '0';
            buffer[1] = '\0';
        } else {
            buffer[depth] = '\0';
        }
        strcpy(codes[node->ch], buffer);
        return;
    }

    buffer[depth] = '0';
    generate_codes_rec(node->left, buffer, depth + 1, codes);

    buffer[depth] = '1';
    generate_codes_rec(node->right, buffer, depth + 1, codes);
}

static int count_distinct_symbols(const t_huffman *huff) {
    int count = 0;
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (huff->freq[i] > 0) {
            count++;
        }
    }
    return count;
}

static int min_bits_per_symbol(int distinct_count) {
    if (distinct_count <= 1) return 1;
    int bits = 0;
    int capacity = 1;
    while (capacity < distinct_count) {
        capacity *= 2;
        bits++;
    }
    return bits;
}


t_huffman* huffman_create(void) {
    t_huffman *huff = (t_huffman*) calloc(1, sizeof(t_huffman));
    return huff;
}

void huffman_destroy(t_huffman *huff) {
    if (huff == NULL) return;
    tree_free(huff->root);
    free(huff);
}

void huffman_add_freq(t_huffman *huff, unsigned char ch, int freq) {
    if (huff == NULL || freq <= 0) return;
    huff->freq[ch] = freq;
    huff->is_built = false;
}

void huffman_calculate(t_huffman *huff) {
    if (huff == NULL) return;

    tree_free(huff->root);
    huff->root = NULL;
    memset(huff->codes, 0, sizeof(huff->codes));

    int distinct = count_distinct_symbols(huff);
    if (distinct == 0) {
        huff->is_built = false;
        return;
    }

    t_min_heap *heap = heap_create(distinct);
    if (heap == NULL) return;

    int order_counter = 0;
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (huff->freq[i] > 0) {
            t_huff_node *node = node_create((unsigned char)i, huff->freq[i], order_counter++, NULL, NULL);
            heap_push(heap, node);
        }
    }

    while (heap->size > 1) {
        t_huff_node *left = heap_pop(heap);
        t_huff_node *right = heap_pop(heap);
        t_huff_node *parent = node_create('\0', left->freq + right->freq, order_counter++, left, right);
        heap_push(heap, parent);
    }

    huff->root = heap_pop(heap);
    heap_destroy(heap);

    char buffer[MAX_CODE_LEN];
    generate_codes_rec(huff->root, buffer, 0, huff->codes);
    huff->is_built = true;
}

void huffman_print_table(const t_huffman *huff) {
    if (huff == NULL || !huff->is_built) return;

    for (int i = 0; i < ASCII_SIZE; i++) {
        if (huff->freq[i] > 0) {
            printf("%c com frequencia %d codificado como %s\n", (char)i, huff->freq[i], huff->codes[i]);
        }
    }
}

void huffman_encode(const t_huffman *huff, const char *str) {
    if (huff == NULL || !huff->is_built || str == NULL) return;

    size_t len = strlen(str);
    if (len == 0) return;

    long compressed_bits = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)str[i];
        if (huff->codes[ch][0] == '\0') {
            printf("Caractere '%c' nao possui codigo calculado.\n", ch);
            return;
        }
        compressed_bits += (long)strlen(huff->codes[ch]);
    }

    for (size_t i = 0; i < len; i++) {
        printf("%s", huff->codes[(unsigned char)str[i]]);
    }

    int distinct = count_distinct_symbols(huff);
    int min_bits = min_bits_per_symbol(distinct);

    double bits_8 = (double)(len * 8);
    double bits_min = (double)(len * min_bits);

    double rate_8 = ((double)compressed_bits / bits_8) * 100.0;
    double rate_min = ((double)compressed_bits / bits_min) * 100.0;

    printf(" %.2f%% %.2f%%\n", rate_8, rate_min);
}

void huffman_decode(const t_huffman *huff, const char *bits) {
    if (huff == NULL || !huff->is_built || huff->root == NULL || bits == NULL) return;

    const t_huff_node *curr = huff->root;
    size_t len = strlen(bits);

    for (size_t i = 0; i < len; i++) {
        if (node_is_leaf(curr)) {
            printf("%c", curr->ch);
            curr = huff->root;
        }

        if (!node_is_leaf(curr)) {
            if (bits[i] == '0') {
                curr = curr->left;
            } else if (bits[i] == '1') {
                curr = curr->right;
            } else {
                printf("\nSequencia de bits invalida.\n");
                return;
            }
        }

        if (curr == NULL) {
            printf("\nSequencia de bits invalida.\n");
            return;
        }
    }

    if (node_is_leaf(curr)) {
        printf("%c\n", curr->ch);
    } else {
        printf("\nSequencia de bits incompleta.\n");
    }
}

void huffman_clear(t_huffman *huff) {
    if (huff == NULL) return;
    tree_free(huff->root);
    huff->root = NULL;
    memset(huff->freq, 0, sizeof(huff->freq));
    memset(huff->codes, 0, sizeof(huff->codes));
    huff->is_built = false;
}