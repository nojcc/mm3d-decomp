/* armcc 5.04 b82 matched TU. */
/* FUN_003b3770 (0x3B3770): frees the sphere collider, three models and the skeleton. FUN_003d3438 (0x3D3438): frees
 * the sphere collider, takes itself off a count and frees the skeleton. FUN_003d7be4 (0x3D7BE4): frees the sphere
 * collider, the skeleton and four models. FUN_00424190 (0x424190): frees the sphere collider, the skeleton and five
 * models. Written from the game's code. */
#include "global.h"

typedef struct Unk3B3770 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ char unk_218[0x960];
    /* 0xB78 */ void* models[3];
    /* 0xB84 */ SkelAnime skelAnime;
} Unk3B3770;

typedef struct Unk3D3438 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3A8];
    /* 0x62C */ ColliderJntSph collider;
    /* 0x64C */ char unk_64C[0x54];
    /* 0x6A0 */ u32 flags;
    /* 0x6A4 */ char unk_6A4[0x64];
    /* 0x708 */ s32* unk_708;
} Unk3D3438;

typedef struct Unk3D7BE4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x354];
    /* 0x5D8 */ ColliderJntSph collider;
    /* 0x5F8 */ char unk_5F8[0x230];
    /* 0x828 */ void* models[3];
    /* 0x834 */ void* model;
} Unk3D7BE4;

typedef struct Unk424190 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x138];
    /* 0x3BC */ void* models[5];
    /* 0x3D0 */ char unk_3D0[0x54];
    /* 0x424 */ ColliderJntSph collider;
} Unk424190;

extern "C" {

void FUN_003b3770(Unk3B3770* self, PlayState* play) {
    Collider_DestroyJntSph(play, &self->collider);
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
    func_0048E654(&self->models[2]);
    FUN_001fd148(&self->skelAnime);
}

void FUN_003d3438(Unk3D3438* self, PlayState* play) {
    Collider_DestroyJntSph(play, &self->collider);
    if (self->flags & 0x100) {
        self->flags &= ~0x100;
        (*self->unk_708)--;
    }
    FUN_001fd148(&self->skelAnime);
}

void FUN_003d7be4(Unk3D7BE4* self, PlayState* play) {
    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->model, NULL);
    FUN_004ff040(self, 3, self->models);
}

void FUN_00424190(Unk424190* self, PlayState* play) {
    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->models[0], &self->models[1], &self->models[2], &self->models[3], &self->models[4], NULL);
}
}
