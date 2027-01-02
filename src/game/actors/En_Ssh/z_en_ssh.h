// The Swamp Spider House's cursed man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ssh/z_en_ssh.h, at MM3D's offsets, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SSH_H
#define MM3D_Z_EN_SSH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSsh;

typedef void (*EnSshActionFunc)(struct EnSsh*, PlayState*);

#define SSH_ANIM_UP 1
#define SSH_ANIM_WAIT 2
#define SSH_ANIM_LAND 3
#define SSH_ANIM_DROP 4

#define SSH_STATE_GROUND_START (1 << 2)

typedef struct EnSsh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x5B0];
    /* 0x834 */ EnSshActionFunc actionFunc;
    /* 0x838 */ char unk_838[0x284];
    /* 0xABC */ s16 unkTimer;
    /* 0xABE */ char unk_ABE[0x6];
    /* 0xAC4 */ s16 sfxTimer; // mm's name
    /* 0xAC6 */ char unk_AC6[0x2];
    /* 0xAC8 */ s16 animTimer;
    /* 0xACA */ char unk_ACA[0xA];
    /* 0xAD4 */ f32 floorHeightOffset;
    /* 0xAD8 */ char unk_AD8[0x86];
    /* 0xB5E */ u16 stateFlags; // mm's name
} EnSsh;

f32 FUN_00388e84(EnSsh* self, s32 animIndex);    // 0x388E84: called where mm calls EnSsh_ChangeAnim
s32 FUN_003c24e4(EnSsh* self, PlayState* play);  // 0x3C24E4: called where mm calls EnSsh_IsCloseToLink
void FUN_00260fb8(EnSsh* self, PlayState* play); // 0x260FB8: the action set where mm sets EnSsh_Drop
void FUN_00346dd4(EnSsh* self, PlayState* play); // 0x346DD4: the action set where mm sets EnSsh_Idle
void EnSsh_Land(EnSsh* self, PlayState* play);   // 0x2B15F8
void EnSsh_Wait(EnSsh* self, PlayState* play);   // 0x2D3C94
void FUN_00346ce4(EnSsh* self, PlayState* play); // 0x346CE4: the action set where mm sets EnSsh_Talk
void FUN_005925f0(EnSsh* self, PlayState* play); // 0x5925F0: the action set where mm sets EnSsh_Return

// 0x317048, mm's EnSsh_Start
void FUN_00317048(EnSsh* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
