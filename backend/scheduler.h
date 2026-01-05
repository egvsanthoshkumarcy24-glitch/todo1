#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"

#define MAX 100
#define MAP_SIZE 101
#define HISTORY 10

typedef struct {
    Task heap[MAX];
    int size;
} MinHeap;

typedef struct {
    Task* map[MAP_SIZE];
} HashMap;

typedef struct {
    Task queue[HISTORY];
    int front, rear, count;
} Queue;

void initScheduler();
void addTask(Task t);
Task* getNextTask();
Task completeTask();

#endif
