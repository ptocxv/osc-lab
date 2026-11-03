#define _GNU_SOURCE



#include "dplist.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

typedef struct {
    int id;
    char* name;
} my_element_t;

void* element_copy(void * element);
void element_free(void ** element);
int element_compare(void * x, void * y);

void * element_copy(void * element) {
    my_element_t* copy = malloc(sizeof (my_element_t));
    char* new_name;
    asprintf(&new_name,"%s",((my_element_t*)element)->name); //asprintf requires _GNU_SOURCE
    assert(copy != NULL);
    copy->id = ((my_element_t*)element)->id;
    copy->name = new_name;
    return (void *) copy;
}

void element_free(void ** element) {
    free((((my_element_t*)*element))->name);
    free(*element);
    *element = NULL;
}

int element_compare(void * x, void * y) {
    return ((((my_element_t*)x)->id < ((my_element_t*)y)->id) ? -1 : (((my_element_t*)x)->id == ((my_element_t*)y)->id) ? 0 : 1);
}

void ck_assert_msg(bool result, char * msg){
    if(!result) printf("%s\n", msg);
}

void yourtest1()
    {
        // Test free NULL, don't use callback
        dplist_t *list = NULL;
        dpl_free(&list, false);
        ck_assert_msg(list == NULL, "Failure: 1 expected result to be NULL");

        // Test free NULL, use callback
        list = NULL;
        dpl_free(&list, true);
        ck_assert_msg(list == NULL, "Failure 2: expected result to be NULL");

        // Test free empty list, don't use callback
        list = dpl_create(element_copy, element_free, element_compare);
        dpl_free(&list, false);
        ck_assert_msg(list == NULL, "Failure 3: expected result to be NULL");

        // Test free empty list, use callback
        list = dpl_create(element_copy, element_free, element_compare);
        dpl_free(&list, true);
        ck_assert_msg(list == NULL, "Failure 4: expected result to be NULL");

        // TODO : your test scenarios

        // Test size with basic insertions and removals
        list = NULL;
        ck_assert_msg(dpl_size(list) == -1, "Failure 5: expected size to be -1");

        list = dpl_create(element_copy, element_free, element_compare);
        ck_assert_msg(dpl_size(list) == 0, "Failure 6: expected size to be 0");
        
        my_element_t *goat1 = (my_element_t *)malloc(sizeof(my_element_t));
        goat1->id = 1;
        goat1->name = "Cristiano Ronaldo";
        my_element_t *goat2 = (my_element_t *)malloc(sizeof(my_element_t));
        goat2->id = 2;
        goat2->name = "Messi";
        my_element_t *goat3 = (my_element_t *)malloc(sizeof(my_element_t));
        goat3->id = 3;
        goat3->name = "Lukaku";

        list = dpl_insert_at_index(list, goat1, -1, false);
        ck_assert_msg(dpl_size(list) == 1, "Failure 7: expected size to be 1");
        list = dpl_insert_at_index(list, goat2, 999, false);
        ck_assert_msg(dpl_size(list) == 2, "Failure 8: expected size to be 2");
        list = dpl_insert_at_index(list, goat3, 0, false);
        ck_assert_msg(dpl_size(list) == 3, "Failure 9: expected size to be 3");

        list = dpl_remove_at_index(list, 0, false);
        ck_assert_msg(dpl_size(list) == 2, "Failure 10: expected size to be 2");
        list = dpl_remove_at_index(list, 2, false);
        ck_assert_msg(dpl_size(list) == 1, "Failure 11: expected size to be 1");
        list = dpl_remove_at_index(list, 999, false);
        ck_assert_msg(dpl_size(list) == 0, "Failure 12: expected size to be 0");
        list = dpl_remove_at_index(list, 999, false);
        ck_assert_msg(dpl_size(list) == 0, "Failure 13: expected size to be 0");
        
        dpl_free(&list, false);
        free(goat1);
        free(goat2);
        free(goat3);

        printf("mytest1 passed\n");
        }

