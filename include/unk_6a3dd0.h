// The graphics library's buffer objects, by name (0x6A3DD0), as far as src/sdk/ reads them. Nothing names the types.
#ifndef MM3D_UNK_6A3DD0_H
#define MM3D_UNK_6A3DD0_H

#include "types.h"

typedef struct Unk148234Buffer {
    /* 0x00 */ void* data;
    /* 0x04 */ void* unk_04; // a second allocation, freed as one from the heap in FCRAM (0x15C8E4)
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 size;
    /* 0x10 */ s32 usage;
    /* 0x14 */ u32 location; // of data
    /* 0x18 */ u32 unk_18;   // the location and which of the two allocations are the library's own (0x15C884)
} Unk148234Buffer;

// A buffer's name and its object, in a list sorted by name.
typedef struct Unk148234Binding {
    /* 0x00 */ u32 name;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ Unk148234Buffer* buffer;
    /* 0x0C */ struct Unk148234Binding* next;
} Unk148234Binding; // size = 0x10

typedef struct Unk6A3DD0 {
    /* 0x000 */ Unk148234Binding* buckets[512]; // by the low 9 bits of the name
    /* 0x800 */ void* unk_800;                  // what FUN_00149458 allocates
    /* 0x804 */ char unk_804[0x4];
    /* 0x808 */ Unk148234Binding* arrayBuffer;
    /* 0x80C */ Unk148234Binding* elementArrayBuffer;
    /* 0x810 */ char unk_810[0x44];
} Unk6A3DD0; // size = 0x854

typedef struct Unk6A3DD0Globals {
    /* 0x0 */ Unk6A3DD0* state;
    /* 0x4 */ u32 nextName; // the first name FUN_00147fc8 tries
} Unk6A3DD0Globals;

extern "C" {
extern Unk6A3DD0Globals D_006A3DD0; // 0x006A3DD0
void* FUN_00149458(void);           // 0x149458
}

#endif
