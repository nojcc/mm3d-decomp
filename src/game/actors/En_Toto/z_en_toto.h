// Toto, the Gorman troupe's manager. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Toto/z_en_toto.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TOTO_H
#define MM3D_Z_EN_TOTO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTotoSpeakData {
    /* 0x0 */ u8 talkActionIndex;
    /* 0x1 */ u8 arg; // Used for various functions, including as a timer
    /* 0x2 */ u16 textId;
} EnTotoSpeakData; // size = 0x4

typedef struct EnToto {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x7D5];
    /* 0x9CD */ u8 timer;
    /* 0x9CE */ s8 csId;
    /* 0x9CF */ char unk_9CF[0x5];
    /* 0x9D4 */ EnTotoSpeakData* speakData;
} EnToto;

#ifdef __cplusplus
}
#endif

#endif
