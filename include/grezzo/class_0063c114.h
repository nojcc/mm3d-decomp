// The class whose vtable address point is 0x63C114 (header at 0x63C10C). No assert string names
// it. The list of up to eight objects; the one instance is the static at 0x7CDC74 (guard 0x6B0AEC). The method at
// 0x5EFBC0 is slot 2.
#ifndef MM3D_CLASS_0063C114_H
#define MM3D_CLASS_0063C114_H

#include "global.h"

struct Unk63C114;

// The objects in the array at +0x04. 0x5EFBC0 calls the virtual at +0x08.
struct Unk63C114Item {
    virtual ~Unk63C114Item(); // [0], [1]
    virtual void vfunc_08();  // [2]
};

struct Unk63C114 {
    static Unk63C114& Get() {
        static Unk63C114 sInstance;
        return sInstance;
    }
    Unk63C114() : count(0) {
        for (s32 i = 0; i < 8; i++) {
            items[i] = NULL;
        }
    }
    virtual ~Unk63C114();    // [0] 0x143760; [1] (deleting) is 0
    virtual void vfunc_08(); // [2] 0x5EFBC0

    Unk63C114Item*& At(s32 i) {
        return items[i];
    }
    // OptionsScreen_Init has the same loop inline (0x5A3DF4 to 0x5A3E44).
    void Add(Unk63C114Item* item) {
        for (s32 i = 0; i < 8; ++i) {
            if (At(i) == NULL) {
                At(i) = item;
                ++count;
                return;
            }
        }
    }
    void Remove(Unk63C114Item* item) {
        if (item == NULL) {
            return;
        }
        for (s32 i = 0; i < 8; ++i) {
            if (At(i) == item) {
                At(i) = NULL;
                --count;
                return;
            }
        }
    }

    /* 0x04 */ Unk63C114Item* items[8];
    /* 0x24 */ s32 count;
};

#endif
