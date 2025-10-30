#ifndef STACK_H
#define STACK_H

#define EVENT_DESC_LEN 128

typedef struct Event {
    char desc[EVENT_DESC_LEN];
    struct Event *next;
} Event;

typedef struct EventStack {
    Event *top;
    int size;
} EventStack;

EventStack* create_stack();
void push_event(EventStack *s, const char *desc);
char* pop_event(EventStack *s);
void free_stack(EventStack *s);

#endif // STACK_H
