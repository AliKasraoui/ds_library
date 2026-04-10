#include "clist.h"
#include <stdlib.h>
#include <string.h>

void Clist_init(Clist *list, void (*destroy)(void *data)) {

    list->size = 0;
    list->head = NULL;
    list->destroy = destroy;

    return;

}

void Clist_destroy(Clist *list) {

    void *removed_data;

    while (((Clist_rem_next(list, list->head, &removed_data)) == 0) && (list->size > 0)) {

        list->destroy(removed_data);

    }

    memset((void *)list, 0, sizeof(Clist));

    return;

}

int Clist_ins_next(Clist *list, ClistElem *element, const void *data) {

    if (list->size > 0 && element == NULL) return -1;

    ClistElem *new_node;
    
    if ((new_node = (ClistElem *)malloc(sizeof(ClistElem))) == NULL) return -1;

    new_node->data = (void *)data;

    if (list->size == 0) {

        new_node->next = new_node;
        list->head = new_node;

    }
    else {
        
        new_node->next = element->next;
        element->next = new_node;

    }
    list->size++;

    return 0;
    
}

int Clist_rem_next(Clist *list, ClistElem *element, void **removed_data) {

    if (list->size == 0 || element == NULL) return -1;

    ClistElem *old_node = element->next;
    *removed_data = old_node->data;

    if (element->next == list->head) list->head = old_node->next;

    element->next= old_node->next;
    free(old_node);
    list->size--;

    return 0;
    
}


