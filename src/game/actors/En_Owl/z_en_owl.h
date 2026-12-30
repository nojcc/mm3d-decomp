// Kaepora Gaebora, the owl. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Owl/z_en_owl.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OWL_H
#define MM3D_Z_EN_OWL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOwl;

typedef void (*EnOwlActionFunc)(struct EnOwl*, PlayState*);
typedef void (*EnOwlFunc)(struct EnOwl*);

typedef struct EnOwl {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x58];
    /* 0x0250 */ SkelAnime skelAnimeFlying;
    /* 0x02DC */ char unk_2DC[0x1104];
    /* 0x13E0 */ SkelAnime* curSkelAnime; // the active one
    /* 0x13E4 */ Model* unk_13E4;         // the feather's (0x326C3C)
                                          // From here on mm's names, after the fields' offsets there.
    /* 0x13E8 */ s16 unk_3D8;
    /* 0x13EA */ s16 unk_3DA;
    /* 0x13EC */ s16 unk_3DC;
    /* 0x13EE */ s16 unk_3DE;
    /* 0x13F0 */ s16 eyeTexIndex;
    /* 0x13F2 */ s16 blinkTimer;
    /* 0x13F4 */ char unk_13F4[0x4];
    /* 0x13F8 */ u16 actionFlags;
    /* 0x13FA */ s16 unk_3EA; // mm's name, after its offset there
    /* 0x13FC */ s16 unk_3EC;
    /* 0x13FE */ char unk_13FE[0x2];
    /* 0x1400 */ f32 unk_3F0;
    /* 0x1404 */ char unk_1404[0x1C];
    /* 0x1420 */ EnOwlActionFunc actionFunc;
    /* 0x1424 */ EnOwlFunc unk_414; // mm's name, after its offset there
} EnOwl;                            // size = 0x1428

// mm's
#define ENOWL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define ENOWL_SWITCH_FLAG_NONE 0x7F

typedef enum EnOwlMessageChoice {
    /* 0 */ OWL_REPEAT,
    /* 1 */ OWL_OK
} EnOwlMessageChoice;

void FUN_002d0b9c(EnOwl* self, PlayState* play);  // 0x2D0B9C: mm's func_8095C1C8
void FUN_003c1a0c(EnOwl* self);                   // 0x3C1A0C: mm's func_8095C484
void func_8095AE00(EnOwl* self, PlayState* play); // 0x289178
void func_8095ABF0(EnOwl* self, PlayState* play); // 0x54509C
void func_8095B1E4(EnOwl* self, PlayState* play); // 0x2D32C0
void func_8095B254(EnOwl* self, PlayState* play); // 0x2AEA10
void FUN_0037837c(EnOwl* self);                   // 0x37837C: mm's func_8095C258
void FUN_00411e94(EnOwl* self);                   // 0x411E94: mm's func_8095C328
void FUN_004b9d20(EnOwl* self, EnOwlActionFunc actionFunc, EnOwlFunc unkFunc, SkelAnime* skelAnime, s32 animation,
                  f32 morphFrames);               // 0x4B9D20: mm's EnOwl_ChangeMode
void FUN_004e0434(EnOwl* self);                   // 0x4E0434: mm's func_8095B158
void func_8095B6C8(EnOwl* self, PlayState* play); // 0x38703C
void FUN_00315ddc(EnOwl* self, PlayState* play);  // 0x315DDC: mm's func_8095B650
void FUN_00418984(EnOwl* self, PlayState* play);  // 0x418984: mm's func_8095B480

#ifdef __cplusplus
}
#endif

#endif