void yourtest2(){

    // Test getters
    dplist_t *list = NULL;
    list = dpl_create(element_copy, element_free, element_compare);
        
    my_element_t *goat1 = (my_element_t *)malloc(sizeof(my_element_t));
    goat1->id = 1;
    goat1->name = "Cristiano Ronaldo";
    my_element_t *goat2 = (my_element_t *)malloc(sizeof(my_element_t));
    goat2->id = 2;
    goat2->name = "Messi";
    my_element_t *goat3 = (my_element_t *)malloc(sizeof(my_element_t));
    goat3->id = 3;
    goat3->name = "Lukaku";

    list = dpl_insert_at_index(list, goat1, -1, false);
    list = dpl_insert_at_index(list, goat2, 999, false);
    list = dpl_insert_at_index(list, goat3, 0, false);

    // Test 1 - get element at index
    my_element_t *element;
    element = dpl_get_element_at_index(list, -1);
    ck_assert_msg(element == goat3, "Failure 14: expected element to be goat3");
    element = dpl_get_element_at_index(list, 0);
    ck_assert_msg(element == goat3, "Failure 15: expected element to be goat3");
    element = dpl_get_element_at_index(list, 99);
    ck_assert_msg(element == goat2, "Failure 16: expected element to be goat2");
    element = dpl_get_element_at_index(list, 2);
    ck_assert_msg(element == goat2, "Failure 17: expected element to be goat2");
    element = dpl_get_element_at_index(list, 1);
    ck_assert_msg(element == goat1, "Failure 18: expected element to be goat1");

    // Test 2 - get index of element
    int index;
    index = dpl_get_index_of_element(list, goat3);
    ck_assert_msg(index == 0, "Failure 19: expected index to be 0");
    index = dpl_get_index_of_element(list, goat1);
    ck_assert_msg(index == 1, "Failure 20: expected index to be 1");
    index = dpl_get_index_of_element(list, goat2);
    ck_assert_msg(index == 2, "Failure 21: expected index to be 2");

    my_element_t *dummy = (my_element_t *)malloc(sizeof(my_element_t));
    dummy->id = 4;
    dummy->name = "Antony";
    index = dpl_get_index_of_element(list, dummy);
    ck_assert_msg(index == -1, "Failure 22: expected index to be -1");

    my_element_t *dummy2 = (my_element_t *)malloc(sizeof(my_element_t));
    dummy2->id = 1;
    dummy2->name = "CR7";
    index = dpl_get_index_of_element(list, dummy2);
    ck_assert_msg(index == 1, "Failure 23: expected index to be 1");

    // Test 3 - get reference at index and get element at reference
    dplist_node_t *node1;
    dplist_node_t *node2;
    dplist_node_t *node3;
    my_element_t *element1;
    my_element_t *element2;
    my_element_t *element3;

    node1 = dpl_get_reference_at_index(list, -1);
    ck_assert_msg(node1 != NULL, "Failure 24: expected node to be not NULL");
    node2 = dpl_get_reference_at_index(list, 1);
    ck_assert_msg(node2 != NULL, "Failure 25: expected node to be not NULL");
    node3 = dpl_get_reference_at_index(list, 99);
    ck_assert_msg(node3 != NULL, "Failure 26: expected node to be not NULL");

    element1 = dpl_get_element_at_reference(list, node1);
    ck_assert_msg(element1 == goat3, "Failure 27: expected element to be goat3");
    element2 = dpl_get_element_at_reference(list, node2);
    ck_assert_msg(element2 == goat1, "Failure 28: expected element to be goat1");
    element3 = dpl_get_element_at_reference(list, node3);
    ck_assert_msg(element3 == goat2, "Failure 29: expected element to be goat2");

    // Test 4 - Edge cases
    dplist_node_t *dummy_node = NULL;
    ck_assert_msg(dpl_get_element_at_index(NULL, 0) == NULL, "Failure 30: expected element to be NULL");
    ck_assert_msg(dpl_get_index_of_element(NULL, dummy) == -1, "Failure 31: expected index to be -1");
    ck_assert_msg(dpl_get_element_at_reference(NULL, dummy_node) == NULL, "Failure 32: expected element to be NULL");
    ck_assert_msg(dpl_get_element_at_reference(list, NULL) == NULL, "Failure 33: expected element to be NULL");
    ck_assert_msg(dpl_get_reference_at_index(NULL, 0) == NULL, "Failure 34: expected reference to be NULL");

    dplist_t *list_empty = NULL;
    list_empty = dpl_create(element_copy, element_free, element_compare);
    ck_assert_msg(dpl_get_element_at_index(list_empty, 0) == NULL, "Failure 35: expected element to be NULL");
    ck_assert_msg(dpl_get_index_of_element(list_empty, dummy) == -1, "Failure 36: expected index to be -1");
    ck_assert_msg(dpl_get_element_at_reference(list_empty, dummy_node) == NULL, "Failure 37: expected element to be NULL");
    ck_assert_msg(dpl_get_reference_at_index(list_empty, 0) == NULL, "Failure 38: expected reference to be NULL");

    dpl_free(&list, false);
    dpl_free(&list_empty, false);
    free(goat1);
    free(goat2);
    free(goat3);
    free(dummy);
    free(dummy2);

    printf("mytest2 passed\n");

}

