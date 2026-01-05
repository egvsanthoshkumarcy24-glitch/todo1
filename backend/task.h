#ifndef TASK_H
#define TASK_H

typedef struct {
    int taskId;
    char title[50];
    int deadline;
    int importance;
    int urgency;
    int priority;
} Task;

int calculatePriority(int deadline, int importance, int urgency);

#endif
