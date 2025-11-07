#include "Trie.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    Trie *trie = createTrie();
    char words[20][20] = {"word", "worlds"};
    for (int i = 0; i < 2; i++) {
        trie->insert(trie->root, words[i], trie->length++);
    }

    triePrint(trie->root);
    return 0;
}

Trie *createTrie() {
    Trie *trie = malloc(sizeof(Trie));
    trie->root = createTrieNode();
    trie->length = 0;

    trie->insert = trieInsertion;
    return trie;
}

TrieNode *createTrieNode() {
    TrieNode *node = malloc(sizeof(TrieNode));
    node->isTerminal = false;
    return node;
}

void printAllWords(TrieNode *node, char buffer[], int depth) {
    if (node->isTerminal) {
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            buffer[depth] = i + 'a';
            printAllWords(node->children[i], buffer, depth + 1);
        }
    }
}

void triePrint(TrieNode *root) {
    char buffer[20];
    printAllWords(root, buffer, 0);
}

void trieInsertion(TrieNode *node, char word[], int value) {
    int len = strlen(word);
    for (int i = 0; i < len; i++) {
        int idx = word[i] - 'a';
        if (node->children[idx] == NULL) {
            node->children[idx] = createTrieNode();
        }
        node = node->children[idx];
    }
    node->value = value;
    node->isTerminal = true;
}
