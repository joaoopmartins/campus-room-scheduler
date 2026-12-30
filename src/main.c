#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "command.h"
#include "utils.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <agenda> <eventos>\n", argv[0]);
        return 1;
    }
    FILE* fAgenda = fopen(argv[1], "r");
    if (!fAgenda) { fprintf(stderr, "Ficheiro agenda nao encontrado.\n"); return 1; }
    FILE* fEvents = fopen(argv[2], "r");
    if (!fEvents) {
        fprintf(stderr, "Ficheiro eventos nao encontrado.\n");
        fclose(fAgenda);
        return 1;
    }
    int nEvents, nRooms;
    if (fscanf(fAgenda, "%d %d", &nEvents, &nRooms) != 2 || nEvents < 0 || nRooms < 0) {
        fprintf(stderr, "Cabecalho de agenda invalido.\n");
        fclose(fAgenda);
        fclose(fEvents);
        return 1;
    }
    int ch;
    while ((ch = fgetc(fAgenda)) != '\n' && ch != EOF) {}
    Agenda agenda = createAgenda(nRooms);
    if (!agenda) {
        fprintf(stderr, "Memoria insuficiente.\n");
        fclose(fAgenda);
        fclose(fEvents);
        return 1;
    }
    readFileAgenda(fAgenda, agenda, nEvents);
    fclose(fAgenda);
    readFileEvents(fEvents, agenda);
    fclose(fEvents);

    char line[BUFFER_SIZE];
    while (1) {
        printf("> ");
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) break;
        if (!strchr(line, '\n') && !feof(stdin)) {
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Comando demasiado longo.\n");
            continue;
        }
        cleanLine(line);
        Command c = createCommand(line);
        if (!c) { fprintf(stderr, "Memoria insuficiente.\n"); break; }
        int exitProgram = runCmdCommand(c, agenda);
        deleteCommand(c);
        if (exitProgram) break;
    }
    saveAgendaToFile(agenda, argv[1]);
    deleteAgenda(agenda);
    return 0;
}
