//implementation

#include "list.h"

void list_init(List *list, void (*destroy)(void *data)) {

    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    list->destroy = destroy;
  
    return;

}

void list_destroy(List *list) {

    void *removed_data;
    while (list->size != 0 && list_rem_next(list, NULL, (void **)&removed_data) == 0) {
        
        if (list->destroy != NULL) list->destroy(removed_data);
    
    }

    return;

}

int list_ins_next(List *list, ListElemt *element, const void *data) {

    ListElemt *new_node = (ListElemt *) malloc(sizeof(ListElemt));
    
    if (new_node == NULL) return -1; // malloc failure check 

    new_node->data = data;

    if (element == NULL) {

        new_node->next = list->head;
        list->head = new_node;

        if (list->size == 0) list->tail = new_node; // edge case list is empty

        list->size++;

        return 0;
    
    }
    else {

        new_node->next = element->next;
        element->next = new_node;
        list->size++;

        if (element == list->tail) list->tail = new_node; // when inserting at the end

        return 0; 
    }

    return -1;

}



int list_rem_next(List *list, ListElemt *element, void **removed_data) {

    ListElemt *old_node;
    if (list->size == 0) return -1;

    if (element == NULL) {

        *removed_data = list->head->data;
        old_node = list->head;
        list->head = list->head->next; 
        free(old_node);
        list->size--;
        return 0;

    }
    else if (element->next == list->tail) {

        *removed_data = list->tail->data;
        old_node = list->tail;
        list->tail = element;
        element->next = NULL;
        free(old_node);
        list->size--;
        return 0;

    }
    else {

        *removed_data = element->next->data;
        old_node = element->next;
        element->next = old_node->next;
        free(old_node);
        list->size--;
        return 0;

    }

    return -1;

}
