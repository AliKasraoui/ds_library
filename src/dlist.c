// implementation

#include "dlist.h"
#include <stdlib.h>
#include <string.h>

void Dlist_init(Dlist *list, void (*destroy)(void *data)) {

    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    list->destroy = destroy;

    return;
}

void Dlist_destroy(Dlist *list) {

    if (list->size == 0) return;

    void *removed_data;

    while ( (list->size > 0) && (Dlist_remove(list, list->head, &removed_data) == 0)) {

        list->destroy(removed_data);

    }

    memset(list, 0, sizeof(Dlist));

    return;

}

int Dlist_ins_next(Dlist *list, DlistElemt *element, const void *data) {

    DlistElemt *new_node;
    if ((new_node = (DlistElemt *)malloc(sizeof(DlistElemt))) == NULL) return -1; //malloc failure check
    new_node->data = (void *)data;

    if (element == NULL) {                  //insertion at head

        new_node->next = list->head;
        new_node->prev = NULL;

        if (Dlist_size(list) == 0) {         //insertion with emtpy list

            list->head = new_node;
            list->tail = new_node;
            
        }

        else {
            
            list->head->prev = new_node;
            list->head = new_node;
        
        }

    }


    else {                                  //insertion at non-head element

        new_node->next = element->next;
        new_node->prev = element;

        if(element->next == NULL) {         //insertion at tail               

            element->next = new_node;
            list->tail = new_node;

        }

        else {

            element->next->prev = new_node;
            element->next = new_node;
        
        }
    }

    list->size++;
    return 0;

}

int Dlist_ins_prev(Dlist *list, DlistElemt *element, const void *data) {

    DlistElemt *new_node;
    if ((new_node = (DlistElemt *)malloc(sizeof(DlistElemt))) == NULL) return -1; //malloc failure check
    new_node->data = (void *)data;

    if (element == NULL) {                              //insert at tail

        new_node->next = NULL;
        new_node->prev = list->tail;

        switch (Dlist_size(list)) {

            case 0:                                     // insertion with emtpy list
                list->head = new_node;
                break;

            default:
                list->tail->next = new_node;
                break; 

        }

        list->tail = new_node;

    }
    else {                                            //insertion at non-tail element

        new_node->prev = element->prev;
        new_node->next = element;

        if (element == list->head) {                  //insertion at head

            element->prev = new_node;
            list->head= new_node;
    
        }
        else {

            element->prev->next = new_node;
            element->prev = new_node;

        }

    }
    list->size++;
    return 0;

}

int Dlist_remove(Dlist *list, DlistElemt *element, void **removed_data) {

    if (Dlist_size(list) == 0) return -1;      //empty list case            
    
    if (element == NULL)                       //precaution against undef behaviour
        return -1;
    
    else {

        *removed_data = element->data;          // data backup

        if ((Dlist_size(list)) == 1) {           //removal of lists only element

            list->head = NULL;
            list->tail = NULL;

        } 

        else if (element == list->head) {                //removal of head

            element->next->prev = NULL;
            list->head = element->next;

        }
        
        else if (element == list->tail) {           //removal of tail

            element->prev->next = NULL;
            list->tail = element->prev;

        }

        else {                                      //removal of a non-tail and non head element

            element->prev->next = element->next;
            element->next->prev = element->prev;

        }

        list->size--;
        free(element);
        return 0;
        
    }

}