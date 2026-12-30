#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "agenda.h"

struct agenda {
    Room* rooms;
    int nRooms;
};

Agenda createAgenda(int nRooms) {
    if (nRooms < 0) return NULL;
    Agenda agenda = malloc(sizeof(struct agenda));
    if (!agenda) return NULL;
    agenda->rooms = nRooms ? calloc((size_t)nRooms, sizeof(Room)) : NULL;
    if (nRooms && !agenda->rooms) { free(agenda); return NULL; }
    agenda->nRooms = nRooms;
    return agenda;
}

void deleteAgenda(Agenda agenda) {
    if (!agenda) return;
    for (int i = 0; i < agenda->nRooms; i++)
        if (agenda->rooms[i]) deleteRoom(agenda->rooms[i]);
    free(agenda->rooms);
    free(agenda);
}

int getNumRooms(Agenda agenda) { return agenda->nRooms; }

Room getRoomAt(Agenda agenda, int index) {
    if (index < 0 || index >= agenda->nRooms) return NULL;
    return agenda->rooms[index];
}

Room getRoomByName(Agenda agenda, char* roomName) {
    if (!roomName) return NULL;
    for (int i = 0; i < agenda->nRooms; i++) {
        Room room = agenda->rooms[i];
        if (room && strcmp(getRoomName(room), roomName) == 0) return room;
    }
    return NULL;
}

int createRoomInAgenda(Agenda agenda, char* roomName) {
    if (getRoomByName(agenda, roomName)) return 0;
    for (int i = 0; i < agenda->nRooms; i++) {
        if (!agenda->rooms[i]) {
            agenda->rooms[i] = createRoom(roomName);
            return agenda->rooms[i] ? 1 : -1;
        }
    }
    return -1;
}

ListEvents getEventsFromRoom(Agenda agenda, char* roomName) {
    Room room = getRoomByName(agenda, roomName);
    return room ? getRoomListEvents(room) : NULL;
}

int registerEvent(Agenda agenda, Event event) {
    Room room = getRoomByName(agenda, getEventRoom(event));
    if (!room) {
        if (createRoomInAgenda(agenda, getEventRoom(event)) < 0) return -1;
        room = getRoomByName(agenda, getEventRoom(event));
    }
    ListEvents list = getRoomListEvents(room);
    for (link current = getListHead(list); current; current = next(current))
        if (eventsOverlap(item(current), event)) return 0;
    insertOrdered(list, event);
    return 1;
}

void readFileAgenda(FILE* fic, Agenda agenda, int nEvents) {
    for (int i = 0; i < nEvents; i++) {
        Event event = readEventsLine(fic);
        if (!event) { fprintf(stderr, "Erro ao ler evento da agenda #%d.\n", i + 1); continue; }
        if (registerEvent(agenda, event) != 1) {
            fprintf(stderr, "Evento invalido na agenda #%d.\n", i + 1);
            deleteEvent(event);
        }
    }
}

void readFileEvents(FILE* fic, Agenda agenda) {
    int nEvents;
    if (fscanf(fic, "%d", &nEvents) != 1 || nEvents < 0) {
        fprintf(stderr, "Cabecalho de eventos invalido.\n");
        return;
    }
    int ch;
    while ((ch = fgetc(fic)) != '\n' && ch != EOF) {}
    for (int i = 0; i < nEvents; i++) {
        Event event = readEventsLine(fic);
        if (!event) { fprintf(stderr, "Erro ao ler evento #%d.\n", i + 1); continue; }
        int result = registerEvent(agenda, event);
        if (result == 1) printf("REGISTADO\n");
        else {
            printf("%s\n", result == 0 ? "ERRO SOBREPOSICAO" : "ERRO SALA");
            deleteEvent(event);
        }
    }
}

static int compareEventPointers(const void* a, const void* b) {
    return compareEvents(*(const Event*)a, *(const Event*)b);
}

Event* getOrderedEvents(Agenda agenda, int* count) {
    *count = 0;
    for (int i = 0; i < agenda->nRooms; i++) {
        Room room = agenda->rooms[i];
        if (!room) continue;
        for (link c = getListHead(getRoomListEvents(room)); c; c = next(c)) (*count)++;
    }
    if (*count == 0) return NULL;
    Event* events = malloc((size_t)*count * sizeof(Event));
    if (!events) { *count = -1; return NULL; }
    int index = 0;
    for (int i = 0; i < agenda->nRooms; i++) {
        Room room = agenda->rooms[i];
        if (!room) continue;
        for (link c = getListHead(getRoomListEvents(room)); c; c = next(c))
            events[index++] = item(c);
    }
    qsort(events, (size_t)*count, sizeof(Event), compareEventPointers);
    return events;
}

void printAllEvents(Agenda agenda) {
    int count;
    Event* events = getOrderedEvents(agenda, &count);
    for (int i = 0; i < count; i++) printEvent(events[i]);
    free(events);
}

void saveAgendaToFile(Agenda agenda, char* filename) {
    int count;
    Event* events = getOrderedEvents(agenda, &count);
    if (count < 0) { fprintf(stderr, "Memoria insuficiente.\n"); return; }
    FILE* f = fopen(filename, "w");
    if (!f) { fprintf(stderr, "Erro ao abrir ficheiro para escrita: %s\n", filename); free(events); return; }
    fprintf(f, "%d %d\n", count, getNumRooms(agenda));
    for (int i = 0; i < count; i++) {
        Event e = events[i];
        Date d = getEventDate(e);
        fprintf(f, "%04d %02d %02d %02d %02d %d %s : %s : %s\n",
            getYear(d), getMonth(d), getDay(d), getHour(d), getMinutes(d),
            getEventDuration(e), getEventRoom(e), getEvent(e), getEventResponsible(e));
    }
    int failed = ferror(f);
    if (fclose(f) != 0) failed = 1;
    free(events);
    if (failed) fprintf(stderr, "Erro ao gravar agenda: %s\n", filename);
}

/* Retained for callers that need to rebuild the per-room sorted lists. */
void sortAllEventsInAgenda(Agenda agenda) {
    for (int i = 0; i < agenda->nRooms; i++) {
        Room room = agenda->rooms[i];
        if (!room) continue;
        ListEvents list = getRoomListEvents(room);
        ListEvents sorted = createListEvents();
        for (link c = getListHead(list); c; c = next(c)) {
            Event copy = copyEvent(item(c));
            if (copy) insertOrdered(sorted, copy);
        }
        setRoomListEvents(room, sorted);
        deleteListEvents(list);
    }
}
