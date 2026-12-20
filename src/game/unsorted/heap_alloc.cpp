/* armcc 5.04 b82 matched TU. */
/* FUN_002ff590 (0x2FF590): an allocation entry that hands the size to FUN_002ff594, which follows it, so armlink's
 * --branchnop made the tail branch a NOP and the function one word. Its callers pass a second argument in r1 and test
 * the result for NULL before running a constructor, as a nothrow operator new would; with no name to prove that, it
 * keeps its FUN_ name. Written from the game's code. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void* FUN_002ff594(u32 size); // allocates the block under the heap's lock (0x2FF594)

void* FUN_002ff590(u32 size, const void* tag) {
    return FUN_002ff594(size);
}
}
