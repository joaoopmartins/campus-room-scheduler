#ifndef ROOM_H
#define ROOM_H

#include "listEvents.h"

typedef struct room* Room;

Room createRoom(char* roomName);
void deleteRoom(Room room);
char* getRoomName(Room room);
ListEvents getRoomListEvents(Room room);

void setRoomListEvents(Room room, ListEvents le);

#endif