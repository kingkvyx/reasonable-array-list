/*
    compile and run with:
        gcc example-usage.c; ./a.exe
*/

#define RAL_IMPLEMENTATION
#include "ral.h"

#include <stdio.h>
#include <math.h>
#include <x86intrin.h>

int main(void) {
    Array_List list;
    int value;
    int i;
	unsigned long timer_start;
	unsigned long timer_end;

    list = Ral_init(sizeof (int)); /* { } */
    #define integer_array ((int*)list.items)

    value = 8;
    Ral_append(&list, 3); /* { 8 } */
    value = 9;
    Ral_append(&list, 4); /* { 8, 9 } */

    value = 7;
    Ral_insert(&list, &value, 1); /* { 8, 7, 9 } */
    printf("\n%d %d %d", integer_array[0], integer_array[1], integer_array[2]);

    Ral_remove(&list, 0); /* { 9, 7 } */
    printf("\n%d %d", integer_array[0], integer_array[1]);

    /* reset list */
    list.len = 0;

    timer_start = __rdtsc();
    /* use lots of memory (64 MiB) */
    for (i = 0; i < 10000000; i++) {
        Ral_append(&list, i);
    } /* { 0, 1, 2, 3, 4, 5 ... } */
    timer_end = __rdtsc();
    printf("\ncycles: %lu", timer_end - timer_start);
    printf("\nadditional allocations: %d", list.capacity);
    printf("\npages used: %d", (int)pow(2, list.capacity));

    /* free the list's memory allocations. we're not gonna use this Array_List anymore */
    Ral_deinit(&list);

    printf("\n\n");
    return 0;
}