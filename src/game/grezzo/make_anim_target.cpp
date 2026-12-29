/* armcc 5.04 b82 matched TU. */
/* FUN_0022d700 (0x22D700): makes the AnimTarget for an entry of a material animation, by the entry's type;
 * AnimPlayer_SetAnim (0x229B94) calls it. Its first argument is not read. The six classes are named after their
 * vtables' address points, and each vtable holds one function, slot 2 (0x5E2C48, 0x5E2CD4, 0x5E2D64, 0x5E2E0C,
 * 0x5E2EB4, 0x5E2F40). They share a base that keeps the entry: the game loads and stores the vtable only once the entry
 * is stored (0x22D788 to 0x22D790), the order of a base's constructor and then the class's own. What the types mean is
 * not known. Written from the game's code. */
#include <new>
#include "global.h"

// An entry of a CMAB's animation block, as far as this function reads it.
struct Unk22D700Entry {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8 type;
};

// The targets keep the entry they apply; one class for each vtable (the address point names it).
struct Unk22D700Target : AnimTarget {
    Unk22D700Target(Unk22D700Entry* entry) : entry(entry) {
    }

    /* 0x4 */ Unk22D700Entry* entry;
};

struct Unk63BB3C : Unk22D700Target {
    Unk63BB3C(Unk22D700Entry* entry) : Unk22D700Target(entry) {
    }
    virtual void Apply(void* model, float frame);
};

struct Unk63BB50 : Unk22D700Target {
    Unk63BB50(Unk22D700Entry* entry) : Unk22D700Target(entry) {
    }
    virtual void Apply(void* model, float frame);
};

struct Unk63BB64 : Unk22D700Target {
    Unk63BB64(Unk22D700Entry* entry) : Unk22D700Target(entry) {
    }
    virtual void Apply(void* model, float frame);
};

struct Unk63BB78 : Unk22D700Target {
    Unk63BB78(Unk22D700Entry* entry, u8 index) : Unk22D700Target(entry), index(index) {
    }
    virtual void Apply(void* model, float frame);

    /* 0x8 */ u8 index;
};

struct Unk63BB8C : Unk22D700Target {
    Unk63BB8C(Unk22D700Entry* entry) : Unk22D700Target(entry) {
    }
    virtual void Apply(void* model, float frame);
};

struct Unk63BBA0 : Unk22D700Target {
    Unk63BBA0(Unk22D700Entry* entry) : Unk22D700Target(entry) {
    }
    virtual void Apply(void* model, float frame);
};

extern "C" {

AnimTarget* FUN_0022d700(AnimPlayer* self, Unk22D700Entry** entry) {
    u8 type = (*entry)->type;

    if (type == 1) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB3C))) Unk63BB3C(*entry);
    } else if (type == 5) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB8C))) Unk63BB8C(*entry);
    } else if (type == 6) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB50))) Unk63BB50(*entry);
    } else if (type == 3) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB78))) Unk63BB78(*entry, 1);
    } else if (type == 7) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB78))) Unk63BB78(*entry, 0);
    } else if (type == 8) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB78))) Unk63BB78(*entry, 2);
    } else if (type == 9) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB78))) Unk63BB78(*entry, 3);
    } else if (type == 10) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB78))) Unk63BB78(*entry, 4);
    } else if (type == 4) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BB64))) Unk63BB64(*entry);
    } else if (type == 2) {
        return new (FUN_001ccdb4()->Alloc(sizeof(Unk63BBA0))) Unk63BBA0(*entry);
    }
    return NULL;
}
}
