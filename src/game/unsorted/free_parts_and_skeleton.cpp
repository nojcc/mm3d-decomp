/* armcc 5.04 b82 matched TU. */
/* FUN_00208e20 (0x208E20): runs FUN_001fdb54 on +0xAA4, FUN_001fd148 on the skeleton and frees the model at +0xC94.
 * FUN_002969b4 (0x2969B4): runs FUN_001fdb54 on +0xD20 and FUN_00370a8c on the skeleton at +0x204, then destroys the
 * cylinder at +0xF10. FUN_0031bb48 (0x31BB48): calls Collider_InitJntSph on +0xD70, FUN_001fd148 on the skeleton at
 * +0x1FC and FUN_001fdb54 on +0xB7C. FUN_003db990 (0x3DB990): deletes the BgActor whose id is at +0x1F8, runs
 * FUN_001fd148 on the skeleton at +0x20C and frees the model at +0x4A0. FUN_002de910 (0x2DE910): runs FUN_001fdb54
 * on +0xA98 and FUN_001fd148 on the skeleton at +0x250, then releases the model at +0xA94. FUN_00326834 (0x326834):
 * releases the model at +0x904 when there is one, then runs FUN_001fd148 on the skeleton. FUN_0034c654 (0x34C654):
 * hands the model at +0x5C4 to FUN_001ee4b4 when there is one and clears it, then runs FUN_001fd148 on the skeleton.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk208E20 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ char unk_AA4[0x1F0];
    /* 0xC94 */ void* model;
} Unk208E20;

typedef struct Unk2969B4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ SkelAnime skelAnime;
    /* 0x290 */ char unk_290[0xA90];
    /* 0xD20 */ char unk_D20[0x1F0];
    /* 0xF10 */ ColliderCylinder collider;
} Unk2969B4;

typedef struct Unk31BB48 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x8F4];
    /* 0xB7C */ char unk_B7C[0x1F4];
    /* 0xD70 */ ColliderJntSph collider;
} Unk31BB48;

typedef struct Unk3DB990 {
    /* 0x000 */ char unk_000[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x10];
    /* 0x20C */ SkelAnime skelAnime;
    /* 0x298 */ char unk_298[0x208];
    /* 0x4A0 */ void* model;
} Unk3DB990;

typedef struct Unk2DE910 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x7B8];
    /* 0xA94 */ void* model;
    /* 0xA98 */ char unk_A98[4];
} Unk2DE910;

typedef struct Unk326834 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ void* model;
} Unk326834;

typedef struct Unk34C654 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x340];
    /* 0x5C4 */ void* model;
} Unk34C654;

extern "C" {

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_00208e20(Unk208E20* self) {
    FUN_001fdb54(self->unk_AA4);
    FUN_001fd148(&self->skelAnime);
    FUN_00208e4c(&self->model);
}

void FUN_001fdb54(void* arg);                             // 0x1FDB54
void FUN_00370a8c(SkelAnime* skelAnime, PlayState* play); // 0x370A8C

void FUN_002969b4(Unk2969B4* self, PlayState* play) {
    FUN_001fdb54(self->unk_D20);
    FUN_00370a8c(&self->skelAnime, play);
    Collider_DestroyCylinder(play, &self->collider);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_0031bb48(Unk31BB48* self, PlayState* play) {
    Collider_InitJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_B7C);
}

void FUN_003db990(Unk3DB990* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    FUN_001fd148(&self->skelAnime);
    FUN_00208e4c(&self->model);
}

void FUN_001fdb54(void* arg);              // 0x1FDB54
char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8

void FUN_002de910(Unk2DE910* self) {
    FUN_001fdb54(self->unk_A98);
    FUN_001fd148(&self->skelAnime);
    FUN_0020b8b8(FUN_001f1398(), self->model);
    self->model = NULL;
}

void FUN_001fdb54(void* arg);              // 0x1FDB54
char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8

void FUN_00326834(Unk326834* self) {
    if (self->model != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->model);
        self->model = NULL;
    }
    FUN_001fd148(&self->skelAnime);
}

struct Unk1097F4* FUN_001f19e8(void);      // 0x1F19E8
void FUN_001ee4b4(void* mgr, void* model); // 0x1EE4B4

void FUN_0034c654(Unk34C654* self) {
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
    FUN_001fd148(&self->skelAnime);
}
}
