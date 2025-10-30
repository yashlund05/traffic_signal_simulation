#include <stdio.h>
#include <stdlib.h>
#include "lane.h"
#include "queue.h"

LaneList* create_lane_list() {
    LaneList *l = (LaneList*)malloc(sizeof(LaneList));
    l->head = NULL; l->count = 0;
    return l;
}

Lane* add_lane(LaneList *list, int lane_id, int green_time) {
    if (!list) return NULL;
    Lane *ln = (Lane*)malloc(sizeof(Lane));
    ln->lane_id = lane_id;
    ln->green_time = green_time;
    ln->vehicles = create_queue();
    ln->total_passed = 0;
    ln->total_wait_time = 0;
    ln->max_queue_len = 0;
    ln->next = NULL;

    // Insert at tail of linked list
    if (!list->head) list->head = ln;
    else {
        Lane *cur = list->head;
        while (cur->next) cur = cur->next;
        cur->next = ln;
    }
    list->count++;
    return ln;
}

int remove_lane(LaneList *list, int lane_id) {
    if (!list || !list->head) return 0;
    Lane *cur = list->head, *prev = NULL;
    while (cur) {
        if (cur->lane_id == lane_id) {
            if (prev) prev->next = cur->next;
            else list->head = cur->next;
            // free queue
            free_queue(cur->vehicles);
            free(cur);
            list->count--;
            return 1;
        }
        prev = cur; cur = cur->next;
    }
    return 0;
}

Lane* find_lane(LaneList *list, int lane_id) {
    if (!list) return NULL;
    Lane *cur = list->head;
    while (cur) {
        if (cur->lane_id == lane_id) return cur;
        cur = cur->next;
    }
    return NULL;
}

void free_lane_list(LaneList *list) {
    if (!list) return;
    Lane *cur = list->head;
    while (cur) {
        Lane *tmp = cur; cur = cur->next;
        free_queue(tmp->vehicles);
        free(tmp);
    }
    free(list);
}
