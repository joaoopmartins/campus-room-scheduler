#ifndef AGENDA_H
#define AGENDA_H

#include <stdio.h>
#include "room.h"

typedef struct agenda* Agenda;
Agenda createAgenda(int nRooms);
void deleteAgenda(Agenda agenda);
int getNumRooms(Agenda agenda);
Room getRoomAt(Agenda agenda, int index);
Room getRoomByName(Agenda agenda, char* roomName);
int createRoomInAgenda(Agenda agenda, char* roomName);
void readFileAgenda(FILE* fic, Agenda agenda, int nEvents);
void readFileEvents(FILE* fic, Agenda agenda);
ListEvents getEventsFromRoom(Agenda agenda, char* roomName);
void printAllEvents(Agenda agenda);
void saveAgendaToFile(Agenda agenda, char* filename);
void sortAllEventsInAgenda(Agenda agenda);

/* On success the agenda owns the event. On failure the caller retains it.
   Returns 1 for success, 0 for overlap and -1 for no available room. */
int registerEvent(Agenda agenda, Event event);
/* The returned array is owned by the caller; its events remain borrowed. */
Event* getOrderedEvents(Agenda agenda, int* count);
#endif
