// Before

// #include <iostream>
// #include <cstring>
// #include <cstdlib>

// struct Entry {
//     char* key;
//     char* value;
//     Entry* next;
// };

// struct Database {
//     Entry* head = nullptr;
// };

// void set(Database* db, const char* key, const char* value) {

//     Entry* curr = db->head;

//     while (curr) {
//         if (strcmp(curr->key, key) == 0) {

//             curr->value = (char*)malloc(strlen(value));
//             strcpy(curr->value, value);

//             return;
//         }

//         curr = curr->next;
//     }

//     Entry* node = (Entry*)malloc(sizeof(Entry));

//     node->key = (char*)malloc(strlen(key) + 1);
//     node->value = (char*)malloc(strlen(value) + 1);

//     strcpy(node->key, key);
//     strcpy(node->value, value);

//     node->next = db->head;
//     db->head = node;
// }

// char* get(Database* db, const char* key) {

//     Entry* curr = db->head;

//     while (curr) {

//         if (strcmp(curr->key, key) == 0) {
//             return curr->value;
//         }

//         curr = curr->next;
//     }

//     return nullptr;
// }

// void del(Database* db, const char* key) {

//     Entry* curr = db->head;
//     Entry* prev = nullptr;

//     while (curr) {

//         if (strcmp(curr->key, key) == 0) {

//             if (prev) {
//                 prev->next = curr->next;
//             }

//             free(curr->key);
//             free(curr->value);
//             free(curr);

//             return;
//         }

//         prev = curr;
//         curr = curr->next;
//     }
// }

// void destroy(Database* db) {

//     Entry* curr = db->head;

//     while (curr) {

//         free(curr->key);
//         free(curr->value);
//         free(curr);

//         curr = curr->next;
//     }
// }

// int main() {

//     Database db;

//     set(&db, "name", "Yuvraj");
//     set(&db, "project", "CacheX");
//     set(&db, "language", "C++");

//     set(&db, "name", "Singh");

//     char* result = get(&db, "language");

//     del(&db, "language");

//     std::cout << result << std::endl;

//     destroy(&db);

//     return 0;
// }
// After

#include <iostream>
#include <cstring>
#include <cstdlib>

struct Entry {
    char* key;
    char* value;
    Entry* next;
};

struct Database {
    Entry* head = nullptr;
};

void set(Database* db, const char* key, const char* value) {

    Entry* curr = db->head;

        while (curr) {
            if (strcmp(curr->key, key) == 0) {
                
                char* temp = (char*)malloc(strlen(value) + 1);
                if(!temp) return;
                
                strcpy(temp,value);
                free(curr->value);
                
                curr->value = temp;

                return;
            }

            curr = curr->next;
        }

    Entry* node = (Entry*)malloc(sizeof(Entry));

    node->key = (char*)malloc(strlen(key) + 1);
    node->value = (char*)malloc(strlen(value) + 1);

    strcpy(node->key, key);
    strcpy(node->value, value);

    node->next = db->head;
    db->head = node;
}

const char* get(const Database* db, const char* key) {

    Entry* curr = db->head;

    while (curr) {

        if (strcmp(curr->key, key) == 0) {
            return curr->value;
        }

        curr = curr->next;
    }

    return nullptr;
}

void del(Database* db, const char* key) {

    Entry* curr = db->head;
    Entry* prev = nullptr;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            if(prev == nullptr){
                db->head = curr->next;
            }else{
                prev->next = curr->next;
            }
            free(curr->key);
            curr->key =nullptr;
            free(curr->value);
            curr->value = nullptr;
            free(curr);
            curr =nullptr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void destroy(Database* db) {
    Entry* curr = db->head;
    while (curr) {
    
        Entry* temp = curr;
        curr = curr->next;
    
        
        free(temp->key);
        free(temp->value);
        free(temp);
    }
    db->head = nullptr;
}

int main() {

    Database db;

    set(&db, "name", "Yuvraj");
    set(&db, "project", "CacheX");
    set(&db, "language", "C++");

    set(&db, "name", "Singh");

    const char* result = get(&db, "language");
    
    std::cout << result << std::endl;
    
    del(&db, "language");


    destroy(&db);

    return 0;
}