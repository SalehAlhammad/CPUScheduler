#pragma once
#include "Process.h"

struct QueueNode {
    Process* proc;
    QueueNode* next;
    QueueNode(Process* p) : proc(p), next(nullptr) {}
};

class ReadyQueue {
    QueueNode* front;
    QueueNode* rear;
public:
    ReadyQueue() : front(nullptr), rear(nullptr) {}
    ~ReadyQueue() { while (!empty()) dequeue(); }

    bool empty() const { return front == nullptr; }

    void enqueue(Process* p) {
        QueueNode* node = new QueueNode(p);
        if (!rear) front = rear = node;
        else { rear->next = node; rear = node; }
    }

    Process* dequeue() {
        if (!front) return nullptr;
        QueueNode* tmp = front;
        Process* p = tmp->proc;
        front = front->next;
        if (!front) rear = nullptr;
        delete tmp;
        return p;
    }
};