void yourtest3(){

    // Test special insertions and removals (list containing both normal and deep-copy insertions)
    dplist_t *list = NULL;
    list = dpl_create(element_copy, element_free, element_compare);
        
    my_element_t *goat1 = (my_element_t *)malloc(sizeof(my_element_t));
    goat1->id = 1;
    goat1->name = "Cristiano Ronaldo";
    my_element_t *goat2 = (my_element_t *)malloc(sizeof(my_element_t));
    goat2->id = 2;
    goat2->name = "Messi";
    my_element_t *goat3 = (my_element_t *)malloc(sizeof(my_element_t));
    goat3->id = 3;
    goat3->name = "Lukaku";

    list = dpl_insert_at_index(list, goat1, 0, false);
    ck_assert_msg(dpl_get_element_at_index(list, 0) == goat1, "Failure 39: expected insertion to store original pointer");
    list = dpl_insert_at_index(list, goat2, 0, true);
    ck_assert_msg(dpl_get_element_at_index(list, 0) != goat2, "Failure 40: expected insertion not to store original pointer");
    ck_assert_msg(element_compare(dpl_get_element_at_index(list, 0), goat2) == 0, "Failure 41: expected insertion to store original content");
    list = dpl_insert_at_index(list, goat3, 1, false);

    list = dpl_remove_at_index(list, 100, false);
    ck_assert_msg(goat2->id == 2, "Failure 42: expected element to remain accessible");
    list = dpl_remove_at_index(list, -999, true);
    ck_assert_msg(dpl_size(list) == 1, "Failure 43: expected size to be 1");

    dpl_free(&list, false);
    free(goat1);
    free(goat2);
    free(goat3);

    printf("mytest3 passed\n");
}

void yourtest4(){
    // Test list with all deep-copy insertions
    dplist_t *list = NULL;
    list = dpl_create(element_copy, element_free, element_compare);
        
    my_element_t *goat1 = (my_element_t *)malloc(sizeof(my_element_t));
    goat1->id = 1;
    goat1->name = "Cristiano Ronaldo";
    my_element_t *goat2 = (my_element_t *)malloc(sizeof(my_element_t));
    goat2->id = 2;
    goat2->name = "Messi";
    my_element_t *goat3 = (my_element_t *)malloc(sizeof(my_element_t));
    goat3->id = 3;
    goat3->name = "Lukaku";

    list = dpl_insert_at_index(list, goat1, 0, true);
    list = dpl_insert_at_index(list, goat2, 0, true);
    list = dpl_insert_at_index(list, goat3, 1, true);

    list = dpl_remove_at_index(list, 100, true);
    list = dpl_remove_at_index(list, -999, true);
    ck_assert_msg(dpl_size(list) == 1, "Failure 44: expected size to be 1");
    
    dpl_free(&list, true);
    free(goat1);
    free(goat2);
    free(goat3);

    printf("mytest4 passed\n");
}



int main(void) {

    yourtest1();
    yourtest2();
    yourtest3();
    yourtest4();

    return 0;
}
