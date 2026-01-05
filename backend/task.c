#include "task.h"

int calculatePriority(int deadline, int importance, int urgency) {
    return deadline + (importance * 2) + urgency;
}
