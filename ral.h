 /*
    ===============
    DEVELOPER NOTES
    ===============

    things to consider
    ------------------
    what if you insert into a place past len?
    variatic functions don't know that 9 is an f32 instead of an s32
    what can we do if we grow the array when >= capacity instead of == capacity?
    #ifdef __OPTIMIZE__
    adding error handling for when realloc() returns 0.
    ensure_capacity function
        point being you can start indexing into the array immediately.
        question is, what do we do about len? increase it? leave it?
            there may be times we'd want to have high capacity but leave len the same for performance reasons.
    variatic insert function
    github.com/nothings/stb/blob/master/docs/stb_howto.txt.
    it would probably be more performant to pass the Array_List to functions by value.
    callbacks for when reallocations need to happen, in case the user's pointers would
    be invalidated.
    consider renaming to RDA (Reasonable Dynamic Array)
        i like array list because there are other kinds of lists as well, and it makes
        sense to associate them: you could use a *linked* list OR an *array* list.
        "dynamic array" is more commonly said. it's not wrong, but you don't intuit
        that linked list is an alternative.
    consider renaming Ral_init
    should Ral_init take a pointer to the list instead of returning a value, to be
    more inline with the other functions?
    consider renaming Array_List.array to .memory or .ptr.

    things to consider for a less simple arraylist lib
    --------------------------------------------------
    multithread-ready!
    don't check capacity every time
    how to use custom allocators
    don't start with a page already allocated
    make functions work with normal arrays / any array, not just managed ones?
    make something that will automatically append/insert without branching the maximum number of times before using a branch
 */

#ifndef RAL_H_
#define RAL_H_

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

typedef struct {
    void* array;
    uint32_t len;
    uint16_t type_size;
    uint8_t capacity; /* the log2 of the number of allocated pages */
} Array_List;

Array_List Ral_init(uint16_t type_size);
void Ral_deinit(Array_List* p_list);
void Ral_append(Array_List* p_list, ...);
void Ral_append_p(Array_List* p_list, void* value);
void Ral_insert(Array_List* p_list, void* value, uint32_t index);
void Ral_remove(Array_List* p_list, uint32_t index);
void Ral_remove_retain_order(Array_List* p_list, uint32_t index);

#endif /* RAL_H_ */

#ifdef RAL_IMPLEMENTATION

const uint32_t ral__page_size = 4096; // you can safely change this to any number greater than zero

/*
    create list
*/
Array_List Ral_init(uint16_t type_size) {
    Array_List list;
    list.array = malloc(ral__page_size);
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
    free(p_list->array);

    /* do stuff to prevent you from accidentally trying
    to use an Array_List after it's been deinitialized */
    p_list->array = 0;
    p_list->len = 0;
    p_list->capacity = 255;
    p_list->type_size = 0;
}

void Ral__grow_if_full(Array_List* p_list) {
    Array_List list = *p_list;
    if (list.len * list.type_size != ral__page_size << list.capacity) return;

    p_list->array = realloc(list.array, ral__page_size << (list.capacity + 1));
    p_list->capacity++;
}

/*
    append
    adds an element to the list.
    O(1)

    there are two versions of the append function: Ral_append and Ral_append_p.
    Ral_append_p requires values passed by reference. Ral_append lets you pass
    values directly, which is often more convenient, but it is 50 instructions
    instead of 15, and should be around 1.4x slower in practice.

*/
void Ral_append(Array_List* p_list, ...) { /* variatic function, so we can pass values of any size */
    Array_List list;
    void* new_index;
    va_list args;
    uint16_t i;

    Ral__grow_if_full(p_list);
    list = *p_list;

    new_index = (uint8_t*)list.array + list.type_size * list.len;

    /* yar, black magic be here */
    va_start(args, p_list);
    /* you can't just get a specific size for some reason, so you have to get
    it in 64-bit chunks */
    #define RAL__SELF_PROMOTING_TYPE void*
    for (i = 0; i < ((list.type_size - 1) / sizeof (RAL__SELF_PROMOTING_TYPE) + 1); i++) {
        ((RAL__SELF_PROMOTING_TYPE*)new_index)[i] = va_arg(args, RAL__SELF_PROMOTING_TYPE);
    }
    va_end(args);

    p_list->len++;
}
void Ral_append_p(Array_List* p_list, void* p_value) {
    Array_List list;
    uint8_t* new_index;

    Ral__grow_if_full(p_list);
    list = *p_list;

    new_index = (uint8_t*)list.array + list.type_size * list.len;
    memcpy(new_index, p_value, list.type_size);

    p_list->len++;
}


/*
    adds an element into the list at the given index after moving succeeding elements forward
    O(n)
*/
void Ral_insert(Array_List* p_list, void* p_value, uint32_t index) {
    Array_List list;
    uint8_t* insertion_point;

    Ral__grow_if_full(p_list);
    list = *p_list;

    insertion_point = (uint8_t*)list.array + list.type_size * index;
    memmove(insertion_point + list.type_size, insertion_point, list.type_size * (list.len - index));
    memcpy(insertion_point, p_value, list.type_size);

    p_list->len++;
}

/*
    removes an element from the list.
    does not retain order.
    O(1)
*/
void Ral_remove(Array_List* p_list, uint32_t index) {
    Array_List list = *p_list;
    uint8_t* element_to_remove = (uint8_t*)list.array + list.type_size * index;

    uint8_t* last_element = (uint8_t*)list.array + list.type_size * (list.len - 1);
    memcpy(element_to_remove, last_element, list.type_size);

    p_list->len--;
}

/*
    removes an element from the list.
    retains order.
    O(n)
*/
void Ral_remove_retain_order(Array_List* p_list, uint32_t index) {
    Array_List list = *p_list;
    uint8_t* element_to_remove = (uint8_t*)list.array + list.type_size * index;

    memmove(element_to_remove, element_to_remove + list.type_size, list.type_size * (list.len - 1 - index));

    p_list->len--;
}

/*
void functionA(void) {
    thingWithChecking();
}

void functionB(void) {
    thingWithoutChecking();
}

void x(void) {
    int i;
    for (i = 0; i < 100; i++) {
        int remaining_capacity = ((ral__page_size << list->capacity) / list->type_size) - list->len;
        int j;
        if (remaining_capacity == 0) {
            function_pointer_a();
        } else {
            for (j = 0; j < remaining_capacity; j++) {
                function_pointer_b();
            }
        }
    }
}
*/

#endif /* RAL_IMPLEMENTATION */
