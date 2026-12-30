#ifndef COMMAND_H
#define COMMAND_H

#include "agenda.h"

typedef struct command* Command;

int identifyCmdCommand(char* line);
int runCmdCommand(Command c, Agenda agenda);
Command createCommand(char* line);
void deleteCommand(Command c);
int getCommandCode(Command c);
char* getArguments(Command c);

void handleRegisterEvent(char* args, Agenda agenda);

ListEvents handleListRoomEvents(char* args, Agenda agenda);
ListEvents handleListRoomEventsByDate(char* args, Agenda agenda, int* year, int* month, int* day);

#endif