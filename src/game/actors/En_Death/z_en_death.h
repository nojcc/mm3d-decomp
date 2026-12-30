// Gomess. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Death/z_en_death.h, as far as
// the functions in this tree read it.
#ifndef MM3D_Z_EN_DEATH_H
#define MM3D_Z_EN_DEATH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDeath;
struct EnMinideath;

typedef void (*EnDeathActionFunc)(struct EnDeath*, PlayState*);

// MM3D's offsets (EnMinideath_Intro1; the action function and camera fields from EnDeath_IntroCutscenePart2).
typedef struct EnDeath {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_0284[0x8A28];
    /* 0x8CAC */ EnDeathActionFunc actionFunc;
    /* 0x8CB0 */ u8 unk_8CB0; // FUN_00271f84 clears it
    /* 0x8CB1 */ char unk_8CB1[0x3];
    /* 0x8CB4 */ s8 numScytheAfterImages;
    /* 0x8CB5 */ u8 matAnimStep;
    /* 0x8CB6 */ u8 inEarlyIntro;
    /* 0x8CB7 */ char unk_8CB7[0x915];
    /* 0x95CC */ s16 floatTimer;
    /* 0x95CE */ s16 weaponColliderLastUpdateTime;
    /* 0x95D0 */ s16 actionTimer;
    /* 0x95D2 */ char unk_95D2[0x6];
    /* 0x95D8 */ s16 coreRotation;
    /* 0x95DA */ char unk_95DA[0x2];
    /* 0x95DC */ s16 camId;
    /* 0x95DE */ char unk_95DE[0xA];
    /* 0x95E8 */ f32 coreVelocity;
    /* 0x95EC */ f32 camEyeSpeed;
    /* 0x95F0 */ f32 camAtSpeed;
    /* 0x95F4 */ char unk_95F4[0x18];
    /* 0x960C */ Vec3f scytheWorldPos;
    /* 0x9618 */ char unk_9618[0xC];
    /* 0x9624 */ Vec3f camEyeTarget;
    /* 0x9630 */ Vec3f camAtTarget;
    /* 0x963C */ char unk_963C[0x678];
    /* 0x9CB4 */ struct EnMinideath* miniDeaths[15];
    /* 0x9CF0 */ char unk_9CF0[0x68];
    /* 0x9D58 */ u8 unk_9D58; // FUN_00271f84 clears its bit 0
    /* 0x9D59 */ char unk_9D59[0xD7];
    /* 0x9E30 */ ColliderTris weaponSpinningCollider;
} EnDeath;

void EnDeath_BatSwarm(EnDeath* self, PlayState* play);           // 0x54D030
void EnDeath_Dead(EnDeath* self, PlayState* play);               // 0x5394D0
void EnDeath_ApproachPlayer(EnDeath* self, PlayState* play);     // 0x53BB00
void FUN_0025197c(EnDeath* self, PlayState* play);               // 0x25197C
void EnDeath_StartBatSwarm(EnDeath* self, PlayState* play);      // 0x335904
void FUN_003bace0(EnDeath* self, PlayState* play);               // 0x3BACE0
void FUN_003bc470(EnDeath* self, PlayState* play);               // 0x3BC470
void EnDeath_SetupApproachPlayer(EnDeath* self);                 // 0x2C2F8C
void EnDeath_IntroCutscenePart4(EnDeath* self, PlayState* play); // 0x33D370
void FUN_003800e0(EnDeath* self, PlayState* play);               // 0x3800E0, mm's EnDeath_IntroCutscenePart5
void EnDeath_IntroCutscenePart3(EnDeath* self, PlayState* play); // 0x2C7B10
void EnDeath_UpdateCoreVelocityAndRotation(EnDeath* self);       // 0x4E6A7C
void EnDeath_UpdateSpinAttackTris(EnDeath* self);                // 0x40E5A4

#define EVENTINF_INTRO_CS_WATCHED_GOMESS 0x63
#define NA_SE_EN_DEATH_APPEAR 0x100071D // MM3D's id, with the flag folded in
#define NA_SE_EN_DEATH_VOICE 0x1000719

#ifdef __cplusplus
}
#endif

#endif
