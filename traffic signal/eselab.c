#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int DEQUE[SIZE];
int FRONT = -1;
int REAR = -1;

void insert_front(int value) {
    if (FRONT == 0) {
        printf("Cannot insert at front\n");
    } else if (FRONT == -1) {
        FRONT = REAR = 0;
        DEQUE[FRONT] = value;
        printf("Inserted %d at front\n", value);
    } else {
        FRONT = FRONT - 1;
        DEQUE[FRONT] = value;
        printf("Inserted %d at front\n", value);
    }
}

void insert_rear(int value) {
    if (REAR == SIZE - 1) {
        printf("Deque is full\n");
    } else if (FRONT == -1) {
        FRONT = REAR = 0;
        DEQUE[REAR] = value;
        printf("Inserted %d at rear\n", value);
    } else {
        REAR = REAR + 1;
        DEQUE[REAR] = value;
        printf("Inserted %d at rear\n", value);
    }
}

void delete_front() {
    if (FRONT == -1) {
        printf("Deque is empty\n");
    } else {
        printf("Deleted %d from front\n", DEQUE[FRONT]);
        if (FRONT == REAR) {
            // Only one element was present
            FRONT = REAR = -1;
        } else {
            FRONT = FRONT + 1;
        }
    }
}

void delete_rear() {
    if (REAR == -1) {
        printf("Deque is empty\n");
    } else {
        printf("Deleted %d from rear\n", DEQUE[REAR]);
        if (FRONT == REAR) {
            // Only one element was present
            FRONT = REAR = -1;
        } else {
            REAR = REAR - 1;
        }
    }
}

void display() {
    if (FRONT == -1) {
        printf("Deque is empty\n");
    } else {
        printf("Deque elements: ");
        for (int i = FRONT; i <= REAR; i++) {
            printf("%d ", DEQUE[i]);
        }
        printf("\n");
    }
}

int main() {
    int choice, value;

    while (1) {
        printf("\nENQUEDEQUE MENU\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at Rear\n");
        printf("3. Delete from Front\n");
        printf("4. Delete from Rear\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insert_front(value);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insert_rear(value);
                break;
            case 3:
                delete_front();
                break;
            case 4:
                delete_rear();
                break;
            case 5:
                display();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
