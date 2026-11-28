#pragma once

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int start;
    int finish;
    int waiting;
    int turnaround;
};
