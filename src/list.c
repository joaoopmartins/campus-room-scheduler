#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "list.h"
#include "event.h"

struct list {
	Item item;
	link next;
};

link newNode(Item item, link l) {
	link no;

	no = (link)malloc(sizeof(struct list));
	no->item = item;
	no->next = l;

	return no;
}

void freeNode(link l) {
	free(l);
}

link next(link l) {
	return l->next;
}

Item item(link l) {
	return l->item;
}

void setNext(link l, link next) {
	l->next = next;
}

void insertNext(link x, link t) {
	t->next = x->next;
	x->next = t;
}

link deleteNext(link x) {
	link t = x->next;
	x->next = t->next;
	t->next = NULL;
	return t;
}

link insertBegin(link list, Item item) {
	return newNode(item, list);
}

link insertEnd(link list, Item item) {
	link t = newNode(item, NULL);
	link aux;

	if (list == NULL) return t;

	for (aux = list; aux->next != NULL; aux = aux->next);

	insertNext(aux, t);

	return list;
}

link deleteBegin(link list) {
	link t = list->next;
	freeNode(list);
	return t;
}

Item getItemBegin(link list) {
	return list->item;
}