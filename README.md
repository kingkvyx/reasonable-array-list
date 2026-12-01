## about

C89-compliant.  
lists of this library can support up to (2^32 - 1) elements.  
Array_List.len can be decreased freely without issue.



## how-to

because this is a header-only library, you need to define `RAL_IMPLEMENTATION` in one of your source files before you include the library.  

```C
#define RAL_IMPLEMENTATION
#include "ral.h"
```

call Ral_init to get a list you can start using.  
it's recommended to define a macro to access the array more conveniently.  

```C
list = Ral_init(sizeof (int));
#define integer_array ((int*)list.items)
```

look at example-usage.c to see how each function is used.



## functions
```C
Array_List Ral_init(uint16_t type_size);  
void Ral_deinit(Array_List* p_list);  
void Ral_append(Array_List* p_list, ...);
void Ral_append_p(Array_List* p_list, void* value);  
void Ral_insert(Array_List* p_list, void* value, uint32_t index);  
void Ral_remove(Array_List* p_list, uint32_t index);  
void Ral_remove_retain_order(Array_List* p_list, uint32_t index);  
```
