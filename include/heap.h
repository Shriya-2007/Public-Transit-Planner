#ifndef HEAP_H
#define HEAP_H

typedef struct {
    int stop_idx;
    int dist;
} HeapNode;

typedef struct {
    HeapNode *data;
    int       size;
    int       capacity;
} MinHeap;

MinHeap *heap_create(int capacity);
void     heap_free(MinHeap *h);
void     heap_push(MinHeap *h, int stop_idx, int dist);
HeapNode heap_pop(MinHeap *h);
int      heap_empty(MinHeap *h);

#endif