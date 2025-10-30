#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utils.h"
#include "queue.h"
#include <string.h>

// Simple counter for vehicle IDs
static int vehicle_counter = 1;

// Helper: count total waiting vehicles
int total_vehicles_waiting(LaneList *list) {
    int total = 0;
    Lane *cur = list->head;
    while (cur) {
        total += cur->vehicles->size;
        cur = cur->next;
    }
    return total;
}

// Simulate ticks: at each tick, possibly add vehicles, rotate signals round-robin.
void simulate_ticks(LaneList *list, EventStack *history, int ticks, int arrival_rate) {
    if (!list || !list->head) {
        printf("No lanes to simulate. Add lanes first.\n");
        return;
    }
    srand((unsigned)time(NULL));
    Lane *cur = list->head;
    int lane_index = 0;

    for (int t = 1; t <= ticks; ++t) {
        printf("\n--- Tick %d ---\n", t);

        // Random arrivals per lane (0..arrival_rate vehicles)
        Lane *iter = list->head;
        while (iter) {
            int arrivals = rand() % (arrival_rate + 1); // 0..arrival_rate
            for (int i = 0; i < arrivals; ++i) {
                int priority = (rand() % 50 == 0) ? 1 : 0; // ~2% emergency
                enqueue(iter->vehicles, vehicle_counter++, priority, t);
                if (iter->vehicles->size > iter->max_queue_len) iter->max_queue_len = iter->vehicles->size;
                char buf[128];
                snprintf(buf, sizeof(buf), "Vehicle %d arrived lane %d (prio=%d) at t=%d", vehicle_counter-1, iter->lane_id, priority, t);
                push_event(history, buf);
            }
            iter = iter->next;
        }

        // Give green to current lane for its green_time or 1 tick per simulation step here
        Lane *active = cur;
        if (!active) active = list->head;
        printf("Green: Lane %d (queue=%d)\n", active->lane_id, active->vehicles->size);

        // Let up to green_time vehicles pass (for simplicity, one per tick or more)
        int to_pass = active->green_time > 0 ? active->green_time : 1;
        for (int p = 0; p < to_pass; ++p) {
            Vehicle *v = dequeue(active->vehicles);
            if (!v) break;
            int wait = t - v->arrival_time;
            active->total_passed++;
            active->total_wait_time += wait;
            char buf[128];
            snprintf(buf, sizeof(buf), "Vehicle %d passed lane %d at t=%d (wait=%d)", v->id, active->lane_id, t, wait);
            push_event(history, buf);
            free(v);
        }

        // Move to next lane (round robin)
        cur = cur->next ? cur->next : list->head;
        // Print simple status
        print_status(list);
    }
    printf("\nSimulation finished for %d ticks.\n", ticks);
}

void print_status(LaneList *list) {
    printf("Current lanes status:\n");
    Lane *cur = list->head;
    while (cur) {
        double avg_wait = cur->total_passed ? ((double)cur->total_wait_time / cur->total_passed) : 0.0;
        printf(" Lane %d | waiting=%d | passed=%d | avg_wait=%.2f | max_q=%d\n", cur->lane_id, cur->vehicles->size, cur->total_passed, avg_wait, cur->max_queue_len);
        cur = cur->next;
    }
}
