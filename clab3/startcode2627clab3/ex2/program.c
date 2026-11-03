#define _GNU_SOURCE
/**
 * \author Bert Lagaisse
 *
 * main method that executes some test functions (without check framework)
 */

#include <stdio.h>
#include "dplist.h"

void ck_assert_msg(bool result, char * msg){
    if(!result) printf("%s\n", msg);
}
int main(void)
{
    dplist_t *numbers = NULL;
    numbers = dpl_create();

    ck_assert_msg(numbers != NULL, "numbers = NULL, List not created");
    ck_assert_msg(dpl_size(numbers) == 0, "Numbers may not contain elements.");

    dpl_insert_at_index(numbers, "hello0", 0);
    ck_assert_msg(dpl_size(numbers) == 1, "Numbers must contain 1 element.");


    dpl_insert_at_index(numbers, "hello1", -1);
    ck_assert_msg(dpl_size(numbers) == 2, "Numbers must contain 2 elements.");

    char insert_str[100] = "hello2";
    //char* insert_str = "hello2";
    dpl_insert_at_index(numbers, insert_str, 100);
    ck_assert_msg(dpl_size(numbers) == 3, "Numbers must contain 3 elements.");

    char test_str[100] = "hello2";
    //char* test_str = "hello2";
    //ck_assert_msg(dpl_get_element_at_index(numbers, 2) == test_str, "The string is wrong");
    ck_assert_msg(strcmp(dpl_get_element_at_index(numbers, 2), test_str) == 0, "The string is wrong");

    dpl_free(&numbers);

    printf("All Exercise 2 tests passed.\n");

    return 0;
}