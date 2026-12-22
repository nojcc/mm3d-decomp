/* armcc 5.04 b82 matched TU. */
/* FUN_004733e4 (0x4733E4): runs FUN_001fd148 on the skeleton at +0x1FC and FUN_001fdb54 on +0x12B0, then releases the
 * model at +0x12A8. Written from the game's code. */
#include "global.h"

typedef struct Unk4733E4 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x4];
    /* 0x01FC */ SkelAnime skelAnime;
    /* 0x0288 */ char unk_288[0x1020];
    /* 0x12A8 */ void* model;
    /* 0x12AC */ char unk_12AC[0x4];
    /* 0x12B0 */ char unk_12B0[4];
} Unk4733E4;

extern "C" {

void FUN_001fdb54(void* arg);              // 0x1FDB54
char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8

void FUN_004733e4(Unk4733E4* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_12B0);
    FUN_0020b8b8(FUN_001f1398(), self->model);
    self->model = NULL;
}
}
