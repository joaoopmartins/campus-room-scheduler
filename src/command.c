#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include "command.h"
#include "utils.h"

struct command {
    int code;
    char* arguments;
};

int identifyCmdCommand(char* line) {
    char cmd[10];
    int used = 0;
    if (!line || sscanf(line, "%9s%n", cmd, &used) != 1) return 0;
    if (line[used] && !isspace((unsigned char)line[used])) return 0;
    const char* names[] = {"r", "d", "do", "lr", "lrd", "ln", "lnd", "lad", "lbd", "exit"};
    for (int i = 0; i < 10; i++) if (strcmp(cmd, names[i]) == 0) return i + 1;
    return 0;
}

Command createCommand(char* line) {
    Command c = malloc(sizeof(struct command));
    if (!c) return NULL;
    c->code = identifyCmdCommand(line);
    char cmd[10];
    int offset = 0;
    if (sscanf(line, "%9s %n", cmd, &offset) != 1) offset = 0;
    c->arguments = stringCopy(line + offset);
    if (!c->arguments) { free(c); return NULL; }
    return c;
}

void deleteCommand(Command c) {
    if (c) { free(c->arguments); free(c); }
}
int getCommandCode(Command c) { return c->code; }
char* getArguments(Command c) { return c->arguments; }

static int parseDay(const char* args, int* year, int* month, int* day) {
    int used = 0;
    if (sscanf(args, "%d %d %d %n", year, month, day, &used) != 3 || !used || args[used]) return 0;
    return isValidDate(*year, *month, *day, 0, 0);
}

static Date readDay(const char* args) {
    int y, m, d;
    if (!parseDay(args, &y, &m, &d)) return NULL;
    return createDate(y, m, d, 0, 0);
}

/* Parse a room name followed by a date. Room names may contain spaces. */
ListEvents handleListRoomEventsByDate(char* args, Agenda agenda, int* year, int* month, int* day) {
    char* copy = stringCopy(args);
    if (!copy) return NULL;
    cleanLine(copy);
    char* end = copy + strlen(copy);
    for (int field = 0; field < 3; field++) {
        while (end > copy && isspace((unsigned char)end[-1])) end--;
        while (end > copy && !isspace((unsigned char)end[-1])) end--;
    }
    ListEvents result = NULL;
    if (end > copy && parseDay(end, year, month, day)) {
        *end = '\0';
        char* room = myStrcopyTrim(copy);
        result = getEventsFromRoom(agenda, room);
        free(room);
    }
    free(copy);
    return result;
}

ListEvents handleListRoomEvents(char* args, Agenda agenda) {
    char* room = myStrcopyTrim(args);
    ListEvents list = getEventsFromRoom(agenda, room);
    free(room);
    return list;
}

void handleRegisterEvent(char* args, Agenda agenda) {
    Event e = parseEventLine(args);
    if (!e) { printf("Argumentos invalidos.\n"); return; }
    int result = registerEvent(agenda, e);
    if (result == 1) printf("REGISTADO\n");
    else {
        printf("%s\n", result == 0 ? "ERRO SOBREPOSICAO" : "ERRO SALA");
        deleteEvent(e);
    }
}

static void deleteAtTime(char* args, Agenda agenda) {
    int y, m, d, h, min, used = 0;
    if (sscanf(args, "%d %d %d %d %d %n", &y, &m, &d, &h, &min, &used) != 5
        || !used || !isValidDate(y, m, d, h, min)) {
        printf("Argumentos invalidos.\n"); return;
    }
    char* room = myStrcopyTrim(args + used);
    ListEvents list = getEventsFromRoom(agenda, room);
    free(room);
    if (!list) { printf("Sala nao encontrada.\n"); return; }
    Date instant = createDate(y, m, d, h, min);
    if (!instant) return;
    printf("%s\n", removeEventAtTime(list, instant) ? "APAGADO" : "Evento nao encontrado.");
    deleteDate(instant);
}

