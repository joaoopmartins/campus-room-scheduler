#ifndef LISTEVENTS_H
#define LISTEVENTS_H

#include "event.h"
#include "list.h"

typedef struct listEvents* ListEvents;

ListEvents createListEvents();
void addEventToList(ListEvents list, Item item);



link getListHead(ListEvents list);
void setListHead(ListEvents list, link l);

link getListEnd(ListEvents list);
void setListEnd(ListEvents list, link l);

void clearListEvents(ListEvents list);
void deleteListEvents(ListEvents list);
int removeEventAtTime(ListEvents list, Date instant);
int removeEventsThroughDate(ListEvents list, Date limit);
void insertOrdered(ListEvents list, Event e);


#endif