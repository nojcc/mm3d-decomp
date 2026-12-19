// Tijo, the Indigo-Go’s drummer. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zod/z_en_zod.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOD_H
#define MM3D_Z_EN_ZOD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnZodAnimation {
    /* -1 */ ENZOD_ANIM_NONE = -1,
    /*  0 */ ENZOD_ANIM_PLAYING_VIVACE,
    /*  1 */ ENZOD_ANIM_READY_TO_PLAY,
    /*  2 */ ENZOD_ANIM_ARMS_FOLDED,
    /*  3 */ ENZOD_ANIM_PLAYING_LENTO,
    /*  4 */ ENZOD_ANIM_PLAYING_ANDANTINO,
    /*  5 */ ENZOD_ANIM_MAX
} EnZodAnimation;

#define WEEKEVENTREG_78_20 PACK_WEEKEVENTREG_FLAG(78, 0x20)
#define WEEKEVENTREG_79_01 PACK_WEEKEVENTREG_FLAG(79, 0x01)

#define CS_CMD_ACTOR_CUE_515 515

struct EnZod;

typedef void (*EnZodActionFunc)(struct EnZod*, PlayState*);

typedef struct EnZod {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xA74];
    /* 0xCFC */ s16 curAnimIndex;
    /* 0xCFE */ s16 nextAnimIndex;
    /* 0xD00 */ char unk_D00[0x3E];
    /* 0xD3E */ s16 fogNear;
    /* 0xD40 */ EnZodActionFunc actionFunc;
} EnZod;

void EnZod_ChangeAnim(EnZod* self, s16 nextAnimIndex, u8 animMode); // 0x3EDC3C
void EnZod_UpdateAnimation(EnZod* self);                            // 0x247E38
void func_80BAFB84(EnZod* self, PlayState* play);                   // 0x282FBC
void EnZod_SetupRehearse(EnZod* self, PlayState* play);             // 0x2837A8
void func_80BAFDB4(EnZod* self, PlayState* play);                   // 0x2838A0
void func_80BAFE34(EnZod* self, PlayState* play);                   // 0x259400
void func_80BAFF14(EnZod* self, PlayState* play);                   // 0x576A74

#ifdef __cplusplus
}
#endif

#endif
