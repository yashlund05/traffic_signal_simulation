#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

EventStack* create_stack() {
    EventStack *s = (EventStack*)malloc(sizeof(EventStack));
    s->top = NULL; s->size = 0;
    return s;
}

void push_event(EventStack *s, const char *desc) {
    if (!s) return;
    Event *e = (Event*)malloc(sizeof(Event));
    strncpy(e->desc, desc, sizeof(e->desc)-1);
    e->desc[sizeof(e->desc)-1] = '\0';
    e->next = s->top;
    s->top = e;
    s->size++;
}

char* pop_event(EventStack *s) {
    if (!s || !s->top) return NULL;
    Event *e = s->top;
    s->top = e->next;
    s->size--;
    char *out = (char*)malloc(strlen(e->desc)+1);
    strcpy(out, e->desc);
    free(e);
    return out;
}

void free_stack(EventStack *s) {
    if (!s) return;
    Event *cur = s->top;
    while (cur) {
        Event *tmp = cur; cur = cur->next; free(tmp);
    }
    free(s);
}
