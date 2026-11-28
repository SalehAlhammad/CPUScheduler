#pragma once
#include <algorithm>
#include "Process.h"
using namespace std;

enum HeapMode { BY_BURST, BY_PRIORITY };

class MinHeap {
    Process** arr;
    int capacity;
    int size;
    HeapMode mode;

    bool before(const Process* a, const Process* b) const {
        int ka = (mode == BY_BURST) ? a->burst : a->priority;
        int kb = (mode == BY_BURST) ? b->burst : b->priority;
        if (ka != kb) return ka < kb;
        if (a->arrival != b->arrival) return a->arrival < b->arrival;
        return a->pid < b->pid;
    }

    void grow() {
        capacity *= 2;
        Process** bigger = new Process*[capacity];
        for (int i = 0; i < size; i++) bigger[i] = arr[i];
        delete[] arr;
        arr = bigger;
    }

    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!before(arr[i], arr[parent])) break;
            swap(arr[i], arr[parent]);
            i = parent;
        }
    }

    void siftDown(int i) {
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, best = i;
            if (l < size && before(arr[l], arr[best])) best = l;
            if (r < size && before(arr[r], arr[best])) best = r;
            if (best == i) break;
            swap(arr[i], arr[best]);
            i = best;
        }
    }

public:
    MinHeap(HeapMode m) : capacity(8), size(0), mode(m) { arr = new Process*[capacity]; }
    ~MinHeap() { delete[] arr; }

    bool empty() const { return size == 0; }

    void push(Process* p) {
        if (size == capacity) grow();
        arr[size] = p;
        siftUp(size);
        size++;
    }

    Process* pop() {
        if (size == 0) return nullptr;
        Process* top = arr[0];
        arr[0] = arr[--size];
        if (size > 0) siftDown(0);
        return top;
    }
};