static void deleteThroughDay(char* args, Agenda agenda) {
    Date limit = readDay(args);
    if (!limit) { printf("Argumentos invalidos.\n"); return; }
    int removed = 0;
    for (int i = 0; i < getNumRooms(agenda); i++) {
        Room room = getRoomAt(agenda, i);
        if (room) removed += removeEventsThroughDate(getRoomListEvents(room), limit);
    }
    printf("Eventos apagados: %d\n", removed);
    deleteDate(limit);
}

/* Shared global listing: order is start time, then room name. */
static void listGlobal(Agenda agenda, int maximum, Date from, Date through) {
    int count, printed = 0;
    Event* events = getOrderedEvents(agenda, &count);
    if (count < 0) { fprintf(stderr, "Memoria insuficiente.\n"); return; }
    for (int i = 0; i < count && printed < maximum; i++) {
        Date start = getEventDate(events[i]);
        if (from && oldestDay(start, from)) continue;
        if (through && oldestDay(through, start)) continue;
        printEvent(events[i]);
        printed++;
    }
    free(events);
}

static int readMaximum(const char* args, int* maximum, int withDate, Date* date) {
    char* end;
    long n = strtol(args, &end, 10);
    if (end == args || n < 0 || n > INT_MAX) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (withDate) {
        *date = readDay(end);
        if (!*date) return 0;
    } else if (*end) return 0;
    *maximum = (int)n;
    return 1;
}

int runCmdCommand(Command c, Agenda agenda) {
    if (!c) return 0;
    char* args = getArguments(c);
    switch (getCommandCode(c)) {
        case 1: handleRegisterEvent(args, agenda); break;
        case 2: deleteAtTime(args, agenda); break;
        case 3: deleteThroughDay(args, agenda); break;
        case 4: {
            ListEvents list = handleListRoomEvents(args, agenda);
            if (!list) { printf("Sala nao encontrada.\n"); break; }
            for (link p = getListHead(list); p; p = next(p)) printEvent(item(p));
            break;
        }
        case 5: {
            int y, m, d;
            ListEvents list = handleListRoomEventsByDate(args, agenda, &y, &m, &d);
            if (!list) { printf("Sala nao encontrada ou argumentos invalidos.\n"); break; }
            Date day = createDate(y, m, d, 0, 0);
            if (!day) break;
            for (link p = getListHead(list); p; p = next(p))
                if (sameDay(getEventDate(item(p)), day)) printEvent(item(p));
            deleteDate(day);
            break;
        }
        case 6:
        case 7: {
            int maximum;
            Date from = NULL;
            if (!readMaximum(args, &maximum, getCommandCode(c) == 7, &from)) {
                printf("Argumentos invalidos.\n"); break;
            }
            listGlobal(agenda, maximum, from, NULL);
            deleteDate(from);
            break;
        }
        case 8: {
            Date day = readDay(args);
            if (!day) { printf("Argumentos invalidos.\n"); break; }
            listGlobal(agenda, INT_MAX, day, day);
            deleteDate(day);
            break;
        }
        case 9: {
            int y1, m1, d1, y2, m2, d2, used = 0;
            if (sscanf(args, "%d %d %d %d %d %d %n", &y1, &m1, &d1, &y2, &m2, &d2, &used) != 6
                || !used || args[used] || !isValidDate(y1, m1, d1, 0, 0)
                || !isValidDate(y2, m2, d2, 0, 0)) {
                printf("Argumentos invalidos.\n"); break;
            }
            Date from = createDate(y1, m1, d1, 0, 0);
            Date through = createDate(y2, m2, d2, 0, 0);
            if (from && through && !oldestDay(through, from)) listGlobal(agenda, INT_MAX, from, through);
            else printf("Intervalo invalido.\n");
            deleteDate(from);
            deleteDate(through);
            break;
        }
        case 10: return 1;
        default: printf("Comando invalido.\n"); break;
    }
    return 0;
}
