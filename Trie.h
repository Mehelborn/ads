#ifndef TRIE_H_
#define TRIE_H_

#include <stdbool.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool isTerminal;
    char value;
} TrieNode;

typedef struct Trie {
    TrieNode *root;
    int length;
    void (*insert)(TrieNode *node, char key[], int value);
} Trie;

Trie *createTrie();
TrieNode *createTrieNode();
void trieInsertion(TrieNode *node, char key[], int value);
void triePrint(TrieNode *node);

#endif // !TRIE_H_
