#ifndef DLIST_h
#define DLIST_h


//Dependencies
#include <stdlib.h>

//struct definitions //internal types

typedef struct DlistElemt_ {

    void *data;
    struct DlistElemt_ *next;
    struct DlistElemt_ *prev;

} DlistElemt;

typedef struct Dlist_ {

    int size;
    void (*destroy)(void *data);
    int (*match)(const void* key1, const void* key2);
    DlistElemt *head;
    DlistElemt *tail;

} Dlist;

//API Interface

void Dlist_init(Dlist *dlist, void (*destroy)(void *data));

void Dlist_destroy(Dlist *list);

int Dlist_ins_next(Dlist *list, DlistElemt *element, const void* data);        //insert after given element, NULL = insert at head

int Dlist_ins_prev(Dlist *list, DlistElemt *element, const void* data);        //insert before given element, NULL = insert at tail

int Dlist_remove(Dlist *list, DlistElemt *element, void **removed_data);     //remove element

// Macros

#define Dlist_size(list) ((list)->size) 

#define Dlist_head(list) ((list)->head)

#define Dlist_is_head(list, elment) ((list)->head == (elment) ? 1 : 0)

#define Dlist_tail(list) ((list)->tail)

#define Dlist_is_tail(list, element) ((list)->tail == (element) ? 1 : 0)

#define Dlist_data(element) ((element)->data)

#define Dlist_next(element) ((element)->next)

#define Dlist_prev(element) ((element)->prev)

#endif