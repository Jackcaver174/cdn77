#ifndef TRIE_TRIE_H
#define TRIE_TRIE_H

#include <stdbool.h>
#include <stdlib.h>

#include <netinet/in.h>

#define TRIE_CHILDREN 2

typedef struct trie_node {
    struct trie_node *children[TRIE_CHILDREN];
    bool flag;
    int value;
} trie_node;

typedef struct {
    trie_node *root;
} trie;

trie_node *create_trie_node();

trie *create_trie();

void free_trie(trie *t);

bool trie_insert(trie *t, const struct in6_addr *addr, size_t prefix, int value);

void trie_find(const trie *t, const struct in6_addr *addr, size_t prefix, int *pop, int *scope);

int extract_bit(const struct in6_addr *addr, size_t position);

void trie_print(const trie *t);

#endif //TRIE_TRIE_H
