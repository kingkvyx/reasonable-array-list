/*
    compile and run with
    `gcc example-usage.c -o "example-program"; ./example-program`
*/

#define RAL_IMPLEMENTATION
#include "array-list.h"
#include <stdio.h>
#include <math.h>

int main(void) {
    ArrayList list;
    int value;
    int i;

    list = Ral_init(sizeof (int)); /* { } */

    value = 9;
    Ral_append(&list, &value); /* { 9 } */
    Ral_append(&list, &value); /* { 9, 9 } */

    value = 7;
    Ral_insert(&list, &value, 1); /* { 9, 7, 9 } */

    #define integers ((int*)list.items)
    printf("\n%d %d %d", integers[0], integers[1], integers[2]);

    Ral_remove(&list, 0); /* { } */

    /* reset list */
    list.len = 0;

    /* use lots of memory (64 MiB) */
    for (i = 0; i < 10000000; i++) {
        Ral_append(&list, &i);
    } /* { 0, 1, 2, 3, 4, 5 ... } */
    printf("\nadditional allocations: %d", list.capacity);
    printf("\npages used: %d", (int)pow(2, list.capacity));

    /* free the list's memory allocations. we're not gonna use this ArrayList anymore */
    Ral_deinit(&list);

    return 0;
}