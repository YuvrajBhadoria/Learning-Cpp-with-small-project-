#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cstddef>

#define container_of(ptr, type, member) ({                  \
    const typeof( ((type *)0)->member ) *__mptr = (ptr);    \
    (type *)( (char *)__mptr - offsetof(type, member) );})

struct Node {
    Node* next = nullptr;
};

struct User {
    int id;
    char name[32];
    Node link;
};

struct Task {
    int priority;
    Node link;
    char title[64];
};

struct List { 
    Node* head = nullptr;
};

void insert(List* list, Node* node) {
  
  if(!node) return;

  node->next = list->head;
  list->head = node;
}

User* get_user(Node* node) {
    struct User* result = container_of(node,struct User,link);
    return result;
}

Task* get_task(Node* node) {
    struct Task* result = container_of(node,struct Task,link);
    return result;
}

void remove(List* list, Node* target) {
    Node** curr = &list->head;

    while (*curr) {
        if (*curr == target) {
            *curr = target->next;
            target->next = nullptr;
            return;
        }

        curr = &(*curr)->next;
    }
}

int main() {

    List users;
    List tasks;

    User u1{101, "Yuvraj", {}};
    User u2{102, "Alex", {}};

    Task t1{5, {}, "Optimize CacheX"};

    insert(&users, &u1.link);
    insert(&users, &u2.link);

    insert(&tasks, &t1.link);

    User* user = get_user(users.head);

    std::cout << user->id << '\n';
    std::cout << user->name << '\n';

    remove(&users, &u2.link);

    Task* task = get_task(tasks.head);

    std::cout << task->title << '\n';
}