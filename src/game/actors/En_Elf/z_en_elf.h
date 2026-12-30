// Tatl and the fairies. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Elf/z_en_elf.h, as
// far as it is used. The names after an offset are mm's: its unk_264 is at 0x5F0 in MM3D.
#ifndef MM3D_Z_EN_ELF_H
#define MM3D_Z_EN_ELF_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnElf;

typedef void (*EnElfUnkFunc)(struct EnElf*, PlayState*);
typedef void (*EnElfActionFunc)(struct EnElf*, PlayState*);

#define FAIRY_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define FAIRY_GET_BOOL_PARAM(thisx) ((thisx)->params & 0x100)
#define FAIRY_GET_COLLECTIBLE_FLAG(thisx) (((thisx)->params & 0xFE00) >> 9)

typedef enum FairyType {
    /* 0x0 */ FAIRY_TYPE_0,
    /* 0x1 */ FAIRY_TYPE_1,
    /* 0x2 */ FAIRY_TYPE_2,
    /* 0x3 */ FAIRY_TYPE_3,
    /* 0x4 */ FAIRY_TYPE_4,
    /* 0x5 */ FAIRY_TYPE_5,
    /* 0x6 */ FAIRY_TYPE_6,
    /* 0x7 */ FAIRY_TYPE_7,
    /* 0x8 */ FAIRY_TYPE_8,
    /* 0x9 */ FAIRY_TYPE_9,
    /* 0xA */ FAIRY_TYPE_10
} FairyType;

typedef struct EnElf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk63A3B8 skelAnime;
    /* 0x258 */ char jointTable[0x168];
    /* 0x3C0 */ char morphTable[0x168];
    /* 0x528 */ struct Unk1F202C* samplers[2]; // FUN_004f9854 makes these six
    /* 0x530 */ class Unk79CEC0* lists[2];
    /* 0x538 */ struct Unk63C030* models[2];
    /* 0x540 */ f32 unk_540;
    /* 0x544 */ f32 unk_544;
    /* 0x548 */ Actor* unk_548;
    /* 0x54C */ u8 unk_54C;
    /* 0x54D */ char unk_54D[0x3];
    /* 0x550 */ Vec3s unk_550;
    /* 0x556 */ char unk_556[0x2];
    /* 0x558 */ Color_RGBAf innerColor;
    /* 0x568 */ Color_RGBAf outerColor;
    /* 0x578 */ LightInfo lightInfoGlow;
    /* 0x590 */ LightNode* lightNodeGlow;
    /* 0x594 */ LightInfo lightInfoNoGlow;
    /* 0x5AC */ LightNode* lightNodeNoGlow;
    /* 0x5B0 */ Vec3f unk_224;
    /* 0x5BC */ Actor* elfMsg;
    /* 0x5C0 */ Actor* unk_234;
    /* 0x5C4 */ f32 unk_238;
    /* 0x5C8 */ f32 unk_23C;
    /* 0x5CC */ f32 unk_240;
    /* 0x5D0 */ s16 unk_244;
    /* 0x5D2 */ s16 unk_246;
    /* 0x5D4 */ s16 unk_248;
    /* 0x5D6 */ s16 unk_24A;
    /* 0x5D8 */ s16 unk_24C;
    /* 0x5DA */ char unk_5DA[0x2];
    /* 0x5DC */ f32 unk_250;
    /* 0x5E0 */ f32 unk_254;
    /* 0x5E4 */ s16 unk_258;
    /* 0x5E6 */ char unk_5E6[0x2];
    /* 0x5E8 */ s16 unk_25C;
    /* 0x5EA */ s16 disappearTimer;
    /* 0x5EC */ s16 collectibleFlag;
    /* 0x5EE */ u16 fairyFlags;
    /* 0x5F0 */ u16 unk_264;
    /* 0x5F2 */ u8 unk_268;
    /* 0x5F3 */ u8 unk_269;
    /* 0x5F4 */ EnElfUnkFunc unk_26C;
    /* 0x5F8 */ EnElfActionFunc actionFunc;
} EnElf; // size = 0x5FC (at least)

static inline void EnElf_SetupAction(EnElf* self, EnElfActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

// The object at 0x7891D8, as far as EnElf_Init uses it.
typedef struct Unk7891D8 {
    /* 0x00 */ char unk_00[0xEA];
    /* 0xEA */ u16 textId; // what QuestHint_GetTatlTextId last gave: another value restarts tatlTimer
} Unk7891D8;

extern Unk7891D8 D_007891D8;

void EnElf_Init(Actor* thisx, PlayState* play);
void FUN_00285840(EnElf* self, PlayState* play);             // 0x285840: an action, type 0's
void FUN_002864f4(EnElf* self, PlayState* play);             // 0x2864F4: an action, type 3's
void FUN_002ac780(EnElf* self, PlayState* play);             // 0x2AC780: an action, type 1's
void FUN_002cea54(EnElf* self, PlayState* play);             // 0x2CEA54: the action set where mm sets func_8088DD34
void FUN_003337f8(EnElf* self, PlayState* play);             // 0x3337F8: mm's func_8088CC48 at EnElf_Init's calls
void FUN_00343714(EnElf* self, PlayState* play);             // 0x343714: an action, type 5's
void FUN_003de148(EnElf* self, PlayState* play);             // 0x3DE148: mm's func_8088D504
void FUN_003ed39c(EnElf* self, PlayState* play);             // 0x3ED39C: mm's func_8088C920
void FUN_0040e4cc(EnElf* self, PlayState* play);             // 0x40E4CC: mm's func_8088D3EC
void FUN_00412090(EnElf* self, PlayState* play);             // 0x412090: mm's func_8088C858
void FUN_0043d6e4(EnElf* self, PlayState* play);             // 0x43D6E4: mm's func_8088D470
void FUN_0047b16c(Actor* thisx, PlayState* play);            // 0x47B16C: type 0's update
void FUN_0049c7ec(EnElf* self, s32 arg1);                    // 0x49C7EC: mm's func_8088C51C at EnElf_Init's calls
void FUN_00580ac4(EnElf* self, PlayState* play);             // 0x580AC4: an action, type 4's
void func_8088C9CC(EnElf* self, PlayState* play);            // 0x411328
void func_8088D660(EnElf* self, Vec3f* targetPos, f32 arg2); // 0x2F199C
void func_8088D7F8(EnElf* self, Vec3f* targetPos);           // 0x331D10
void func_8088F5F4(EnElf* self, PlayState* play, s32 sparkleLife); // 0x3F9320

#ifdef __cplusplus
}
#endif

#endif
