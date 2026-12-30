#include <stdlib.h>
#include "listEvents.h"

struct listEvents {
    link head;
    link end;
};

ListEvents createListEvents(void) {
    ListEvents list = malloc(sizeof(struct listEvents));
    if (!list) return NULL;
    list->head = NULL;
    list->end = NULL;
    return list;
}

void addEventToList(ListEvents list, Item item) {
    link node = newNode(item, NULL);
    if (!list->head) list->head = node;
    else setNext(list->end, node);
    list->end = node;
}

link getListHead(ListEvents list) { return list->head; }
void setListHead(ListEvents list, link l) { list->head = l; }
link getListEnd(ListEvents list) { return list->end; }
void setListEnd(ListEvents list, link l) { list->end = l; }

void clearListEvents(ListEvents list) {
    link current = list->head;
    while (current) {
        link following = next(current);
        deleteEvent(item(current));
        freeNode(current);
        current = following;
    }
    list->head = NULL;
    list->end = NULL;
}

void deleteListEvents(ListEvents list) {
    if (!list) return;
    clearListEvents(list);
    free(list);
}

void insertOrdered(ListEvents list, Event e) {
    link node = newNode(e, NULL);
    link previous = NULL, current = list->head;
    while (current && compareEvents(item(current), e) <= 0) {
        previous = current;
        current = next(current);
    }
    setNext(node, current);
    if (previous) setNext(previous, node);
    else list->head = node;
    if (!current) list->end = node;
}

int removeEventAtTime(ListEvents list, Date instant) {
    link previous = NULL, current = list->head;
    while (current) {
        Event e = item(current);
        Date start = getEventDate(e);
        Date end = sumMinutes(start, getEventDuration(e));
        int matches = end && !earliestDate(instant, start) && earliestDate(instant, end);
        deleteDate(end);
        if (matches) {
            link following = next(current);
            if (previous) setNext(previous, following);
            else list->head = following;
            if (list->end == current) list->end = previous;
            deleteEvent(e);
            freeNode(current);
            return 1;
        }
        previous = current;
        current = next(current);
    }
    return 0;
}

int removeEventsThroughDate(ListEvents list, Date limit) {
    int removed = 0;
    while (list->head) {
        link current = list->head;
        Event e = item(current);
        Date start = getEventDate(e);
        if (!oldestDay(start, limit) && !sameDay(start, limit)) break;
        list->head = next(current);
        deleteEvent(e);
        freeNode(current);
        removed++;
    }
    if (!list->head) list->end = NULL;
    return removed;
}
