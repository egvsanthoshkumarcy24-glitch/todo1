#include <stdio.h>
#include "scheduler.h"
#include "task.h"

int main() {
    initScheduler();

    Task t1 = {1, "Study DSA", 2, 5, 4};
    t1.priority = calculatePriority(2,5,4);

    Task t2 = {2, "EL Project", 1, 5, 5};
    t2.priority = calculatePriority(1,5,5);

    addTask(t1);
    addTask(t2);

    Task* next = getNextTask();
    printf("Next Task: %s\n", next->title);

    Task done = completeTask();
    printf("Completed: %s\n", done.title);

    return 0;
}
