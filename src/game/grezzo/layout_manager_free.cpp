/* armcc 5.04 b82 matched TU. */
/* LayoutManager::FUN_001264c4 (0x1264C4): frees the layout project and everything made from it: the project's entries,
 * the builder at +0x3C, the factory, the text's pool and the buffer at +0xC8. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063d224.h"

void LayoutManager::FUN_001264c4() {
    FUN_0012d0b8(&project);
    unk_3C.FUN_0012c88c();
    FUN_001350c8(&factory);
    FUN_00135368(&unk_A4);
    FUN_0012d118(&project);
    RemovedCall(&unk_9C);
    RemovedCall(unk_A0);
    if (text != NULL) {
        FUN_001454b8(text);
        text->~Unk63D224();
        FUN_001dace8(heap, text);
        text = NULL;
    }
    if (unk_C8 != NULL) {
        FUN_001dace8(heap, unk_C8);
        unk_C8 = NULL;
    }
    heap = NULL;
}
