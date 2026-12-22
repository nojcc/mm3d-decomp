/* armcc 5.04 b82 matched TU. */
/* FUN_0038ddec (0x38DDEC): releases the model at +0x614 with FUN_0020b8b8 and clears it. FUN_003a3410 (0x3A3410):
 * releases the model at +0xE2C with FUN_0020b8b8 and clears it. FUN_0040a040 (0x40A040): releases the model at
 * +0x1F8 with FUN_0020b8b8 and clears it. FUN_0034f82c (0x34F82C): releases the model at +0x23C with FUN_0020b8b8,
 * clears it, then calls FUN_00511728 on +0x238. Written from the game's code. */
#include "global.h"

typedef struct Unk38DDEC {
    /* 0x0 */ char unk_0[0x614];
    /* 0x614 */ void* unk_614;
} Unk38DDEC;

typedef struct Unk3A3410 {
    /* 0x0 */ char unk_0[0xE2C];
    /* 0xE2C */ void* unk_E2C;
} Unk3A3410;

typedef struct Unk40A040 {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ void* unk_1F8;
} Unk40A040;

typedef struct Unk34F82C {
    /* 0x0 */ char unk_0[0x238];
    /* 0x238 */ char unk_238[4];
    /* 0x23C */ void* model;
} Unk34F82C;

extern "C" {

char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8

void FUN_0038ddec(Unk38DDEC* self) {
    FUN_0020b8b8(FUN_001f1398(), self->unk_614);
    self->unk_614 = NULL;
}

char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8

void FUN_003a3410(Unk3A3410* self) {
    FUN_0020b8b8(FUN_001f1398(), self->unk_E2C);
    self->unk_E2C = NULL;
}

char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8

void FUN_0040a040(Unk40A040* self) {
    FUN_0020b8b8(FUN_001f1398(), self->unk_1F8);
    self->unk_1F8 = NULL;
}

char* FUN_001f1398(void);                  // 0x1F1398
void FUN_0020b8b8(char* mgr, void* model); // 0x20B8B8
void FUN_00511728(char* arg);              // 0x511728

void FUN_0034f82c(Unk34F82C* self) {
    FUN_0020b8b8(FUN_001f1398(), self->model);
    self->model = NULL;
    FUN_00511728(self->unk_238);
}
}
