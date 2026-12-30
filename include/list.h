#ifndef LIST_H
#define LIST_H
#include "event.h"

typedef struct list* link;
typedef Event Item;

link newNode(Item item, link l);
void freeNode(link l);
link next(link l);
Item item(link l);

void setNext(link l, link next);

void insertNext(link x, link t);
link deleteNext(link x);
link insertBegin(link list, Item item);
link insertEnd(link list, Item item);
link deleteBegin(link list);
Item getItemBegin(link list);

#endif