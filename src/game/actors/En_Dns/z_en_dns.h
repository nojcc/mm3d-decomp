// The King's chamber Deku guards. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dns/z_en_dns.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNS_H
#define MM3D_Z_EN_DNS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENDNS_GET_4000(thisx) ((thisx)->params & 0x4000)

#define WEEKEVENTREG_23_20 PACK_WEEKEVENTREG_FLAG(23, 0x20)

#define EVENTINF_15 0x15
#define EVENTINF_16 0x16
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))

struct EnDns;

typedef void (*EnDnsActionFunc)(struct EnDns*, PlayState*);

typedef enum EnDnsAnimation {
    /* -1 */ EN_DNS_ANIM_NONE = -1,
    /*  0 */ EN_DNS_ANIM_IDLE,
    /*  1 */ EN_DNS_ANIM_IDLE_MORPH,
    /*  2 */ EN_DNS_ANIM_WALK,
    /*  3 */ EN_DNS_ANIM_WALK_MORPH,
    /*  4 */ EN_DNS_ANIM_SURPRISE_START,
    /*  5 */ EN_DNS_ANIM_SURPRISE_LOOP,
    /*  6 */ EN_DNS_ANIM_RUN_START,
    /*  7 */ EN_DNS_ANIM_RUN_LOOP,
    /*  8 */ EN_DNS_ANIM_DANCE,
    /*  9 */ EN_DNS_ANIM_FLIP,
    /* 10 */ EN_DNS_ANIM_MAX
} EnDnsAnimation;

typedef struct EnDns {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x670];
    /* 0x8F0 */ EnDnsActionFunc actionFunc;
    /* 0x8F4 */ char unk_8F4[0x76];
    /* 0x96A */ u16 unk_2C6;
    /* 0x96C */ char unk_96C[0x8];
    /* 0x974 */ s16 unk_2D0;
    /* 0x976 */ s16 unk_2D2;
    /* 0x978 */ s16 unk_2D4;
    /* 0x97A */ s16 unk_2D6;
    /* 0x97C */ s16 unk_2D8;
    /* 0x97E */ char unk_97E[0x12];
    /* 0x990 */ f32 unk_2EC;
    /* 0x994 */ char unk_994[0x4];
    /* 0x998 */ MsgScriptCallback msgScriptCallback;
    /* 0x99C */ s32 animIndex;
} EnDns;

extern AnimationInfoS sEnDnsAnimationInfo[]; // 0x00674374, mm's sAnimationInfo

s32 EnDns_ChangeAnim(EnDns* self, s32 animIndex);        // 0x2B4FA4
s32 func_8092CE38(EnDns* self);                          // 0x2F2CA4
void EnDns_DoNothing(EnDns* self, PlayState* play);      // 0x52CCE8
void func_8092D330(EnDns* self, PlayState* play);        // 0x52CB54
s32 func_8092CCEC(struct Actor* thisx, PlayState* play); // 0x26E0EC

#ifdef __cplusplus
}
#endif

#endif
