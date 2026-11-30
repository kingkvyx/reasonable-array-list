## about

C89-compliant.  
lists of this library can support up to (2^32 - 1) elements.  
ArrayList.len can be decreased freely without issue.



## how-to

make sure to define `RAL\_IMPLEMENTATION` before you include the library. this is necessary because this is a header-only library.  

```C

\#define RAL\_IMPLEMENTATION

\#include "ral.h"

```

look at example-usage.c to learn how to use the library.



## functions

ArrayList Ral\_init(uint16\_t type\_size)  

void Ral\_deinit(ArrayList\* p\_list)  

void Ral\_append(ArrayList\* p\_list, void \*value)  

void Ral\_insert(ArrayList\* p\_list, void \*value, uint32\_t index)  

void Ral\_remove(ArrayList\* p\_list, uint32\_t index)  

void Ral\_remove\_retain\_order(ArrayList \*list, uint32\_t index)  

