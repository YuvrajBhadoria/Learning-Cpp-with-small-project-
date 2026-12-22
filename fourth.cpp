//This is Full Rehashing , too lazy to optimize it for Incremental Re-hashing!! Implemented that in CacheX/Cache-It

#include <iostream>
#include <cstdlib>
#include <cstdint>
#include <cstring>


struct HNode {
    HNode* next = nullptr;
    uint64_t hcode = 0;
};

struct Entry {
    HNode node;
    char key[32];
    char value[64];
};

struct HTable {
    HNode** buckets = nullptr;
    size_t capacity = 0;
    size_t size = 0;
};

size_t nextPowerOf2(size_t n){
    if(n <=1 ) return 1;
    n--;

    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    n |= n >> 32;
    
    if (n == SIZE_MAX)
    return 0;

    return n+1;
}

void init(HTable* ht, size_t capacity) {

    capacity = nextPowerOf2(capacity);

    if (capacity > SIZE_MAX / sizeof(HNode*)){
        std::cout << "Integer OverFlow due to size";
        return;
    }

    if(capacity == 0) {
        std::cout << "Integer Overflow";
        return;
    }

    ht->buckets = (HNode**)malloc(
        capacity * sizeof(HNode*)
    );

    if(ht->buckets == nullptr){
        return;
    }

    for (size_t i = 0; i < capacity; i++)
    {
        ht->buckets[i] = nullptr;
    }

    ht->capacity = capacity;
    ht->size = 0;
}

void insert(HTable* ht, HNode* node) {

    size_t index = node->hcode & (ht->capacity - 1);

    node->next = ht->buckets[index];

    ht->buckets[index] = node;

    if(ht->capacity == ht->size + 1){
        resize(ht);
    }

    ht->size++;
}

HNode* lookup(HTable* ht,HNode* key,bool (*eq)(HNode*, HNode*)) {
    size_t index = key->hcode & (ht->capacity - 1);

    HNode* curr = ht->buckets[index];

    while (curr) {

        if (curr->hcode == key->hcode && eq(curr,key)) {
            return curr;
        }

        curr = curr->next;
    }

    return nullptr;
}

void remove(
    HTable* ht,
    HNode* key,
    bool (*eq)(HNode*, HNode*)
) {

    size_t index = key->hcode & (ht->capacity-1);

    HNode* curr = ht->buckets[index];

    HNode* prev = nullptr;
    while (curr) {


        if (curr->hcode == key->hcode && eq(curr, key)) {
            
            if(!prev){
                ht->buckets[index] = curr->next;
                curr->next = nullptr;
                ht->size--;
                return;
            }

            prev->next = curr->next;
            
            curr->next = nullptr;
            
            ht->size--;

            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

bool resize(HTable* ht) {

    if (ht->capacity > SIZE_MAX / 2)
        return false;

    HTable newTable;

    init(&newTable, ht->capacity * 2);

    if (!newTable.buckets)
        return false;

    for (size_t i = 0; i < ht->capacity; i++) {

        HNode* curr = ht->buckets[i];

        while (curr) {

            HNode* next = curr->next;

            curr->next = nullptr;

            insert(&newTable, curr);

            curr = next;
        }
    }

    free(ht->buckets);

    *ht = newTable;

    return true;
}

void destroy(HTable* ht) {

    for (size_t i = 0; i < ht->capacity; i++) {

        HNode* curr = ht->buckets[i];

        while (curr) {
            HNode* next = curr->next;
            curr->next = nullptr;
            curr = next;
        }
    }

    free(ht->buckets);

    ht->buckets = nullptr;
    ht->capacity = 0;
    ht->size = 0;
}