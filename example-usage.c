/*
    compile and run with
    `gcc example-usage.c array-list.c -o "example-program"; ./example-program`
*/

#include "array-list.h"
#include "stdio.h"

int main(void) {
    ArrayList list;
    int value;
    int i;

    list = Array_list_init(sizeof (int)); /* { } */

    value = 9;
    Array_list_append(&list, &value); /* { 9 } */
    Array_list_append(&list, &value); /* { 9, 9 } */

    value = 7;
    Array_list_insert(&list, &value, 1); /* { 9, 7, 9 } */

    #define integers ((int*)list.items)
    printf("%d %d %d\n", integers[0], integers[1], integers[2]);

    Array_list_remove(&list, 0); /* { } */

    /* reset list */
    list.len = 0;

    /* use lots of memory (64 MiB) */
    for (i = 0; i < 10000000; i++) {
        Array_list_append(&list, &i);
    } /* { 0, 1, 2, 3, 4, 5 ... } */
    printf("additional allocations: %d\n", list.capacity);

    /* free memory allocations. we're not gonna use this ArrayList anymore */
    Array_list_deinit(&list);

    return 0;
}