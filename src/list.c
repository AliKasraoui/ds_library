//implementation

#include "list.h"
#include <stdlib.h>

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

    memset(list, 0, sizeof(List));       // clearing strucute

    return;

}
/*The List struct take ownership of the data, caller must avoid freeing *data after calling function to avoid dangling pointer */

int list_ins_next(List *list, ListElemt * element, const void *data) {

    ListElemt *new_node = (ListElemt *)malloc(sizeof(ListElemt));
    if (new_node == NULL) return -1;  //malloc fail check

    new_node->data = (void *)data;  //ownership acquired

    if (element == NULL) {          // insertion at head case

        new_node->next = list->head;
        list->head = new_node;                             
        if (list_size(list) == 0) list->tail = new_node;   // update list twice in case list is empty
    }

    else {

        if (element->next == NULL) list->tail =new_node;  
        new_node->next = element->next;
        element->next=new_node;

    }
    list_size(list)++;
    return 0;

}



/* element must be a valid node belonging to list 
removed_data is a double pointer that dereferences to a backup to the data pointer of the removed element */

int list_rem_next(List *list, ListElemt *element, void **removed_data ) {

    if (list->size == 0) return -1;  //treating edge case: empty list

    // initializing temporary pointer to old_node on stack 

    ListElemt *old_node;

    if (element == NULL) {   // treating edge case: head removal

        old_node = list->head;
        list->head = old_node->next;
        if (list->head == NULL) list->tail = NULL; // treating double case head removal and list->size == 1
        *removed_data = old_node->data;  
    
    }
    else {

        if (element->next == NULL) return -1; // edge case: given element is tail

        old_node = element->next;
        element->next = old_node->next;
        *removed_data = old_node->data;

        if( element->next == NULL) list->tail = element; //updating list when removing tail

    }

    //free the node and update size

    free(old_node);
    list->size--;

    return 0;
