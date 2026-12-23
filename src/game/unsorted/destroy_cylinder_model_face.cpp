/* armcc 5.04 b82 matched TU. */
/* FUN_002dec40 (0x2DEC40): frees the cylinder, a model, the face animations and the skeleton. FUN_00324230
 * (0x324230): frees the cylinder, clears a week event and frees a model, the face animations and the skeleton.
 * FUN_003d248c (0x3D248C): frees the cylinder, a model, the face animations and the skeleton. FUN_0032c198
 * (0x32C198): clears a week event and frees a model, the face animations and the skeleton. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk2DEC40 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x4];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ FaceAnimations faceAnims;
    /* 0x4D0 */ void* model;
} Unk2DEC40;

typedef struct Unk324230 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ FaceAnimations faceAnims;
    /* 0x478 */ void* model;
    /* 0x47C */ char unk_47C[0x4];
    /* 0x480 */ ColliderCylinder collider;
} Unk324230;

typedef struct Unk32C198 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6E8];
    /* 0x970 */ FaceAnimations faceAnims;
    /* 0xB60 */ void* model;
} Unk32C198;

extern "C" {

void FUN_002dec40(Unk2DEC40* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
    }
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
}

void FUN_00324230(Unk324230* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(8, 0x01));
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
    }
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
}

void FUN_003d248c(Unk324230* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
    }
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
}

void FUN_0032c198(Unk32C198* self, PlayState* play) {
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(52, 0x10));
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
    }
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
}
}
