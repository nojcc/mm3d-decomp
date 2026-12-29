// An allocator and the frames taken from it, each with the callbacks to make when it is dropped. FUN_00166a14 adds a
// frame. Nothing names the types, so the names are placeholders. Written from the game's code.
#ifndef MM3D_SDK_FRAME_LIST_H
#define MM3D_SDK_FRAME_LIST_H

#include "global.h"
#include "grezzo/link_list.h"

struct Unk1669F0Callback {
    /* 0x00 */ LinkNode link;
    /* 0x08 */ u32 arg0; // FUN_00166aa0 takes the first two as an address and a size
    /* 0x0C */ u32 arg1;
    /* 0x10 */ void (*func)(u32 arg0, u32 arg1, u32 arg2);
    /* 0x14 */ u32 arg2;
};

struct Unk1669F0Frame {
    // Makes the callbacks, last one first.
    void RunCallbacks() {
        if (hasCallbacks) {
            LinkListIterator<Unk1669F0Callback> it = callbacks.End();

            while (it != callbacks.Begin()) {
                --it;
                Unk1669F0Callback& callback = *it;
                if (callback.func != NULL) {
                    callback.func(callback.arg0, callback.arg1, callback.arg2);
                }
            }
        }
    }

    /* 0x00 */ LinkNode link;
    /* 0x08 */ LinkList callbacks;
    /* 0x14 */ bool hasCallbacks; // cleared when one call was made for all of them
}; // size = 0x18

struct Unk1669F0 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ LinkList frames;
}; // size = 0x10

extern "C" {
void FUN_00156158(Unk1669F0* self);           // 0x156158: drops every frame
bool FUN_00166aa0(Unk1669F0* self, s32 arg1); // 0x166AA0: makes one call for all the callbacks, if they are alike
void* FUN_00165168(void* buffer, u32 size, u32 flags);     // 0x165168: makes a frame heap in the buffer
void* FUN_00154ff8(void* heap);                            // 0x154FF8
void FUN_0014056c(Unk1669F0* self);                        // 0x14056C: frees the heap, if there is one
void FUN_00164f98(void* heap, s32 mode);                   // 0x164F98
s32 FUN_001561f0(Unk1669F0* self, void* buffer, u32 size); // 0x1561F0
}

#endif
