#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include "Scheduler.h"
#include "ReadyQueue.h"
#include "MinHeap.h"
using namespace std;

struct GanttSlot { int pid; int from; int to; };

void addSlot(vector<GanttSlot>& g, int pid, int from, int to) {
    if (from >= to) return;
    if (!g.empty() && g.back().pid == pid && g.back().to == from) g.back().to = to;
    else g.push_back({pid, from, to});
}

bool byArrival(const Process* a, const Process* b) {
    if (a->arrival != b->arrival) return a->arrival < b->arrival;
    return a->pid < b->pid;
}

void finishProcess(Process* p, int time) {
    p->finish = time;
    p->turnaround = p->finish - p->arrival;
    p->waiting = p->turnaround - p->burst;
}

void runFCFS(vector<Process*>& procs, vector<GanttSlot>& gantt) {
    ReadyQueue q;
    int n = procs.size(), idx = 0, done = 0, time = 0;
    while (done < n) {
        while (idx < n && procs[idx]->arrival <= time) q.enqueue(procs[idx++]);
        if (q.empty()) {
            addSlot(gantt, 0, time, procs[idx]->arrival);
            time = procs[idx]->arrival;
            continue;
        }
        Process* p = q.dequeue();
        p->start = time;
        addSlot(gantt, p->pid, time, time + p->burst);
        time += p->burst;
        p->remaining = 0;
        finishProcess(p, time);
        done++;
    }
}

void runRR(vector<Process*>& procs, vector<GanttSlot>& gantt, int quantum) {
    ReadyQueue q;
    int n = procs.size(), idx = 0, done = 0, time = 0;
    while (done < n) {
        while (idx < n && procs[idx]->arrival <= time) q.enqueue(procs[idx++]);
        if (q.empty()) {
            addSlot(gantt, 0, time, procs[idx]->arrival);
            time = procs[idx]->arrival;
            continue;
        }
        Process* p = q.dequeue();
        if (p->start == -1) p->start = time;
        int run = min(quantum, p->remaining);
        addSlot(gantt, p->pid, time, time + run);
        time += run;
        p->remaining -= run;

        while (idx < n && procs[idx]->arrival <= time) q.enqueue(procs[idx++]);
        if (p->remaining > 0) q.enqueue(p);
        else { finishProcess(p, time); done++; }
    }
}

void runHeapBased(vector<Process*>& procs, vector<GanttSlot>& gantt, HeapMode mode) {
    MinHeap heap(mode);
    int n = procs.size(), idx = 0, done = 0, time = 0;
    while (done < n) {
        while (idx < n && procs[idx]->arrival <= time) heap.push(procs[idx++]);
        if (heap.empty()) {
            addSlot(gantt, 0, time, procs[idx]->arrival);
            time = procs[idx]->arrival;
            continue;
        }
        Process* p = heap.pop();
        p->start = time;
        addSlot(gantt, p->pid, time, time + p->burst);
        time += p->burst;
        p->remaining = 0;
        finishProcess(p, time);
        done++;
    }
}

void printResults(vector<Process*>& procs, const vector<GanttSlot>& gantt,
                  const string& algoName, const string& outFile) {
    ostringstream out;

    out << "\n=== " << algoName << " ===\n\nGantt chart:\n|";
    for (const auto& s : gantt) {
        if (s.pid == 0) out << " idle |";
        else out << " P" << s.pid << " |";
    }
    out << "\n" << gantt.front().from;
    for (const auto& s : gantt) {
        string label = (s.pid == 0) ? " idle |" : " P" + to_string(s.pid) + " |";
        out << string(label.size() - to_string(s.to).size() + 1, ' ') << s.to;
    }
    out << "\n\n";

    out << left << setw(6) << "PID" << setw(9) << "Arrival" << setw(7) << "Burst"
        << setw(9) << "Start" << setw(9) << "Finish" << setw(9) << "Waiting"
        << setw(11) << "Turnaround" << "\n" << string(60, '-') << "\n";

    double totalWait = 0, totalTurn = 0;
    int busy = 0;
    for (Process* p : procs) {
        out << left << setw(6) << p->pid << setw(9) << p->arrival << setw(7) << p->burst
            << setw(9) << p->start << setw(9) << p->finish << setw(9) << p->waiting
            << setw(11) << p->turnaround << "\n";
        totalWait += p->waiting;
        totalTurn += p->turnaround;
        busy += p->burst;
    }
    int n = procs.size();
    int endTime = gantt.back().to;
    out << fixed << setprecision(2);
    out << "\nAverage waiting time    : " << totalWait / n << "\n";
    out << "Average turnaround time : " << totalTurn / n << "\n";
    out << "CPU utilization         : " << (100.0 * busy / endTime) << "%\n";

    cout << out.str();

    ofstream f(outFile, ios::app);
    if (f) f << out.str();
}

void runSimulation(ProcessList& list, int algo, int quantum) {
    vector<Process*> procs = list.toVector();
    for (Process* p : procs) {
        p->remaining = p->burst;
        p->start = -1;
        p->finish = p->waiting = p->turnaround = 0;
    }
    sort(procs.begin(), procs.end(), byArrival);

    vector<GanttSlot> gantt;
    string name;
    switch (algo) {
        case 1: name = "FCFS (queue)";                   runFCFS(procs, gantt); break;
        case 2: name = "Round Robin (queue), q=" + to_string(quantum);
                runRR(procs, gantt, quantum); break;
        case 3: name = "Shortest Job First (heap)";      runHeapBased(procs, gantt, BY_BURST); break;
        case 4: name = "Priority Scheduling (heap)";     runHeapBased(procs, gantt, BY_PRIORITY); break;
    }
    printResults(procs, gantt, name, "results.txt");
    cout << "(results appended to results.txt)\n";
}
