//Реализовать двухуровневую страничную организацию

#include <signal.h>

typedef unsigned addr_t;
typedef unsigned phys_t;

enum
{
    LEVEL0 = 10,
    LEVEL1 = 10,
    ADDR_BITS = sizeof(addr_t) * CHAR_BIT,
    OFF_BITS = ADDR_BITS - LEVEL0 - LEVEL1,
    PAGE_MASK = ((phys_t) 1 << OFF_BITS) - 1,
    LEVEL1_MASK = ((phys_t) 1 << LEVEL1) - 1
};

enum
{
    PRESENT = 1, // флаг присутствия
    WRITE = 2,
    EXECUTE = 4,
    ACCESED = 8, // мы читали.
    DIRTY = 16   // в эту страницу была запись
};

phys_t
vtp(addr_t va, phys_t *t0)
{
    addr_t i0 = va >> (OFF_BITS + LEVEL1);
    if (!(t0[i0] & PRESENT)) { 
        raise(SIGSEGV);
    }
    
    phys_t *t1 = (phys_t *) (t0[i0] & ~(((phys_t) 1 << OFF_BITS) - 1));  
    addr_t i1 = (va >> OFF_BITS) & LEVEL1_MASK;
    if (!(t1[i1] & PRESENT)) {
        raise(SIGSEGV);
    }

    phys_t pa = t1[i1] & ~PAGE_MASK;
    return pa | (va & PAGE_MASK);
}
