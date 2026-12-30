#include <stdlib.h>
#include "room.h"
#include "utils.h"

struct room {
    char* roomName;
    ListEvents events;
};

Room createRoom(char* roomName) {
    Room room = malloc(sizeof(struct room));
    if (!room) return NULL;
    room->roomName = stringCopy(roomName);
    room->events = createListEvents();
    if (!room->roomName || !room->events) {
        free(room->roomName);
        deleteListEvents(room->events);
        free(room);
        return NULL;
    }
    return room;
}

void deleteRoom(Room room) {
    if (!room) return;
    free(room->roomName);
    deleteListEvents(room->events);
    free(room);
}

char* getRoomName(Room room) { return room->roomName; }
ListEvents getRoomListEvents(Room room) { return room->events; }
void setRoomListEvents(Room room, ListEvents events) { room->events = events; }
