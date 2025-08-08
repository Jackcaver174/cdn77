#include <stdio.h>
#include <string.h>

#include <arpa/inet.h>

#include "trie.h"

char *read_input(void) {
    char *response = NULL;
    size_t length;

    printf("Enter a search term: ");
    if (getline(&response, &length, stdin) < 0) {
        printf("Something went wrong\n");
    }

    return response;
}

void load_data(trie *t) {
    FILE *file = fopen("routing-data.txt", "r");
    if (file == NULL) {
        printf("Wrong file name\n");
        return;
    }

    char buffer[256];
    char prefix[40];
    size_t scope;
    int value;

    struct in6_addr addr;
    while (fgets(buffer, sizeof(buffer), file)) {
        if (sscanf(buffer, "%[^/]/%lu %d", prefix, &scope, &value) == 3) {
            //printf("Prefix: %s, scope: %lu, value: %lu\n", prefix, scope, value);
            //printf("Inserting %s/%lu %d\n", prefix, scope, value);

            inet_pton(AF_INET6, prefix, &addr);
            trie_insert(t, &addr, scope, value);
        } else {
            printf("Skipping malformed line: %s", buffer);
        }
    }

    fclose(file);
}

void route(const trie *t, const struct in6_addr *addr, size_t prefix, int *pop, int *scope) {
    trie_find(t, addr, prefix, pop, scope);
}

int main() {
    trie *t = create_trie();

    load_data(t);
    //trie_print(t);

    struct in6_addr address;
    char tmp[40];
    size_t prefix;

    int id_pop_out, scope;

    while (true) {
        char *response = read_input();
        response[strlen(response) - 1] = '\0';

        if (sscanf(response, "%[^/]/%lu", tmp, &prefix) != 2) {
            printf("Wrong input\n");
            continue;
        }

        if (inet_pton(AF_INET6, tmp, &address) != 1) {
            printf("Invalid ip string\n");
            break;
        }

        route(t, &address, prefix, &id_pop_out, &scope);
        printf("Answer: %d with scope: %d\n", id_pop_out, scope);

        //free(response);

    }

    free_trie(t);
    return 0;
}
