#include "scheduler.h"
#include <stdio.h>
#include <string.h>

/* Global data structures */
MinHeap pq;
HashMap hm;
Queue history;

/* Utility function to swap two tasks */
void swap(Task* a, Task* b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

/* Heapify up (for insert) */
void heapifyUp(int i) {
    while (i > 0 && pq.heap[(i - 1) / 2].priority > pq.heap[i].priority) {
        swap(&pq.heap[i], &pq.heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/* Heapify down (for delete) */
void heapifyDown(int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < pq.size &&
        pq.heap[left].priority < pq.heap[smallest].priority)
        smallest = left;

    if (right < pq.size &&
        pq.heap[right].priority < pq.heap[smallest].priority)
        smallest = right;

    if (smallest != i) {
        swap(&pq.heap[i], &pq.heap[smallest]);
        heapifyDown(smallest);
    }
}

/* Initialize all data structures */
void initScheduler() {
    pq.size = 0;

    /* IMPORTANT FIX: memset value must be 0, not NULL */
    memset(hm.map, 0, sizeof(hm.map));

    history.front = 0;
    history.rear = 0;
    history.count = 0;
}

/* Add a task to scheduler */
void addTask(Task t) {
    if (pq.size >= MAX) {
        printf("Task limit reached!\n");
        return;
    }

    pq.heap[pq.size] = t;
    heapifyUp(pq.size);
    pq.size++;

    /* Store task reference in HashMap */
    hm.map[t.taskId % MAP_SIZE] = &pq.heap[pq.size - 1];
}

/* Get next highest priority task */
Task* getNextTask() {
    if (pq.size == 0)
        return NULL;
    return &pq.heap[0];
}

/* Complete the highest priority task */
Task completeTask() {
    Task completed;

    if (pq.size == 0) {
        strcpy(completed.title, "NO TASK");
        return completed;
    }

    completed = pq.heap[0];

    pq.heap[0] = pq.heap[pq.size - 1];
    pq.size--;
    heapifyDown(0);

    /* Store completed task in history queue */
    history.queue[history.rear] = completed;
    history.rear = (history.rear + 1) % HISTORY;

    if (history.count < HISTORY)
        history.count++;

    return completed;
}
