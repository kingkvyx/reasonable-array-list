#ifndef ARRAY_LIST_H_
#define ARRAY_LIST_H_

#include <stdint.h>

typedef struct {
    void *items;
    uint32_t len;
    uint16_t type_size;
    uint8_t capacity; /* the log2 of the number of allocated pages */
} ArrayList;

ArrayList Array_list_init(uint16_t type_size);
void Array_list_deinit(ArrayList *list);
void Array_list_append(ArrayList *list, void *value);
void Array_list_insert(ArrayList *list, void *value, uint32_t index);
void Array_list_remove(ArrayList *list, uint32_t index);
void Array_list_remove_retain_order(ArrayList *list, uint32_t index);

#endif /* ARRAY_LIST_H_ */