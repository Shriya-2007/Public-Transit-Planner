#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

static void swap(HeapNode *a, HeapNode *b) {
    HeapNode tmp = *a; *a = *b; *b = tmp;
}

static void sift_up(MinHeap *h, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h->data[parent].dist > h->data[i].dist) {
            swap(&h->data[parent], &h->data[i]);
            i = parent;
        } else break;
    }
}

static void sift_down(MinHeap *h, int i) {
    int n = h->size;
    while (1) {
        int smallest = i;
        int l = 2*i + 1, r = 2*i + 2;
        if (l < n && h->data[l].dist < h->data[smallest].dist) smallest = l;
        if (r < n && h->data[r].dist < h->data[smallest].dist) smallest = r;
        if (smallest == i) break;
        swap(&h->data[i], &h->data[smallest]);
        i = smallest;
    }
}

MinHeap *heap_create(int capacity) {
    MinHeap *h = malloc(sizeof(MinHeap));
    if (!h) { perror("heap_create"); exit(1); }
    h->data = malloc(sizeof(HeapNode) * capacity);
    if (!h->data) { perror("heap_create data"); exit(1); }
    h->size     = 0;
    h->capacity = capacity;
    return h;
}

void heap_free(MinHeap *h) {
    free(h->data);
    free(h);
}

void heap_push(MinHeap *h, int stop_idx, int dist) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        h->data = realloc(h->data, sizeof(HeapNode) * h->capacity);
        if (!h->data) { perror("heap realloc"); exit(1); }
    }
    h->data[h->size] = (HeapNode){ stop_idx, dist };
    sift_up(h, h->size++);
}

HeapNode heap_pop(MinHeap *h) {
    HeapNode top = h->data[0];
    h->data[0]   = h->data[--h->size];
    sift_down(h, 0);
    return top;
}

int heap_empty(MinHeap *h) {
    return h->size == 0;
}