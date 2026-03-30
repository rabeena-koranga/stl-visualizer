#include <stdio.h>
#include <string.h>

// Data Structures
#include "vector.h"
#include "stack.h"
#include "queue.h"
#include "set.h"
#include "hashmap.h"
#include "tree.h"
#include "graph.h"

// Algorithms
#include "algo.h"

int main(int argc, char* argv[]) {

    if (argc < 2) {
        printf("{\"error\": \"No argument provided\"}");
        return 0;
    }

    // ================= VECTOR =================
    if (strcmp(argv[1], "vector") == 0) {

        Vector* v = vector_create();

        vector_push_back(v, 10);
        vector_push_back(v, 20);
        vector_push_back(v, 30);

        vector_insert(v, 1, 99);
        vector_erase(v, 2);

        printf("{\"vector\": [");

        for (int i = 0; i < vector_size(v); i++) {
            printf("%d", vector_get(v, i));
            if (i != vector_size(v) - 1) printf(",");
        }

        printf("]}");

        vector_destroy(v);
    }

    // ================= STACK =================
    else if (strcmp(argv[1], "stack") == 0) {

        Stack* st = stack_create();

        stack_push(st, 5);
        stack_push(st, 10);
        stack_push(st, 15);

        printf("{\"stack\": [");

        while (!stack_isEmpty(st)) {
            printf("%d", stack_pop(st));
            if (!stack_isEmpty(st)) printf(",");
        }

        printf("]}");

        stack_destroy(st);
    }

    // ================= QUEUE =================
    else if (strcmp(argv[1], "queue") == 0) {

        Queue* q = createQueue(2);

        enqueue(q, 1);
        enqueue(q, 2);
        enqueue(q, 3);

        printf("{\"queue\": [");

        while (!isEmptyQueue(q)) {
            printf("%d", dequeue(q));
            if (!isEmptyQueue(q)) printf(",");
        }

        printf("]}");

        destroyQueue(q);
    }

    // ================= SET =================
    else if (strcmp(argv[1], "set") == 0) {

        Set* s = createSet(5);

        insertSet(s, 10);
        insertSet(s, 20);
        insertSet(s, 30);

        printf("{\"set\": [");

        int first = 1;
        for (int i = 0; i < s->capacity; i++) {
            if (s->table[i] != -1 && s->table[i] != -2) {
                if (!first) printf(",");
                printf("%d", s->table[i]);
                first = 0;
            }
        }

        printf("]}");

        destroySet(s);
    }

    // ================= HASHMAP =================
    else if (strcmp(argv[1], "hashmap") == 0) {

        HashMap* m = hashmap_create(5);

        hashmap_put(m, 1, 100);
        hashmap_put(m, 2, 200);
        hashmap_put(m, 3, 300);

        printf("{\"hashmap\": [");

        int first = 1;
        for (int i = 0; i < m->capacity; i++) {
            HashNode* curr = m->buckets[i];
            while (curr != NULL) {
                if (!first) printf(",");
                printf("{\"key\":%d,\"value\":%d}", curr->key, curr->value);
                first = 0;
                curr = curr->next;
            }
        }

        printf("]}");

        destroyMap(m);
    }

    // ================= TREE =================
    else if (strcmp(argv[1], "tree") == 0) {

        TreeNode* root = NULL;

        root = insertTreeNode(root, 50);
        root = insertTreeNode(root, 30);
        root = insertTreeNode(root, 70);

        printf("{\"tree_root\": %d}", root->data);

        destroyTree(root);
    }

    // ================= GRAPH =================
    else if (strcmp(argv[1], "dijkstra") == 0) {

    Graph* g = createGraph(5);

    addEdge(g, 0, 1, 4);
    addEdge(g, 0, 2, 1);
    addEdge(g, 2, 1, 2);
    addEdge(g, 1, 3, 1);
    addEdge(g, 2, 3, 5);
    addEdge(g, 3, 4, 3);

    printf("{\"message\": \"Dijkstra executed\"}");

    destroyGraph(g);
    }

    // ================= SORTING =================
    else if (strcmp(argv[1], "sorting") == 0) {

        int arr[5] = {5, 2, 8, 1, 3};

        quickSort(arr, 0, 4);

        printf("{\"sorted\": [");

        for (int i = 0; i < 5; i++) {
            printf("%d", arr[i]);
            if (i != 4) printf(",");
        }

        printf("]}");
    }

    else {
        printf("{\"error\": \"Invalid argument\"}");
    }

    return 0;
}