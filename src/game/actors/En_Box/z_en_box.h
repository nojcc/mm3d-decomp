// A treasure chest. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Box/z_en_box.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOX_H
#define MM3D_Z_EN_BOX_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnBoxType {
    /*  0 */ ENBOX_TYPE_BIG,
    /*  1 */ ENBOX_TYPE_BIG_ROOM_CLEAR,
    /*  2 */ ENBOX_TYPE_BIG_ORNATE,
    /*  3 */ ENBOX_TYPE_BIG_SWITCH_FLAG_FALL,
    /*  4 */ ENBOX_TYPE_BIG_INVISIBLE,
    /*  5 */ ENBOX_TYPE_SMALL,
    /*  6 */ ENBOX_TYPE_SMALL_INVISIBLE,
    /*  7 */ ENBOX_TYPE_SMALL_ROOM_CLEAR,
    /*  8 */ ENBOX_TYPE_SMALL_SWITCH_FLAG_FALL,
    /*  9 */ ENBOX_TYPE_BIG_SONG_ZELDAS_LULLABY,
    /* 10 */ ENBOX_TYPE_BIG_SONG_SUNS,
    /* 11 */ ENBOX_TYPE_BIG_SWITCH_FLAG,
    /* 12 */ ENBOX_TYPE_SMALL_SWITCH_FLAG
} EnBoxType;

struct EnBox;

typedef void (*EnBoxActionFunc)(struct EnBox*, PlayState*);

typedef struct EnBox {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ SkelAnime skelAnime;
    /* 0x29C */ s32 unk_1A0; // the N64 game's name, after its offset there
    /* 0x2A0 */ char unk_2A0[0x8];
    /* 0x2A8 */ EnBoxActionFunc actionFunc;
    /* 0x2AC */ char unk_2AC[0x13C];
    /* 0x3E8 */ u8 switchFlag;
    /* 0x3E9 */ u8 type; // EnBoxType
    /* 0x3EA */ char unk_3EA[0x2A];
    /* 0x414 */ s16 csId1;
    /* 0x416 */ char unk_416[0x2];
} EnBox;

void EnBox_Fall(EnBox* self, PlayState* play);              // 0x578114
void EnBox_FallOnSwitchFlag(EnBox* self, PlayState* play);  // 0x30E9E4
void EnBox_AppearSwitchFlag(EnBox* self, PlayState* play);  // 0x492114
void EnBox_AppearOnRoomClear(EnBox* self, PlayState* play); // 0x446430
void func_80868AFC(EnBox* self, PlayState* play);           // 0x344FB0

#ifdef __cplusplus
}
#endif

#endif
