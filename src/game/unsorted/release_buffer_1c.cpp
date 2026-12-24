/* armcc 5.04 b82 matched TU. */
/* FUN_00493a88 (0x493A88): takes the limb callback object off the model at +0x18 of its second argument, then frees the
 * object, at +0x1C, into the heap at DAT_0072f7f0 and clears the pointer. 0x493A30 makes it, a Unk63A214. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk493A88Sub {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ struct Model* model;
    /* 0x8 */ struct Unk63BDE4* callback;
} Unk493A88Sub;

typedef struct Unk493A88 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk493A88Sub sub;
} Unk493A88;

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_00493a88(void* self, Unk493A88* p) {
    Unk493A88Sub* sub = &p->sub;

    FUN_0020af54(sub->model, NULL);
    FUN_001dace8(DAT_0072f7f0, sub->callback);
    sub->callback = NULL;
}
}
