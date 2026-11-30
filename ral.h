 /*
        things to consider (for the developer)
    github.com/nothings/stb/blob/master/docs/stb_howto.txt.
    it would probably be more performant to pass the Array_List to functions by value.
    callbacks for when reallocations need to happen, in case the user's pointers would
    be invalidated.
    consider renaming to RDA (Reasonable Dynamic Array)
        i like array list because there are other kinds of lists as well, and it makes
        sense to associate them: you could use a *linked* list OR an *array* list.
        "dynamic array" is more commonly said. it's not wrong, but you don't intuit
        that linked list is an alternative.
    consider renaming Ral_init to Ral_create.
    consider renaming Array_List.items to .array or .ptr.
    should Ral_init take a pointer to the list instead of returning a value, to be
    more inline with the other functions?

        things to consider for a less simple arraylist lib
    multithread-ready!
    don't check capacity every time
    how to use custom allocators
    don't start with a page already allocated
    make functions work with normal arrays / any array, not just managed ones?
    make something that will automatically append/insert without branching the maximum number of times before using a branch
 */

#ifndef ARRAY_LIST_H_
#define ARRAY_LIST_H_

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void* items;
    uint32_t len;
    uint16_t type_size;
    uint8_t capacity; /* the log2 of the number of allocated pages */
} Array_List;

extern const uint32_t ral__page_size;

Array_List Ral_init(uint16_t type_size);
void Ral_deinit(Array_List* p_list);
void Ral_append(Array_List* p_list, void* value);
void Ral_insert(Array_List* p_list, void* value, uint32_t index);
void Ral_remove(Array_List* p_list, uint32_t index);
void Ral_remove_retain_order(Array_List* p_list, uint32_t index);

#ifdef RAL_IMPLEMENTATION

const uint32_t ral__page_size = 4096;

/*
    create list
*/
Array_List Ral_init(uint16_t type_size) {
    Array_List list;
    list.items = malloc(ral__page_size);
    list.len = 0;
    list.capacity = 0;
    list.type_size = type_size;

    return list;
}

/*
    free a list's memory allocations
    do not use that list afterwards unless you use Ral_init first
*/
void Ral_deinit(Array_List* p_list) {
    free(p_list->items);

    /* do stuff to prevent you from accidentally trying
    to use an arraylist after it's been deinitialized */
    memset(p_list, 0, 16);
}

void Ral__grow_if_full(Array_List* p_list) {
    Array_List list = *p_list;
    if (list.len * list.type_size == ral__page_size << list.capacity) {
        void* new_memory = malloc(ral__page_size << (list.capacity + 1));
        memcpy(new_memory, list.items, ral__page_size << list.capacity);
        free(list.items);
        p_list->items = new_memory;
        p_list->capacity++;
    }
}

/*
    adds an element to the list.
    O(1)
*/
void Ral_append(Array_List* p_list, void* value) {
    uint16_t type_size;
    uint8_t* new_index;
    type_size = p_list->type_size;

    Ral__grow_if_full(p_list);

    new_index = (uint8_t*)p_list->items + type_size * p_list->len;
    memcpy(new_index, value, type_size);

    p_list->len ++;
}

/*
    adds an element into the list at the given index after moving succeeding elements forward
    O(n)
*/
void Ral_insert(Array_List* p_list, void* value, uint32_t index) {
    uint16_t type_size = p_list->type_size;
    uint8_t *insertion_point;

    Ral__grow_if_full(p_list);

    insertion_point = (uint8_t*)p_list->items + type_size * index;
    memmove(insertion_point + type_size, insertion_point, type_size * (p_list->len - index));
    memcpy(insertion_point, value, type_size);

    p_list->len--;
}

/*
    removes an element from the list.
    does not retain order.
    O(1)
*/
void Ral_remove(Array_List* p_list, uint32_t index) {
    uint16_t type_size = p_list->type_size;
    uint8_t* element_to_remove = (uint8_t*)p_list->items + type_size * index;
    uint16_t new_len = p_list->len - 1;

    uint8_t *last_element = (uint8_t*)p_list->items + type_size * new_len;
    memcpy(element_to_remove, last_element, type_size);

    p_list->len = new_len;
}

/*
    removes an element from the list.
    retains order.
    O(n)
*/
void Ral_remove_retain_order(Array_List* p_list, uint32_t index) {
    uint16_t type_size = p_list->type_size;
    uint8_t *element_to_remove = (uint8_t *)p_list->items + type_size * index;
    uint16_t new_len = p_list->len - 1;

    memmove(element_to_remove, element_to_remove + type_size, type_size * (new_len - index));

    p_list->len = new_len;
}

//void functionA(void) {
//    thingWithChecking();
//}
//
//void functionB(void) {
//    thingWithoutChecking();
//}
//
//void x(void) {
//    int i;
//    for (i = 0; i < 100; i++) {
//        int remaining_capacity = ((ral__page_size << list->capacity) / list->type_size) - list->len;
//        int j;
//        if (remaining_capacity == 0) {
//            function_pointer_a();
//        } else {
//            for (j = 0; j < remaining_capacity; j++) {
//                function_pointer_b();
//            }
//        }
//    }
//}

#endif /* RAL_IMPLEMENTATION */

#endif /* ARRAY_LIST_H_ */