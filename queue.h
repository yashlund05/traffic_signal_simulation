#ifndef QUEUE_H
#define QUEUE_H

typedef struct Vehicle {
    int id;
    int priority; // 0 normal, 1 emergency
    int arrival_time;
    struct Vehicle *next;
} Vehicle;

typedef struct Queue {
    Vehicle *front;
    Vehicle *rear;
    int size;
} Queue;

Queue* create_queue();
void enqueue(Queue *q, int id, int priority, int arrival_time);
Vehicle* dequeue(Queue *q);
Vehicle* peek(Queue *q);
int queue_size(Queue *q);
void free_queue(Queue *q);

#endif // QUEUE_H
