/* armcc 5.04 b82 matched TU. */
/* 0x180818: operator new[] with std::nothrow: what `new T[n]` calls (0x17D710 makes an array of AnimPlayer with it).
 * It passes the size to the single-object one. Written from the game's code. */
#include "global.h"
#include <new>

void* operator new[](size_t size, const std::nothrow_t&) throw() {
    std::nothrow_t tag;

    return operator new(size, tag);
}
