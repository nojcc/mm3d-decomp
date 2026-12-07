// Kafei. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Test3/z_en_test3.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TEST3_H
#define MM3D_Z_EN_TEST3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTest3;

typedef void (*EnTest3ActionFunc)(struct EnTest3*, PlayState*);

typedef struct EnTest3SpeakData {
    /* 0x0 */ s8 msgAction;
    /* 0x1 */ s8 unk_1;
    /* 0x2 */ u16 textId;
} EnTest3SpeakData; // size = 0x4

// Kafei, a player of his own; MM3D's offsets.
typedef struct EnTest3 {
    /* 0x00000 */ Player player;
    /* 0x11E3C */ char unk_11E3C[0xE7C];
    /* 0x12CB8 */ EnTest3SpeakData* speakData;
    /* 0x12CBC */ char unk_12CBC[0xC];
    /* 0x12CC8 */ u8 scheduleResult; // KAFEI_SCH_*
    /* 0x12CC9 */ char unk_12CC9[0x1];
    /* 0x12CCA */ s16 bellTimer;
    /* 0x12CCC */ char unk_12CCC[0x8];
    /* 0x12CD4 */ EnTest3ActionFunc mainActionFunc;
} EnTest3;

#define KAFEI_SCH_NONE 0

// MM3D's Bombers' Notebook event ids for mm's events of these names.
#define BOMBERS_NOTEBOOK_EVENT_MET_KAFEI 2
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_PENDANT_OF_MEMORIES 35

extern EnTest3SpeakData sEnTest3SpeakData[]; // 0x006855CC, mm's sSpeakData

void EnTest3_Action_HandleTalk(EnTest3* self, PlayState* play);  // 0x586228
void EnTest3_Action_GivePendant(EnTest3* self, PlayState* play); // 0x46E854

#ifdef __cplusplus
}
#endif

#endif
