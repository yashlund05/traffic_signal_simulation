#ifndef LANE_H
#define LANE_H

#include "queue.h"

typedef struct Lane {
    int lane_id;
    int green_time; // number of ticks it stays green
    Queue *vehicles;
    int total_passed;
    int total_wait_time;
    int max_queue_len;
    struct Lane *next; // for linked list of lanes
} Lane;

typedef struct LaneList {
    Lane *head;
    int count;
} LaneList;

LaneList* create_lane_list();
Lane* add_lane(LaneList *list, int lane_id, int green_time);
int remove_lane(LaneList *list, int lane_id);
Lane* find_lane(LaneList *list, int lane_id);
void free_lane_list(LaneList *list);

#endif // LANE_H
