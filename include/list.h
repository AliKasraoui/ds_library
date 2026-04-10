#ifndef LIST_H // guard start
#define LIST_H

#include <stdlib.h> // dependencies

// struct definitions // internal types

typedef struct ListElemt_ {

    void                *data;
    struct ListElemt_   *next;

} ListElemt;

typedef struct List_ {

    int                 size;

    int                 (*match)(const void *key1, const void *key2);
    void                (*destroy)(void *data);

    ListElemt           *head;
    ListElemt           *tail;

} List;

// API

void list_init(List *list, void (*destroy)(void *data));

void list_destroy(List *list);

int list_ins_next(List *list, ListElemt *element, const void *data);

int list_rem_next(List *list, ListElemt *element, void **removed_data);

// macros

#define list_size(list) ((list)->size)

#define list_head(list) ((list)->head)

#define list_tail(list) ((list)->tail)

#define list_is_head(list, element) ((element) == (list)->head ? 1 : 0)

#define list_is_tail(list,element) ((element)-> next == NULL ? 1 : 0)

#define list_data(elment) ((element)->data)

#define list_next(element) ((element)->next)

#endif  // guard end 