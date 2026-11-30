## about

C89-compliant.  
lists of this library can support up to (2^32 - 1) elements.  
ArrayList.len can be decreased freely without issue.



## how-to

make sure to define `RAL_IMPLEMENTATION` before you include the library. this is necessary because this is a header-only library.  

```C
#define RAL_IMPLEMENTATION
#include "ral.h"
```

look at example-usage.c to learn how to use the library.



## functions
```C
ArrayList Ral_init(uint16_t type_size);  
void Ral_deinit(ArrayList* p_list);  
void Ral_append(ArrayList* p_list, void* value);  
void Ral_insert(ArrayList* p_list, void* value, uint32_t index);  
void Ral_remove(ArrayList* p_list, uint32_t index);  
void Ral_remove_retain_order(ArrayList* p_list, uint32_t index);  
```
