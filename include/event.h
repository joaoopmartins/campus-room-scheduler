#ifndef EVENT_H
#define EVENT_H

#include <stdio.h>
#include "date.h"
#include "utils.h"



typedef struct event* Event;

Event createEvent(Date date, int duration, char* room, char* eventName, char* responsiblePerson);

void deleteEvent(Event event);

Date getEventDate(Event event);

int getEventDuration(Event event);

char* getEventRoom(Event event);

char* getEvent(Event event);

char* getEventResponsible(Event event);

void printEvent(Event event);

Event parseEventLine(const char* line);
Event readEventsLine(FILE* fic);

int compareEvents(Event a, Event b);
int eventsOverlap(Event eventA, Event eventB);

Event copyEvent(Event e);

#endif