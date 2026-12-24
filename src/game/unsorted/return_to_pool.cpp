/* armcc 5.04 b82 matched TU. */
/* FUN_005c67ac, FUN_005c6260 and FUN_005c6b30 (0x5C67AC, 0x5C6260, 0x5C6B30): each ends an object with its virtual slot
 * 13, then puts it back on the free list of the pool it came from: the one at 0x7B2A6C, its owner's, or the one
 * D_006A3EE8 points to. No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

struct PoolNode {
    /* 0x0 */ PoolNode* next;
};

struct Unk5C67ACPool {
    void Free(void* ptr) {
        OsScopedLock scopedLock(&lock);
        PoolNode* node = (PoolNode*)ptr;

        node->next = free;
        free = node;
        used--;
    }

    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ PoolNode* free;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 used;
    /* 0x30 */ OsCriticalSection lock;
};

struct Unk5C67AC {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();
    virtual void vfunc_34();
};

struct Unk5C6260Owner {
    /* 0x00 */ char unk_00[0xB8];
    /* 0xB8 */ Unk5C67ACPool pool;
};

struct Unk5C6260 : Unk5C67AC {
    /* 0x4 */ Unk5C6260Owner* owner;
};

typedef struct Unk6A3EE8 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ Unk5C67ACPool* pool;
} Unk6A3EE8;

extern "C" {
extern Unk6A3EE8 D_006A3EE8;
extern Unk5C67ACPool D_007B2A6C;

void FUN_005c6260(Unk5C6260* self) {
    self->vfunc_34();
    self->owner->pool.Free(self);
}

void FUN_005c67ac(Unk5C67AC* self) {
    self->vfunc_34();
    D_007B2A6C.Free(self);
}

void FUN_005c6b30(Unk5C67AC* self) {
    self->vfunc_34();
    D_006A3EE8.pool->Free(self);
}
}
