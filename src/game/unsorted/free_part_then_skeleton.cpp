/* armcc 5.04 b82 matched TU. */
/* FUN_002d925c (0x2D925C): runs FUN_001fdb54 on +0x950 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_0031e3a8 (0x31E3A8): runs FUN_001fdb54 on +0x2F0 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_00329218 (0x329218): runs FUN_001fdb54 on +0x8A0 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_002d95e8 (0x2D95E8): runs FUN_001fdb54 on +0xCC4 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_0031abcc (0x31ABCC): runs FUN_001fdb54 on +0xB74 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_0031b5b4 (0x31B5B4): runs FUN_001fdb54 on +0xAA4 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_003217d8 (0x3217D8): runs FUN_001fdb54 on +0x9CC and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_00321fb4 (0x321FB4): runs FUN_001fdb54 on +0xA94 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_00323794 (0x323794): runs FUN_001fdb54 on +0x89C and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_0045de38 (0x45DE38): runs FUN_001fdb54 on +0xBEC and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_0049cb88 (0x49CB88): runs FUN_001fdb54 on +0x834 and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_004b6d04 (0x4B6D04): runs FUN_001fdb54 on +0x96C and FUN_001fd148 on the skeleton, in the game's order.
 * FUN_00592378 (0x592378): runs FUN_001fdb54 on +0xCD8 and FUN_001fd148 on the skeleton, in the game's order.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk2D925C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6CC];
    /* 0x950 */ char unk_950[4];
} Unk2D925C;

typedef struct Unk31E3A8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x68];
    /* 0x2F0 */ char unk_2F0[4];
} Unk31E3A8;

typedef struct Unk329218 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x618];
    /* 0x8A0 */ char unk_8A0[4];
} Unk329218;

typedef struct Unk2D95E8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA40];
    /* 0xCC4 */ char unk_CC4[4];
} Unk2D95E8;

typedef struct Unk31ABCC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8F0];
    /* 0xB74 */ char unk_B74[4];
} Unk31ABCC;

typedef struct Unk31B5B4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ char unk_AA4[4];
} Unk31B5B4;

typedef struct Unk3217D8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0x6E8];
    /* 0x9CC */ char unk_9CC[4];
} Unk3217D8;

typedef struct Unk321FB4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x7B8];
    /* 0xA94 */ char unk_A94[4];
} Unk321FB4;

typedef struct Unk323794 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x618];
    /* 0x89C */ char unk_89C[4];
} Unk323794;

typedef struct Unk45DE38 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x968];
    /* 0xBEC */ char unk_BEC[4];
} Unk45DE38;

typedef struct Unk49CB88 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x5B0];
    /* 0x834 */ char unk_834[4];
} Unk49CB88;

typedef struct Unk4B6D04 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6E8];
    /* 0x96C */ char unk_96C[4];
} Unk4B6D04;

typedef struct Unk592378 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2C];
    /* 0x224 */ SkelAnime skelAnime;
    /* 0x2B0 */ char unk_2B0[0xA28];
    /* 0xCD8 */ char unk_CD8[4];
} Unk592378;

extern "C" {

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_002d925c(Unk2D925C* self) {
    FUN_001fdb54(self->unk_950);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_0031e3a8(Unk31E3A8* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_2F0);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_00329218(Unk329218* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_8A0);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_002d95e8(Unk2D95E8* self) {
    FUN_001fdb54(self->unk_CC4);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_0031abcc(Unk31ABCC* self) {
    FUN_001fdb54(self->unk_B74);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_0031b5b4(Unk31B5B4* self) {
    FUN_001fdb54(self->unk_AA4);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_003217d8(Unk3217D8* self) {
    FUN_001fdb54(self->unk_9CC);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_00321fb4(Unk321FB4* self) {
    FUN_001fdb54(self->unk_A94);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_00323794(Unk323794* self) {
    FUN_001fdb54(self->unk_89C);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_0045de38(Unk45DE38* self) {
    FUN_001fdb54(self->unk_BEC);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_0049cb88(Unk49CB88* self) {
    FUN_001fdb54(self->unk_834);
    FUN_001fd148(&self->skelAnime);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_004b6d04(Unk4B6D04* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_96C);
}

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_00592378(Unk592378* self) {
    FUN_001fdb54(self->unk_CD8);
    FUN_001fd148(&self->skelAnime);
}
}
