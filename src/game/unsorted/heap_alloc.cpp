/* armcc 5.04 b82 matched TU. */
/* 0x2FF590: operator new with std::nothrow: what `new T` calls. It hands the size to FUN_002ff594, which follows it, so
 * armlink's --branchnop made the tail branch a NOP and the function one word. Written from the game's code. */
#include "grezzo/locked_heap.h"
#include <new>

void* operator new(size_t size, const std::nothrow_t&) throw() {
    return FUN_002ff594(size);
}
