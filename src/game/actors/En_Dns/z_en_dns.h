// The King's chamber Deku guards. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dns/z_en_dns.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNS_H
#define MM3D_Z_EN_DNS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KINGS_CHAMBER_DEKU_GUARD_LIMB_MAX 11

#define ENDNS_GET_4000(thisx) ((thisx)->params & 0x4000)
#define ENDNS_GET_8000(thisx) ((thisx)->params & 0x8000)

#define WEEKEVENTREG_09_80 PACK_WEEKEVENTREG_FLAG(9, 0x80)
#define WEEKEVENTREG_23_20 PACK_WEEKEVENTREG_FLAG(23, 0x20)

#define EVENTINF_15 0x15
#define EVENTINF_16 0x16
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))
#define CLEAR_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] &= (u8) ~(1 << ((flag) & 0xF)))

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
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[KINGS_CHAMBER_DEKU_GUARD_LIMB_MAX];
    /* 0x4C0 */ SkelJoint morphTable[KINGS_CHAMBER_DEKU_GUARD_LIMB_MAX];
    /* 0x6FC */ char faceAnims[0x1F0]; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0x8EC */ void* model;           // MM3D's: FUN_001f4fec's, the object's model 2
    /* 0x8F0 */ EnDnsActionFunc actionFunc;
    /* 0x8F4 */ ColliderCylinder collider;
    /* 0x94C */ char unk_94C[0x1E];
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
    /* 0x9A0 */ s32 unk_2FC;
} EnDns;

extern ColliderCylinderInit sEnDnsCylinderInit;      // 0x00674330, mm's sCylinderInit
extern CollisionCheckInfoInit2 sEnDnsColChkInfoInit; // 0x00674368, mm's sColChkInfoInit
extern AnimationInfoS sEnDnsAnimationInfo[];         // 0x00674374, mm's sAnimationInfo

s32 EnDns_ChangeAnim(EnDns* self, s32 animIndex);        // 0x2B4FA4
s32 func_8092CE38(EnDns* self);                          // 0x2F2CA4
void EnDns_DoNothing(EnDns* self, PlayState* play);      // 0x52CCE8
void func_8092D330(EnDns* self, PlayState* play);        // 0x52CB54
s32 func_8092CCEC(struct Actor* thisx, PlayState* play); // 0x26E0EC
void func_8092D1B8(EnDns* self, PlayState* play);        // 0x52CDFC

#ifdef __cplusplus
}
#endif

#endif
