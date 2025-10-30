#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

Queue* create_queue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue *q, int id, int priority, int arrival_time) {
    if (!q) return;
    Vehicle *v = (Vehicle*)malloc(sizeof(Vehicle));
    v->id = id; v->priority = priority; v->arrival_time = arrival_time; v->next = NULL;
    // Priority handling: if emergency, place at front (but still within queue structure)
    if (priority) {
        // Insert at front
        v->next = q->front;
        q->front = v;
        if (q->rear == NULL) q->rear = v;
    } else {
        if (q->rear) q->rear->next = v;
        q->rear = v;
        if (q->front == NULL) q->front = v;
    }
    q->size++;
}

Vehicle* dequeue(Queue *q) {
    if (!q || !q->front) return NULL;
    Vehicle *v = q->front;
    q->front = v->next;
    if (q->front == NULL) q->rear = NULL;
    v->next = NULL;
    q->size--;
    return v;
}

Vehicle* peek(Queue *q) {
    if (!q) return NULL;
    return q->front;
}

int queue_size(Queue *q) {
    return q ? q->size : 0;
}

void free_queue(Queue *q) {
    if (!q) return;
    Vehicle *cur = q->front;
    while (cur) {
        Vehicle *tmp = cur; cur = cur->next; free(tmp);
    }
    free(q);
}
