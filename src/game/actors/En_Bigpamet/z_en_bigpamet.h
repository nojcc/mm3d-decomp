// The Snapper, the shell the Gekko rides. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BIGPAMET_H
#define MM3D_Z_EN_BIGPAMET_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBigpamet;

typedef void (*EnBigpametActionFunc)(struct EnBigpamet*, PlayState*);

typedef struct EnBigpametUnkStruct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ Vec3s unk_18;
    /* 0x20 */ f32 unk_20;
} EnBigpametUnkStruct; // size = 0x24

typedef struct EnBigpamet {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime snapperSkelAnime;
    /* 0x284 */ char unk_284[0x478];
    /* 0x6FC */ SkelAnime spikedSnapperSkelAnime;
    /* 0x788 */ char unk_788[0x138];
    /* 0x8C0 */ void* unk_8C0[10]; // MM3D's models of the ten pieces
    /* 0x8E8 */ FaceAnimations faceAnims;
    /* 0xAD8 */ char unk_AD8[0x1F0];
    /* 0xCC8 */ EnBigpametActionFunc actionFunc;
    /* 0xCCC */ u8 unk_CCC;
    /* 0xCCD */ char unk_CCD[0x1];
    /* 0xCCE */ s16 unk_29E; // mm's name, after its offset there
    /* 0xCD0 */ char unk_CD0[0x2];
    /* 0xCD2 */ s16 unk_2A2;
    /* 0xCD4 */ f32 unk_CD4; // mm's unk_2A4
    /* 0xCD8 */ f32 unk_CD8; // mm's unk_2A8
    /* 0xCDC */ f32 unk_2AC; // mm's name, after its offset there
    /* 0xCE0 */ ColliderCylinder collider;
    /* 0xD38 */ EnBigpametUnkStruct unk_D38[10]; // mm's unk_308
} EnBigpamet;

#define NA_SE_EN_PAMET_CUTTER_ON 0x1000593 // SFX_FLAG folded in

void func_80A28A98(EnBigpamet* self, PlayState* play);                                // 0x2C3264
void func_80A28E40(EnBigpamet* self);                                                 // 0x444010
void func_80A2844C(EnBigpamet* self, PlayState* play);                                // 0x560A0C
void func_80A2855C(EnBigpamet* self, PlayState* play);                                // 0x2A5E20
void func_80A2866C(EnBigpamet* self, PlayState* play);                                // 0x305ED4
void func_80A2966C(Actor* thisx, PlayState* play);                                    // 0x4F4000
void func_80A292A8(EnBigpamet* self, PlayState* play);                                // 0x43C44C
s32 EnBigpamet_OverrideLimbDraw1(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x4C14B4
void EnBigpamet_PostLimbDraw1(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);    // 0x4C15B0
void func_80A27970(EnBigpamet* self, PlayState* play);                                // 0x4FE624
void func_80A283A0(EnBigpamet* self, PlayState* play);                                // 0x443900
void func_80A28E98(EnBigpamet* self, PlayState* play);                                // 0x33B35C
void func_80A282C8(EnBigpamet* self, PlayState* play);                                // 0x336154
void func_80A27DD8(EnBigpamet* self, PlayState* play);                                // 0x4F714C
void func_80A27FE8(EnBigpamet* self, PlayState* play);                                // 0x40D424
void func_80A28D0C(EnBigpamet* self, PlayState* play);                                // 0x279834
void func_80A28DC0(EnBigpamet* self, PlayState* play);                                // 0x37F4E8
void func_80A28EE8(EnBigpamet* self, PlayState* play);                                // 0x550748

// mm's EnPametfrog states: the snapper writes them to its parent's params.
typedef enum EnPametfrogParam {
    /* 0 */ GEKKO_PRE_SNAPPER,
    /* 1 */ GEKKO_GET_SNAPPER,
    /* 2 */ GEKKO_INIT_SNAPPER,
    /* 3 */ GEKKO_ON_SNAPPER,
    /* 4 */ GEKKO_REAR_ON_SNAPPER,
    /* 5 */ GEKKO_CUTSCENE,
    /* 6 */ GEKKO_FALL_OFF_SNAPPER,
    /* 7 */ GEKKO_RETURN_TO_SNAPPER,
    /* 8 */ GEKKO_JUMP_ON_SNAPPER,
    /* 9 */ GEKKO_DEFEAT
} EnPametfrogParam;

void FUN_00273440(EnBigpamet* self, PlayState* play); // 0x273440
void func_80A284E4(EnBigpamet* self);                 // 0x3BC0EC

#ifdef __cplusplus
}
#endif

#endif
