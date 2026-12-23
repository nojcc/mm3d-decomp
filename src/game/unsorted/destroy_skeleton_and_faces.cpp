/* armcc 5.04 b82 matched TU. */
/* FUN_002d9d3c (0x2D9D3C): frees a cylinder, the skeleton, the face animations and five models. FUN_00325cdc
 * (0x325CDC): frees a cylinder, the face animations and two skeletons, and gives an item for one of its kinds.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk2D9D3C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xC];
    /* 0x290 */ ColliderCylinder collider;
    /* 0x2E8 */ char unk_2E8[0x8A0];
    /* 0xB88 */ void* models[5];
    /* 0xB9C */ FaceAnimations faceAnims1;
    /* 0xD8C */ FaceAnimations faceAnims2;
} Unk2D9D3C;

typedef struct Unk325CDC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime1;
    /* 0x28C */ char unk_28C[0x6E8];
    /* 0x974 */ SkelAnime skelAnime2;
    /* 0xA00 */ char unk_A00[0x1A0];
    /* 0xBA0 */ ColliderCylinder collider;
    /* 0xBF8 */ char unk_BF8[0x68];
    /* 0xC60 */ u16 flags;
    /* 0xC62 */ char unk_C62[0x6];
    /* 0xC68 */ FaceAnimations faceAnims;
} Unk325CDC;

extern "C" {

void FUN_002d9d3c(Unk2D9D3C* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    self->faceAnims1.Destroy();
    self->faceAnims2.Destroy();
    FUN_004d196c(self, &self->models[0], 0);
    FUN_004d196c(self, &self->models[1], 0);
    FUN_004d196c(self, &self->models[2], 0);
    FUN_004d196c(self, &self->models[3], 0);
    FUN_00208e4c(&self->models[4]);
}

void FUN_00325cdc(Unk325CDC* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    s32 type = (u16)self->actor.params >> 7 & 0xF;

    if (type == 5 && (self->flags & 0x2000)) {
        Item_Give(play, 0x61);
        gCommonData.save.eventInf[2] &= (u8)~0x10;
    }
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime1);
    FUN_001fd148(&self->skelAnime2);
}
}
