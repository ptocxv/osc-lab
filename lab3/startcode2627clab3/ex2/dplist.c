/**
 * \author Jeroen Van Aken, Bert Lagaisse, Ludo Bruynseels
 */

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include "dplist.h"



/*
 * The real definition of struct list / struct node
 */
struct dplist_node {
    dplist_node_t *prev, *next;
    element_t element;
};

struct dplist {
    dplist_node_t *head;
    // more fields will be added later
};

dplist_t *dpl_create() {
    dplist_t *list;
    list = malloc(sizeof(struct dplist));
    list->head = NULL;
  return list;
}

void dpl_free(dplist_t **list) {

    //TODO: add your code here
    //Do extensive testing with valgrind. 
    
    if(*list == NULL) return;
    if((*list)->head == NULL){
        free((*list)->head);
        return;
    };

    dplist_node_t *node_curr = (*list)->head;

    while(node_curr != NULL){
        dplist_node_t *node_next = node_curr->next;
        free(node_curr);
        node_curr = node_next;
    }
    free(*list);
}

/* Important note: to implement any list manipulation operator (insert, append, delete, sort, ...), always be aware of the following cases:
 * 1. empty list ==> avoid errors
 * 2. do operation at the start of the list ==> typically requires some special pointer manipulation
 * 3. do operation at the end of the list ==> typically requires some special pointer manipulation
 * 4. do operation in the middle of the list ==> default case with default pointer manipulation
 * ALWAYS check that you implementation works correctly in all these cases (check this on paper with list representation drawings!)
 **/


dplist_t *dpl_insert_at_index(dplist_t *list, element_t element, int index) {
    dplist_node_t *ref_at_index, *list_node;
    if (list == NULL) return NULL;

    list_node = malloc(sizeof(dplist_node_t));

    list_node->element = element;
    // pointer drawing breakpoint
    if (list->head == NULL) { // covers case 1
        list_node->prev = NULL;
        list_node->next = NULL;
        list->head = list_node;
        // pointer drawing breakpoint
    } else if (index <= 0) { // covers case 2
        list_node->prev = NULL;
        list_node->next = list->head;
        list->head->prev = list_node;
        list->head = list_node;
        // pointer drawing breakpoint
    } else {
        ref_at_index = dpl_get_reference_at_index(list, index);
        assert(ref_at_index != NULL);
        // pointer drawing breakpoint
        if (index < dpl_size(list)) { // covers case 4
            list_node->prev = ref_at_index->prev;
            list_node->next = ref_at_index;
            ref_at_index->prev->next = list_node;
            ref_at_index->prev = list_node;
            // pointer drawing breakpoint
        } else { // covers case 3
            assert(ref_at_index->next == NULL);
            list_node->next = NULL;
            list_node->prev = ref_at_index;
            ref_at_index->next = list_node;
            // pointer drawing breakpoint
        }
    }
    return list;
}

dplist_t *dpl_remove_at_index(dplist_t *list, int index) {

    //TODO: add your code here

    if(list == NULL) return NULL;
    if(list->head == NULL) return list;
    if(dpl_size(list) == 1){
        list->head = NULL;
        return list;
    };

    int ref_index = index;
    if(index >= dpl_size(list)) ref_index = dpl_size(list) - 1;
    if(index < 0) ref_index = 0;

    dplist_node_t *ref_at_index = dpl_get_reference_at_index(list, ref_index);

    if(ref_index == 0){
        ref_at_index->next->prev = ref_at_index->prev;
    }else if(ref_index == dpl_size(list) - 1){
        ref_at_index->prev->next = ref_at_index->next;
    }else{
        ref_at_index->next->prev = ref_at_index->prev;
        ref_at_index->prev->next = ref_at_index->next;
    }
    
    return NULL;
}

int dpl_size(dplist_t *list) {

    //TODO: add your code here

    if(list == NULL) return -1;
    if(list->head == NULL) return 0;

    dplist_node_t *node_curr = list->head;
    int id_curr = 0;

    while(node_curr->next != NULL){
        node_curr = node_curr->next;
        id_curr++;
    }

    return id_curr + 1;

    return -1;
}

dplist_node_t *dpl_get_reference_at_index(dplist_t *list, int index) {
    //int count = 0 ;
    dplist_node_t *dummy = NULL;
    
    //TODO: add your code here

    if(list == NULL) return NULL;
    if(list->head == NULL) return NULL;

    int ref_index = index;
    if(index >= dpl_size(list)) ref_index = dpl_size(list) - 1;
    if(index < 0) ref_index = 0;

    dplist_node_t *node_curr = list->head;
    int id_curr = 0;

    while(id_curr < ref_index){
        node_curr = node_curr->next;
        id_curr++;
    }

    return node_curr;

    return dummy;
}

element_t dpl_get_element_at_index(dplist_t *list, int index) {

    //TODO: add your code here

    if(list == NULL) return NULL;
    if(list->head == NULL) return NULL;

    int ref_index = index;
    if(index >= dpl_size(list)) ref_index = dpl_size(list) - 1;
    if(index < 0) ref_index = 0;

    dplist_node_t *node_curr = list->head;
    int id_curr = 0;

    while(id_curr < ref_index){
        node_curr = node_curr->next;
        id_curr++;
    }

    return node_curr->element;

    return NULL;
}

int dpl_get_index_of_element(dplist_t *list, element_t element) {

    //TODO: add your code here

    if(list == NULL) return -1;
    if(list->head == NULL) return -1;

    dplist_node_t *node_curr = list->head;
    int id_curr = 0;

    while(id_curr < dpl_size(list)){
        if(strcmp(node_curr->element, element) == 0) return id_curr;
        else{
            node_curr = node_curr->next;
            id_curr++;
        }
    }

    return -1;
}



