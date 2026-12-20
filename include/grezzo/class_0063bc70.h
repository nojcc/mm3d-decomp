// The class whose vtable address point is 0x63BC70 (header at 0x63BC68): slot 0 is its destructor (0x5E6B10), slot 1,
// the deleting destructor, is 0. No assert string names it.
#ifndef MM3D_CLASS_0063BC70_H
#define MM3D_CLASS_0063BC70_H

#include "global.h"

extern "C" {
void FUN_0061bd64(s32 arg0, void* arg1); // 0x61BD64
void FUN_0061bb88(s32 arg0, void* arg1); // 0x61BB88
}

struct Unk63BC70 {
    virtual ~Unk63BC70(); // [0] 0x5E6B10, [1] 0

    void Finalize() {
        if (unk_04) {
            if (unk_05) {
                FUN_0061bd64(2, unk_08);
            }
            FUN_0061bb88(1, unk_18);
            unk_04 = false;
            unk_05 = false;
        }
    }

    /* 0x04 */ bool unk_04;
    /* 0x05 */ bool unk_05; // unk_08 is handed to FUN_0061bd64 only while this is set
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ char unk_08[0x10];
    /* 0x18 */ char unk_18[0x10];
};

#endif
