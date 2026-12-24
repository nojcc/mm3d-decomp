/* armcc 5.04 b82 matched TU. */
/* The global operator delete (0x300234): it hands the block to FUN_00300238, which follows it, so armlink's
 * --branchnop made the tail branch a NOP and the function one word. Written from the game's code. No assert string
 * names the file, so the name is a placeholder. */
#include "grezzo/locked_heap.h"

void operator delete(void* ptr) {
    FUN_00300238(ptr);
}
