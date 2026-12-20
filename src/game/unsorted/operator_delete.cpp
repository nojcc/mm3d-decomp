/* armcc 5.04 b82 matched TU. */
/* The global operator delete (0x300234): it hands the block to FUN_00300238, which follows it, so armlink's
 * --branchnop made the tail branch a NOP and the function one word. Written from the game's code. No assert string
 * names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {
void FUN_00300238(void* ptr); // frees the block (0x300238)
}

void operator delete(void* ptr) {
    FUN_00300238(ptr);
}
