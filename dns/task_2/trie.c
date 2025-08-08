#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netinet/in.h>

#include "trie.h"


int extract_bit(const struct in6_addr *addr, size_t position) {
    size_t byte_position = position / 8;
    size_t remainder = 7 - position % 8;

    return (addr->s6_addr[byte_position] >> remainder) & 1;

}

trie_node *create_trie_node() {
    trie_node *tn = (trie_node *) malloc(sizeof(trie_node));
    tn->flag = false;
    tn->value = 0;

    for (int i = 0; i < TRIE_CHILDREN; ++i) {
        tn->children[i] = NULL;
    }

    return tn;
}

trie *create_trie() {
    trie *t = (trie *) malloc(sizeof(trie));
    t->root = create_trie_node();
    return t;
}

bool trie_insert(trie *t, const struct in6_addr *addr, size_t prefix, int value) {
    trie_node *current = t->root;

    for (size_t i = 0; i < prefix; ++i) {
        int index = extract_bit(addr, i);

        if (current->children[index] == NULL) {
            current->children[index] = create_trie_node();
        }

        current = current->children[index];
    }

    if (current->flag == true)
        return false;

    current->flag = true;
    current->value = value;
    return true;
}

void trie_find(const trie *t, const struct in6_addr *addr, size_t prefix, int *pop, int *scope) {
    trie_node *current = t->root;

    *pop = 0;
    *scope = 0;
    for (size_t i = 0; i < prefix; ++i) {
        if (current->flag) {
            *pop = current->value;
            *scope = i;
        }

        int index = extract_bit(addr, i);

        if (current->children[index] == NULL) {
            return;
        }

        current = current->children[index];
    }

    if (current->flag) {
        *pop = current->value;
        *scope = (int) prefix;
    }
}

void free_node_recursive(trie_node *tn) {
    if (!tn) return;

    for (int i = 0; i < TRIE_CHILDREN; ++i) {
        free_node_recursive(tn->children[i]);
    }

    free(tn);
}

void free_trie(trie * t) {
    if (!t) return;
    free_node_recursive(t->root);
    free(t);
}

// for debug
void print_trie_recursive(const trie_node *tn, char *word, size_t word_len) {
    if (!tn) return;

    if (tn->flag) {
        word[word_len] = '\0';
        printf("Found: %s with value of: %d\n", word, tn->value);
    }

    for (int i = 0; i < TRIE_CHILDREN; ++i) {
        word[word_len] = '0' + i;
        print_trie_recursive(tn->children[i], word, word_len + 1);
    }
}

void trie_print(const trie *t) {
    char word[128];

    print_trie_recursive(t->root, word, 0);
}
