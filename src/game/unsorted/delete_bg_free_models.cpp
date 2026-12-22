/* armcc 5.04 b82 matched TU. */
/* FUN_0036a21c (0x36A21C): deletes the BgActor whose id is at +0x1F8 and frees the model at +0x23C when there is
 * one, clearing it. FUN_004098a0 (0x4098A0): deletes the BgActor whose id is at +0x1F8 and frees the model slots at
 * +0x218 and +0x21C. FUN_00464130 (0x464130): deletes the BgActor whose id is at +0x1F8 and frees the model slots at
 * +0x21C and +0x220. FUN_004735fc (0x4735FC): deletes the BgActor whose id is at +0x1F8 and frees the model slots at
 * +0x20C and +0x210. Written from the game's code. */
#include "global.h"

typedef struct Unk36A21C {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x40];
    /* 0x23C */ void* model;
} Unk36A21C;

typedef struct Unk4098A0 {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x1C];
    /* 0x218 */ void* slotsA;
    /* 0x21C */ void* slotsB;
} Unk4098A0;

typedef struct Unk464130 {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x20];
    /* 0x21C */ void* slotsA;
    /* 0x220 */ void* slotsB;
} Unk464130;

typedef struct Unk4735FC {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x10];
    /* 0x20C */ void* slotsA;
    /* 0x210 */ void* slotsB;
} Unk4735FC;

extern "C" {

void FUN_0036a21c(Unk36A21C* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    if (self->model != NULL) {
        func_0048E654(&self->model);
        self->model = NULL;
    }
}

void FUN_004098a0(Unk4098A0* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    FUN_004d196c(self, &self->slotsA, NULL);
    FUN_004d196c(self, &self->slotsB, NULL);
}

void FUN_00464130(Unk464130* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    FUN_004d196c(self, &self->slotsA, NULL);
    FUN_004d196c(self, &self->slotsB, NULL);
}

void FUN_004735fc(Unk4735FC* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    FUN_004d196c(self, &self->slotsA, NULL);
    FUN_004d196c(self, &self->slotsB, NULL);
}
}
