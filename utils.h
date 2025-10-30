#ifndef UTILS_H
#define UTILS_H

#include "lane.h"
#include "stack.h"

void simulate_ticks(LaneList *list, EventStack *history, int ticks, int arrival_rate);
void print_status(LaneList *list);
int total_vehicles_waiting(LaneList *list);

#endif // UTILS_H
