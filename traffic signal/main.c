#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lane.h"
#include "queue.h"
#include "stack.h"
#include "utils.h"

void print_menu() {
    printf("\n=== Traffic Signal Simulation Menu ===\n");
    printf("1. Add lane\n");
    printf("2. Remove lane\n");
    printf("3. Simulate ticks\n");
    printf("4. Show status\n");
    printf("5. Undo last event\n");
    printf("6. Enqueue manual vehicle\n");
    printf("7. Exit\n");
    printf("Enter choice: ");
}

int main() {
    LaneList *list = create_lane_list();
    EventStack *history = create_stack();
    int choice;

    // default lanes
    add_lane(list, 1, 1);
    add_lane(list, 2, 1);
    add_lane(list, 3, 1);

    printf("Traffic Signal Simulation started. Default lanes 1,2,3 added.\n");

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) { // clear input
            while (getchar() != '\n'); continue;
        }
        if (choice == 1) {
            int id, gt;
            printf("Enter new lane id: "); scanf("%d", &id);
            printf("Enter green time (ticks): "); scanf("%d", &gt);
            if (find_lane(list, id)) { printf("Lane %d already exists.\n", id); continue; }
            add_lane(list, id, gt);
            char buf[128]; snprintf(buf, sizeof(buf), "Added lane %d (green=%d)", id, gt); push_event(history, buf);
            printf("Lane %d added.\n", id);
        } else if (choice == 2) {
            int id; printf("Enter lane id to remove: "); scanf("%d", &id);
            if (remove_lane(list, id)) { char buf[128]; snprintf(buf, sizeof(buf), "Removed lane %d", id); push_event(history, buf); printf("Lane %d removed.\n", id); }
            else printf("Lane %d not found.\n", id);
        } else if (choice == 3) {
            int ticks, rate;
            printf("Enter number of ticks to simulate: "); scanf("%d", &ticks);
            printf("Enter arrival rate (max vehicles per lane per tick): "); scanf("%d", &rate);
            simulate_ticks(list, history, ticks, rate);
        } else if (choice == 4) {
            print_status(list);
            printf("Total waiting across lanes: %d\n", total_vehicles_waiting(list));
        } else if (choice == 5) {
            char *ev = pop_event(history);
            if (ev) { printf("Undid event: %s\n", ev); free(ev); }
            else printf("No events to undo.\n");
        } else if (choice == 6) {
            int lane_id; printf("Enter lane id to enqueue vehicle: "); scanf("%d", &lane_id);
            Lane *l = find_lane(list, lane_id);
            if (!l) { printf("Lane not found.\n"); continue; }
            int pr; printf("Priority? (0 normal, 1 emergency): "); scanf("%d", &pr);
            // arrival_time = 0 for manual immediate arrival
            enqueue(l->vehicles, rand()%10000 + 1000, pr, 0);
            char buf[128]; snprintf(buf, sizeof(buf), "Manual vehicle enqueued lane %d (prio=%d)", lane_id, pr); push_event(history, buf);
            printf("Vehicle enqueued to lane %d.\n", lane_id);
        } else if (choice == 7) {
            break;
        } else printf("Invalid choice.\n");
    }

    // cleanup
    free_lane_list(list);
    free_stack(history);
    printf("Exiting. Goodbye.\n");
    return 0;
}
