#ifndef CLIST_h
#define CLIST_h

// Dependencies
#include <stdlib.h>
#include <string.h>

//structs definitions //internal types

typedef struct ClistElem_ {

    void *data;
    struct ClistElem_ *next;

} ClistElem;

typedef struct Clist_ {

    int size;
    ClistElem *head;                                           // head does not imply boundaries, it is just an entry point to the list
    void (*destroy)(void *data);
    int (*match)(const void* key1, const void* key2);

} Clist;

// Interface 

void Clist_init(Clist *list, void (*destroy)(void *data));

void Clist_destroy(Clist *list);

int Clist_ins_next(Clist *list, ClistElem *element, const void *data);

int Clist_rem_next(Clist *list, ClistElem *element, void **removed_data);

// Macros

#define Clist_size(list) ((list)->size)

#define Clist_head(list) ((list)->head)

#define Clist_is_head(list, element) ((list)->head == (element) ? 1 : 0)

#define Clist_data(element) ((element)->data)

#define Clist_next(element) ((element)->next)









#endif
