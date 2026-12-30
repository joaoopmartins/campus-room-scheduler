#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "event.h"
#include "utils.h"

struct event {
    Date date;
    int duration;
    char* room;
    char* eventName;
    char* responsiblePerson;
};

/* Ownership of date is transferred to the event on success. Strings are copied. */
Event createEvent(Date date, int duration, char* room, char* eventName, char* responsiblePerson) {
    if (date == NULL || room == NULL || eventName == NULL || responsiblePerson == NULL) return NULL;
    Event event = malloc(sizeof(struct event));
    if (event == NULL) return NULL;
    event->date = date;
    event->duration = duration;
    event->room = stringCopy(room);
    event->eventName = stringCopy(eventName);
    event->responsiblePerson = stringCopy(responsiblePerson);
    if (!event->room || !event->eventName || !event->responsiblePerson) {
        free(event->room);
        free(event->eventName);
        free(event->responsiblePerson);
        free(event);
        return NULL;
    }
    return event;
}

void deleteEvent(Event event) {
    if (event == NULL) return;
    deleteDate(event->date);
    free(event->room);
    free(event->eventName);
    free(event->responsiblePerson);
    free(event);
}

Date getEventDate(Event event) { return event->date; }
int getEventDuration(Event event) { return event->duration; }
char* getEventRoom(Event event) { return event->room; }
char* getEvent(Event event) { return event->eventName; }
char* getEventResponsible(Event event) { return event->responsiblePerson; }

void printEvent(Event e) {
    Date d = getEventDate(e);
    printf("Evento na sala |%s|: %04d-%02d-%02d %02d:%02d %d minutos -> |%s|%s|\n",
        getEventRoom(e), getYear(d), getMonth(d), getDay(d), getHour(d),
        getMinutes(d), getEventDuration(e), getEvent(e), getEventResponsible(e));
}

/* Parse one complete line in the format specified by the assignment. */
Event parseEventLine(const char* line) {
    int year, month, day, hour, minute, duration, offset = 0;
    char fields[BUFFER_SIZE];
    if (line == NULL || strlen(line) >= sizeof(fields)) return NULL;
    if (sscanf(line, "%d %d %d %d %d %d %n", &year, &month, &day, &hour,
        &minute, &duration, &offset) != 6 || offset == 0) return NULL;
    if (!isValidDate(year, month, day, hour, minute) || duration <= 0) return NULL;
    strcpy(fields, line + offset);
    cleanLine(fields);
    char* first = strchr(fields, ':');
    if (!first) return NULL;
    *first++ = '\0';
    char* second = strchr(first, ':');
    if (!second) return NULL;
    *second++ = '\0';
    char* room = myStrcopyTrim(fields);
    char* name = myStrcopyTrim(first);
    char* responsible = myStrcopyTrim(second);
    Event event = NULL;
    if (room && *room && name && *name && responsible && *responsible) {
        Date date = createDate(year, month, day, hour, minute);
        event = createEvent(date, duration, room, name, responsible);
        if (!event) deleteDate(date);
    }
    free(room);
    free(name);
    free(responsible);
    return event;
}

Event readEventsLine(FILE* fic) {
    char line[BUFFER_SIZE];
    if (fic == NULL || fgets(line, sizeof(line), fic) == NULL) return NULL;
    if (strchr(line, '\n') == NULL && !feof(fic)) {
        int ch;
        while ((ch = fgetc(fic)) != '\n' && ch != EOF) {}
        return NULL;
    }
    return parseEventLine(line);
}

int eventsOverlap(Event a, Event b) {
    Date startA = getEventDate(a), startB = getEventDate(b);
    Date endA = sumMinutes(startA, getEventDuration(a));
    Date endB = sumMinutes(startB, getEventDuration(b));
    int overlap = endA && endB && earliestDate(startA, endB) && earliestDate(startB, endA);
    deleteDate(endA);
    deleteDate(endB);
    return overlap;
}

Event copyEvent(Event e) {
    Date d = getEventDate(e);
    Date copy = createDate(getYear(d), getMonth(d), getDay(d), getHour(d), getMinutes(d));
    Event result = createEvent(copy, getEventDuration(e), getEventRoom(e), getEvent(e), getEventResponsible(e));
    if (!result) deleteDate(copy);
    return result;
}

/* Chronological order, with room name as the tie-breaker. */
int compareEvents(Event a, Event b) {
    Date da = getEventDate(a), db = getEventDate(b);
    if (earliestDate(da, db)) return -1;
    if (earliestDate(db, da)) return 1;
    return strcmp(getEventRoom(a), getEventRoom(b));
}
