cmake_minimum_required(VERSION 3.26)
project(trie C)

set(CMAKE_C_STANDARD 11)

add_executable(
        trie
        trie.c
        trie_test.c
)
