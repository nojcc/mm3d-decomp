/* armcc 5.04 b82 matched TU. */
/* FUN_003d3484 (0x3D3484): draws the skeleton at +0x1F8 with the actor's matrix, with FUN_003630c0 for each limb
 * before. FUN_003d3cb4 (0x3D3CB4): draws the skeleton at +0x1FC with the actor's matrix, with FUN_004ba690 for each
 * limb after. FUN_00480be4 (0x480BE4): draws the skeleton at +0x1FC with the actor's matrix, with FUN_004305ac for
 * each limb before. FUN_004b6384 (0x4B6384): draws the skeleton at +0x1F8 with the actor's matrix, with FUN_00477e20
 * for each limb before. FUN_004e2980 (0x4E2980): draws the skeleton at +0x1FC with the actor's matrix, with
 * FUN_004d1748 for each limb before. FUN_00360aa0 (0x360AA0): draws the skeleton at +0x258 with the actor's matrix,
 * FUN_002eff14 for each limb before and FUN_002bc78c after. FUN_00362a54 (0x362A54): draws the skeleton at +0x250
 * with the actor's matrix, FUN_002f0404 for each limb before and FUN_002bcca8 after. FUN_0036b380 (0x36B380): draws
 * the skeleton at +0x200 with the actor's matrix, FUN_005361dc for each limb before and FUN_00534bc4 after.
 * FUN_003a69bc (0x3A69BC): draws the skeleton at +0x250 with the actor's matrix, FUN_002f0b68 for each limb before
 * and FUN_002bd384 after. FUN_003cd448 (0x3CD448): draws the skeleton at +0x250 with the actor's matrix,
 * FUN_002ef3e8 for each limb before and FUN_002bbb00 after. FUN_003d56d0 (0x3D56D0): draws the skeleton at +0x1F8
 * with the actor's matrix, FUN_002f0bec for each limb before and FUN_002bd454 after. FUN_003fdf34 (0x3FDF34): draws
 * the skeleton at +0x1F8 with the actor's matrix, FUN_0026b50c for each limb before and FUN_002bcb28 after.
 * FUN_004213e8 (0x4213E8): draws the skeleton at +0x1F8 with the actor's matrix, FUN_003cb3b4 for each limb before
 * and FUN_004215bc after. FUN_0042440c (0x42440C): draws the skeleton at +0x1FC with the actor's matrix,
 * FUN_003f9064 for each limb before and FUN_003f924c after. FUN_00427c54 (0x427C54): draws the skeleton at +0x1F8
 * with the actor's matrix, FUN_003cf534 for each limb before and FUN_003fbff4 after. FUN_0047f5c0 (0x47F5C0): draws
 * the skeleton at +0x250 with the actor's matrix, FUN_002f0084 for each limb before and FUN_002bca38 after.
 * FUN_004cce04 (0x4CCE04): draws the skeleton at +0x1F8 with the actor's matrix, FUN_004a5344 for each limb before
 * and FUN_004bbdc8 after. FUN_004dfb34 (0x4DFB34): draws the skeleton at +0x1F8 with the actor's matrix,
 * FUN_002f0150 for each limb before and FUN_002bca3c after. FUN_004e29b0 (0x4E29B0): draws the skeleton at +0x1FC
 * with the actor's matrix, FUN_004d1784 for each limb before and FUN_004c3180 after. FUN_00360ef0 (0x360EF0): draws
 * the skeleton at +0x1FC with the actor's matrix, with FUN_00247624 for each limb after. FUN_00397298 (0x397298):
 * draws the skeleton at +0x1FC with the actor's matrix, with FUN_0043f670 for each limb after. FUN_003cf0a4
 * (0x3CF0A4): draws the skeleton at +0x20C with the actor's matrix, with FUN_0024ae74 for each limb before. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk3D3484 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} Unk3D3484;

typedef struct Unk3D3CB4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
} Unk3D3CB4;

typedef struct Unk360AA0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
} Unk360AA0;

typedef struct Unk362A54 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
} Unk362A54;

typedef struct Unk36B380 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
} Unk36B380;

typedef struct Unk3CF0A4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ SkelAnime skelAnime;
} Unk3CF0A4;

extern "C" {

void FUN_003630c0(void); // 0x3630C0

void FUN_003d3484(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003630c0, NULL, &self->actor, 0);
}

void FUN_004ba690(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x4BA690

void FUN_003d3cb4(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_004ba690, &self->actor, 0);
}

void FUN_004305ac(void); // 0x4305AC

void FUN_00480be4(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004305ac, NULL, &self->actor, 0);
}

void FUN_00477e20(void); // 0x477E20

void FUN_004b6384(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00477e20, NULL, &self->actor, 0);
}

void FUN_004d1748(void); // 0x4D1748

void FUN_004e2980(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004d1748, NULL, &self->actor, 0);
}

void FUN_002eff14(void);                                               // 0x2EFF14
void FUN_002bc78c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BC78C

void FUN_00360aa0(Unk360AA0* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002eff14, FUN_002bc78c, &self->actor, 0);
}

void FUN_002f0404(void);                                               // 0x2F0404
void FUN_002bcca8(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BCCA8

void FUN_00362a54(Unk362A54* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0404, FUN_002bcca8, &self->actor, 0);
}

void FUN_005361dc(void);                                               // 0x5361DC
void FUN_00534bc4(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x534BC4

void FUN_0036b380(Unk36B380* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_005361dc, FUN_00534bc4, &self->actor, 0);
}

void FUN_002f0b68(void);                                               // 0x2F0B68
void FUN_002bd384(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BD384

void FUN_003a69bc(Unk362A54* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0b68, FUN_002bd384, &self->actor, 0);
}

void FUN_002ef3e8(void);                                               // 0x2EF3E8
void FUN_002bbb00(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BBB00

void FUN_003cd448(Unk362A54* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002ef3e8, FUN_002bbb00, &self->actor, 0);
}

void FUN_002f0bec(void);                                               // 0x2F0BEC
void FUN_002bd454(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BD454

void FUN_003d56d0(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0bec, FUN_002bd454, &self->actor, 0);
}

void FUN_0026b50c(void);                                               // 0x26B50C
void FUN_002bcb28(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BCB28

void FUN_003fdf34(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_0026b50c, FUN_002bcb28, &self->actor, 0);
}

void FUN_003cb3b4(void);                                               // 0x3CB3B4
void FUN_004215bc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x4215BC

void FUN_004213e8(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003cb3b4, FUN_004215bc, &self->actor, 0);
}

void FUN_003f9064(void);                                               // 0x3F9064
void FUN_003f924c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x3F924C

void FUN_0042440c(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003f9064, FUN_003f924c, &self->actor, 0);
}

void FUN_003cf534(void);                                               // 0x3CF534
void FUN_003fbff4(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x3FBFF4

void FUN_00427c54(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_003cf534, FUN_003fbff4, &self->actor, 0);
}

void FUN_002f0084(void);                                               // 0x2F0084
void FUN_002bca38(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BCA38

void FUN_0047f5c0(Unk362A54* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0084, FUN_002bca38, &self->actor, 0);
}

void FUN_004a5344(void);                                               // 0x4A5344
void FUN_004bbdc8(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x4BBDC8

void FUN_004cce04(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004a5344, FUN_004bbdc8, &self->actor, 0);
}

void FUN_002f0150(void);                                               // 0x2F0150
void FUN_002bca3c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x2BCA3C

void FUN_004dfb34(Unk3D3484* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0150, FUN_002bca3c, &self->actor, 0);
}

void FUN_004d1784(void);                                               // 0x4D1784
void FUN_004c3180(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x4C3180

void FUN_004e29b0(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004d1784, FUN_004c3180, &self->actor, 0);
}

void FUN_00247624(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x247624

void FUN_00360ef0(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_00247624, &self->actor, 0);
}

void FUN_0043f670(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor); // 0x43F670

void FUN_00397298(Unk3D3CB4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_0043f670, &self->actor, 0);
}

void FUN_0024ae74(void); // 0x24AE74

void FUN_003cf0a4(Unk3CF0A4* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_0024ae74, NULL, &self->actor, 0);
}
}
