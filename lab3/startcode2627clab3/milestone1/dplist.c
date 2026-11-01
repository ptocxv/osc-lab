

    #include <stdlib.h>
    #include <stdio.h>
    #include <assert.h>
    #include "dplist.h"




    /*
    * The real definition of struct list / struct node
    */

    struct dplist_node {
        dplist_node_t *prev, *next;
        void *element;
    };

    struct dplist {
        dplist_node_t *head;

        void *(*element_copy)(void *src_element);

        void (*element_free)(void **element);

        int (*element_compare)(void *x, void *y);
    };


    dplist_t *dpl_create(// callback functions
            void *(*element_copy)(void *src_element),
            void (*element_free)(void **element),
            int (*element_compare)(void *x, void *y)
    ) {
        dplist_t *list;
        list = malloc(sizeof(struct dplist));
        list->head = NULL;
        list->element_copy = element_copy;
        list->element_free = element_free;
        list->element_compare = element_compare;
        return list;
    }

    void dpl_free(dplist_t **list, bool free_element) {

        //TODO: add your code here

        if(free_element == 0){
            if(*list == NULL) return;
            if((*list)->head == NULL){
                free(*list);
                *list = NULL;
                return;
            };

            dplist_node_t *node_curr = (*list)->head;

            while(node_curr != NULL){
                dplist_node_t *node_next = node_curr->next;
                free(node_curr);
                node_curr = node_next;
            }
            free(*list);
            *list = NULL;
        }else{
            if(*list == NULL) return;
            if((*list)->head == NULL){
                free(*list);
                *list = NULL;
                return;
            };

            dplist_node_t *node_curr = (*list)->head;

            while(node_curr != NULL){
                dplist_node_t *node_next = node_curr->next;
                (*list)->element_free(&node_curr->element);
                free(node_curr);
                node_curr = node_next;
            }
            free(*list);
            *list = NULL;
        }

    }

    dplist_t *dpl_insert_at_index(dplist_t *list, void *element, int index, bool insert_copy) {

        //TODO: add your code here

        dplist_node_t *ref_at_index, *list_node;
        if (list == NULL) return NULL;

        list_node = malloc(sizeof(dplist_node_t));

        if(insert_copy == 0) list_node->element = element;
        else list_node->element = list->element_copy(element);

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

    dplist_t *dpl_remove_at_index(dplist_t *list, int index, bool free_element) {

        //TODO: add your code here

        if(list == NULL) return NULL;
        if(list->head == NULL) return list;
        if(dpl_size(list) == 1){
            dplist_node_t *node_tmp = list->head;
            if(free_element == 1) list->element_free(&node_tmp->element);
            free(node_tmp);
            list->head = NULL;
            return list;
        };

        int ref_index = index;
        if(index >= dpl_size(list)) ref_index = dpl_size(list) - 1;
        if(index < 0) ref_index = 0;

        dplist_node_t *ref_at_index = dpl_get_reference_at_index(list, ref_index);

        if(ref_index == 0){
            ref_at_index->next->prev = ref_at_index->prev;
            list->head = ref_at_index->next;
            if(free_element == 1) list->element_free(&ref_at_index->element);
            free(ref_at_index);
            return list;
        }else if(ref_index == dpl_size(list) - 1){
            ref_at_index->prev->next = ref_at_index->next;
            if(free_element == 1) list->element_free(&ref_at_index->element);
            free(ref_at_index);
            return list;
        }else{
            ref_at_index->next->prev = ref_at_index->prev;
            ref_at_index->prev->next = ref_at_index->next;
            if(free_element == 1) list->element_free(&ref_at_index->element);
            free(ref_at_index);
            return list;
        }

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

    }

    void *dpl_get_element_at_index(dplist_t *list, int index) {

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

    int dpl_get_index_of_element(dplist_t *list, void *element) {

        //TODO: add your code here

        if(list == NULL) return -1;
        if(list->head == NULL) return -1;

        dplist_node_t *node_curr = list->head;
        int id_curr = 0;

        while(id_curr < dpl_size(list)){
            if(list->element_compare(element, node_curr->element) == 0) return id_curr;
            else{
                node_curr = node_curr->next;
                id_curr++;
            }
        }

        return -1;

    }

    dplist_node_t *dpl_get_reference_at_index(dplist_t *list, int index) {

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

    }

    void *dpl_get_element_at_reference(dplist_t *list, dplist_node_t *reference) {

        //TODO: add your code here
        
        if(list == NULL) return NULL;
        if(list->head == NULL) return NULL;
        if(reference == NULL) return NULL;

        dplist_node_t *node_curr = list->head;

        while(node_curr->next != NULL){
            if(node_curr == reference) return node_curr->element;
            node_curr = node_curr->next;
        }

        return NULL;

    }


