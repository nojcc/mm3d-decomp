// The graphics events at 0x6A3E14: a function and its argument for each. Before them, a flag and the ends of the list
// FUN_001542a4 keeps in order.
#ifndef MM3D_UNK_6A3E14_H
#define MM3D_UNK_6A3E14_H

#include "global.h"

typedef struct Unk6A3E14Node {
    /* 0x00 */ struct Unk6A3E14Node* prev;
    /* 0x04 */ struct Unk6A3E14Node* next;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ s32 unk_10; // the list is in order of this
} Unk6A3E14Node;

typedef void (*Unk6A3E14Func)(void* arg);

typedef struct Unk6A3E14 {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ Unk6A3E14Node* head;
    /* 0x08 */ Unk6A3E14Node* tail;
    /* 0x0C */ Unk6A3E14Func funcs[16];
    /* 0x4C */ void* args[16];
} Unk6A3E14;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6A3E14 D_006A3E14;

void FUN_00123770(Unk6A3E14Func func, void* arg); // 0x123770
void FUN_00123838(Unk6A3E14Func func, void* arg); // 0x123838

#ifdef __cplusplus
}
#endif

#endif
