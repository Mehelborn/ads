#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const unsigned long long HASH_SEED = 5381;

typedef struct Node {
    unsigned char key;
    int value;
    struct Node *next;
} Node;

typedef struct HashTable {
    int length;
    int _capacity;
    void *(*add)(struct HashTable *self, unsigned char *key, int value);
    int *(*get)(struct HashTable *self, unsigned char *key);
    unsigned long long (*_hashFunction)(unsigned char *key);
    Node *_values;
} HashTable;

void *_addHashTable(HashTable *self, unsigned char *key, int value);
int *_getHashTable(HashTable *self, unsigned char *key);
unsigned long long _getHashValue(unsigned char *key);

HashTable *createHashTable() {
    HashTable *ht = malloc(sizeof(HashTable));
    if (ht == NULL) {
        printf("\nCannot create a hash table.\n");
        return NULL;
    }

    ht->length = 0;
    ht->_capacity = 10000;
    ht->add = _addHashTable;
    ht->get = _getHashTable;
    ht->_hashFunction = _getHashValue;
    ht->_values = malloc(ht->_capacity * sizeof(Node));
    if (ht->_values == NULL) {
        printf("\nCannot create a linked list for a hash table.\n");
        return NULL;
    }

    return ht;
}

void *_addHashTable(HashTable *self, unsigned char *key, int value) {
    unsigned long long hash = self->_hashFunction(key);
    int idx = hash % self->_capacity;

    Node *newNode = malloc(sizeof(Node));
    newNode->key = *key;
    newNode->value = value;
    newNode->next = NULL;

    if (&self->_values[idx] == NULL) {
        self->_values[idx] = *newNode;
    } else {
        Node *oldNode = &self->_values[idx];
        newNode->next = oldNode;
        self->_values[idx] = *newNode;
    }

    self->length++;
    return NULL;
}

int *_getHashTable(HashTable *self, unsigned char *key) {
    unsigned long long hash = self->_hashFunction(key);
    int idx = hash % self->_capacity;
    int *value = NULL;

    if (&self->_values[idx] == NULL) {
        return NULL;
    } else {
        Node *node = &self->_values[idx];
        while (node != NULL) {
            const char s1 = node->key;
            const char s2 = *key;
            if (strcmp(&s1, &s2)) {
                value = &node->value;
                break;
            }
            node = node->next;
        }
        if (value == NULL) {
            return NULL;
        }
    }

    return value;
}

unsigned long long _getHashValue(unsigned char *key) {
    unsigned long long hashSeed = HASH_SEED;
    int c;

    while ((c = *key++)) {
        hashSeed = ((hashSeed << 5) + hashSeed) + c;
    }

    return hashSeed;
}

int main() {
    unsigned char key[] = "urmom";
    unsigned char key1[] = "urdad";
    HashTable *ht = createHashTable();
    ht->add(ht, key, 69);
    ht->add(ht, key1, 34);
    int *value = ht->get(ht, key);
    if (value == NULL) {
        printf("\nError while getting the first value.\n");
        return 1;
    }
    int *value1 = ht->get(ht, key1);
    if (value1 == NULL) {
        printf("\nError while getting the second value.\n");
        return 1;
    }
    printf("\nFirst value - %d, Second value - %d\n", *value, *value1);
    return 0;
}
