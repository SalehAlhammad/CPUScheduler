#pragma once
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include "Process.h"
using namespace std;

struct ListNode {
    Process data;
    ListNode* next;
    ListNode(const Process& p) : data(p), next(nullptr) {}
};

class ProcessList {
    ListNode* head;
    int count;
public:
    ProcessList() : head(nullptr), count(0) {}
    ~ProcessList() { clear(); }

    void clear() {
        while (head) {
            ListNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        count = 0;
    }

    Process* find(int pid) {
        for (ListNode* cur = head; cur; cur = cur->next)
            if (cur->data.pid == pid) return &cur->data;
        return nullptr;
    }

    bool add(const Process& p) {
        if (find(p.pid)) return false;
        ListNode* node = new ListNode(p);
        if (!head) head = node;
        else {
            ListNode* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        count++;
        return true;
    }

    bool remove(int pid) {
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (cur && cur->data.pid != pid) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) return false;
        if (prev) prev->next = cur->next;
        else head = cur->next;
        delete cur;
        count--;
        return true;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }

    vector<Process*> toVector() {
        vector<Process*> v;
        for (ListNode* cur = head; cur; cur = cur->next) v.push_back(&cur->data);
        return v;
    }

    void print() const {
        cout << "\n" << left << setw(6) << "PID" << setw(10) << "Arrival"
             << setw(8) << "Burst" << setw(10) << "Priority" << "\n";
        cout << string(34, '-') << "\n";
        for (ListNode* cur = head; cur; cur = cur->next)
            cout << left << setw(6) << cur->data.pid << setw(10) << cur->data.arrival
                 << setw(8) << cur->data.burst << setw(10) << cur->data.priority << "\n";
        cout << "Total processes: " << count << "\n";
    }

    bool saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out) return false;
        for (ListNode* cur = head; cur; cur = cur->next)
            out << cur->data.pid << " " << cur->data.arrival << " "
                << cur->data.burst << " " << cur->data.priority << "\n";
        return true;
    }

    int loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in) return -1;
        clear();
        Process p;
        int loaded = 0;
        while (in >> p.pid >> p.arrival >> p.burst >> p.priority) {
            p.remaining = p.burst;
            p.start = -1;
            p.finish = p.waiting = p.turnaround = 0;
            if (add(p)) loaded++;
        }
        return loaded;
    }
};
