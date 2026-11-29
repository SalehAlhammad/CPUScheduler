#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "ProcessList.h"
#include "Scheduler.h"
using namespace std;

int readInt(const string& prompt, int minVal) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a whole number >= " << minVal << ".\n";
    }
}

void addProcess(ProcessList& list) {
    Process p;
    p.pid      = readInt("PID (>=1): ", 1);
    p.arrival  = readInt("Arrival time (>=0): ", 0);
    p.burst    = readInt("Burst time (>=1): ", 1);
    p.priority = readInt("Priority (lower = more urgent, >=0): ", 0);
    p.remaining = p.burst; p.start = -1;
    p.finish = p.waiting = p.turnaround = 0;
    cout << (list.add(p) ? "Process added.\n" : "A process with that PID already exists.\n");
}

void editProcess(ProcessList& list) {
    Process* p = list.find(readInt("PID to edit: ", 1));
    if (!p) { cout << "Process not found.\n"; return; }
    p->arrival  = readInt("New arrival time (>=0): ", 0);
    p->burst    = readInt("New burst time (>=1): ", 1);
    p->priority = readInt("New priority (>=0): ", 0);
    p->remaining = p->burst;
    cout << "Process updated.\n";
}

void deleteProcess(ProcessList& list) {
    cout << (list.remove(readInt("PID to delete: ", 1)) ? "Process deleted.\n" : "Process not found.\n");
}

void searchProcess(ProcessList& list) {
    Process* p = list.find(readInt("PID to search: ", 1));
    if (!p) { cout << "Process not found.\n"; return; }
    cout << "Found -> PID " << p->pid << ", arrival " << p->arrival
         << ", burst " << p->burst << ", priority " << p->priority << "\n";
}

void simulationMenu(ProcessList& list) {
    if (list.empty()) { cout << "Add some processes first.\n"; return; }
    cout << "\n1) FCFS\n2) Round Robin\n3) Shortest Job First\n4) Priority\n";
    int algo = readInt("Choose algorithm (1-4): ", 1);
    if (algo > 4) { cout << "Invalid choice.\n"; return; }
    int quantum = 0;
    if (algo == 2) quantum = readInt("Time quantum (>=1): ", 1);
    runSimulation(list, algo, quantum);
}

int main() {
    ProcessList list;
    const string dataFile = "processes.txt";

    int loaded = list.loadFromFile(dataFile);
    if (loaded >= 0) cout << "Loaded " << loaded << " process(es) from " << dataFile << ".\n";
    else cout << "No " << dataFile << " found. Starting with an empty list.\n";

    int choice;
    do {
        cout << "\n===== CPU Scheduling Simulator =====\n"
             << "1. Add process\n2. Edit process\n3. Delete process\n"
             << "4. Search process\n5. Print processes\n6. Run simulation\n"
             << "7. Save to file\n8. Load from file\n0. Exit\n";
        choice = readInt("Choice: ", 0);
        switch (choice) {
            case 1: addProcess(list); break;
            case 2: editProcess(list); break;
            case 3: deleteProcess(list); break;
            case 4: searchProcess(list); break;
            case 5: if (list.empty()) cout << "No processes.\n"; else list.print(); break;
            case 6: simulationMenu(list); break;
            case 7: cout << (list.saveToFile(dataFile) ? "Saved.\n" : "Could not write file.\n"); break;
            case 8: {
                int n = list.loadFromFile(dataFile);
                if (n < 0) cout << "File not found.\n";
                else cout << "Loaded " << n << " process(es).\n";
                break;
            }
            case 0: list.saveToFile(dataFile); cout << "Saved. Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
