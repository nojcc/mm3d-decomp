/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * func_80B726B4, and EnRailSkb_Init (NON_MATCHING), whose static comes before func_80B726B4's in the game's data
 * (0x682204, 0x682208). `this` is `self`, and mm's static vector is built on first use, so it is Vec3fCtor (0x4EAACC).
 * EnRailSkb_Init (0x4308C0) has func_80B708C0 and func_80B70FA0 inlined, and a nop where the linker removed
 * Lib_SegmentedToVirtual (0x4308EC). MM3D's: the skeleton comes from its object's archive with 29 limbs (0x430A54 to
 * 0x430AD4), actor.unk_020[0] |= 8 (0x430AD8), the spheres are on limbs 28 and 0 (mm: 15 and 1), the second 1200 along
 * the limb (mm: 0; 0x68242C), and the animation table has three entries more than mm's, names the animations by number
 * and plays ENRAILSKB_ANIM_12 at 1.5 (mm: 1.0; 0x682340). Calls that take the whole actor take thisx. The unused pad is
 * mm's (z_en_rail_skb.c:285). */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

AnimationInfo sEnRailSkbAnimationInfo[] = {
    { 7, 0.96f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },      { 6, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -1.0f },
    { 3, 0.6f, 0.0f, 0.0f, ANIMMODE_ONCE_INTERP, 4.0f }, { 5, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -4.0f },
    { 4, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -4.0f },       { 8, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },
    { 9, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },       { 2, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },
    { 12, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -8.0f },      { 12, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -16.0f },
    { 5, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -8.0f },       { 1, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -8.0f },
    { 0, 1.5f, 0.0f, 0.0f, ANIMMODE_LOOP, -8.0f },       { 10, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, 0.0f },
    { 11, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 0.0f },       { 3, 0.6f, 0.0f, 0.0f, ANIMMODE_ONCE_INTERP, 0.0f },
};

static ColliderJntSphElementInit sJntSphElementsInit[2] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x00, 0x04 },
            { 0x00000000, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_NORMAL,
            ACELEM_NONE,
            OCELEM_NONE,
        },
        { 28, { { 0, 0, 0 }, 10 }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0x00000000, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON | ACELEM_HOOKABLE,
            OCELEM_ON,
        },
        { 0, { { 0, 0, 1200 }, 20 }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HIT6,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static CollisionCheckInfoInit2 sColChkInfoInit = { 2, 0, 0, 0, MASS_IMMOVABLE };

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x1),
    /* Deku Stick     */ DMG_ENTRY(1, 0xD),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0xF),
    /* Zora boomerang */ DMG_ENTRY(3, 0xC),
    /* Normal arrow   */ DMG_ENTRY(3, 0xC),
    /* UNK_DMG_0x06   */ DMG_ENTRY(2, 0xF),
    /* Hookshot       */ DMG_ENTRY(1, 0x1),
    /* Goron punch    */ DMG_ENTRY(2, 0xF),
    /* Sword          */ DMG_ENTRY(1, 0xF),
    /* Goron pound    */ DMG_ENTRY(1, 0xF),
    /* Fire arrow     */ DMG_ENTRY(3, 0x2),
    /* Ice arrow      */ DMG_ENTRY(3, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0xF),
    /* Deku spin      */ DMG_ENTRY(0, 0x1),
    /* Deku bubble    */ DMG_ENTRY(1, 0xD),
    /* Deku launch    */ DMG_ENTRY(2, 0xF),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
    /* Zora barrier   */ DMG_ENTRY(0, 0xB),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0xF),
    /* Zora punch     */ DMG_ENTRY(1, 0xF),
    /* Spin attack    */ DMG_ENTRY(1, 0xF),
    /* Sword beam     */ DMG_ENTRY(2, 0x0),
    /* Normal Roll    */ DMG_ENTRY(4, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0xF),
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(lockOnArrowOffset, 2000, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -2000, ICHAIN_STOP),
};

#ifdef NON_MATCHING
static void func_80B708C0(EnRailSkb* self, PlayState* play) {
    static s32 D_80B7348C = 0;
    Path* path = &play->setupPathList[ENRAILSKB_GET_PATH_INDEX(&self->actor)];
    Vec3f sp70;
    s32 phi_a3;

    self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    self->unk_2E0 = D_80B7348C;
    self->unk_2E8 = path->count;

    if (D_80B7348C == 0) {
        s32 i;

        for (i = 1; (i < self->unk_2E8) && (i < 10); i++) {
            D_80B7348C++;
            Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_RAIL_SKB, 0.0f, 0.0f, 0.0f, 0, 0, 0,
                               self->actor.params);
        }
        D_80B7348C = 0;
    }

    self->actor.world.pos.x = self->pathPoints[self->unk_2E0].x;
    self->actor.world.pos.y = self->pathPoints[self->unk_2E0].y;
    self->actor.world.pos.z = self->pathPoints[self->unk_2E0].z;

    if (self->unk_2E0 < (self->unk_2E8 - 1)) {
        phi_a3 = self->unk_2E0 + 1;
    } else {
        phi_a3 = 0;
    }

    sp70.x = self->pathPoints[phi_a3].x;
    sp70.y = self->pathPoints[phi_a3].y;
    sp70.z = self->pathPoints[phi_a3].z;

    self->actor.world.rot.y = self->actor.shape.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &sp70);
}

// The object slot's index in the inlined Actor_GetObjectZARInfo takes other registers, in another order (0x430A60 to
// 0x430A6C).
void EnRailSkb_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnRailSkb* self = (EnRailSkb*)thisx;

    func_80B708C0(self, play);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 36.0f);
    self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 7, self->jointTable, self->morphTable, STALCHILD_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    Collider_InitJntSph(play, &self->collider);
    Collider_SetJntSph(play, &self->collider, thisx, &sJntSphInit, self->colliderElements);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);

    if (Flags_GetSwitch(play, ENRAILSKB_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(thisx);
    }

    Actor_ProcessInitChain(thisx, sInitChain);
    self->actor.speed = 1.6f;
    self->actor.hintId = TATL_HINT_ID_STALCHILD;
    self->unk_3F2 = 0;
    self->unk_2E4 = -1;
    self->unk_3FC = 0;
    self->unk_3FA = 0;
    self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    self->unk_3FE = 0;

    if (self->actor.parent == NULL) {
        self->unk_3F4 = 1;
        self->unk_3F6 = 1;
        self->unk_3F8 = 0;
    }

    if ((play->sceneNum == SCENE_BOTI) && (gCommonData.sceneLayer == 1) && (play->csCtx.scriptIndex == 0)) {
        self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    }

    func_80B70FA0(self);
}
#endif

void func_80B726B4(EnRailSkb* self, PlayState* play) {
    static Color_RGBA8 D_80B734B0 = { 170, 255, 255, 255 };
    static Color_RGBA8 D_80B734B4 = { 200, 200, 255, 255 };
    static Vec3fCtor D_80B734B8(0.0f, -1.0f, 0.0f);
    Vec3f sp84;
    s32 i;
    s32 bodyPartsCount;
    s16 yaw;

    if (self->unk_402 & 2) {
        bodyPartsCount = ENRAILSKB_BODYPART_MAX - 1;
    } else {
        bodyPartsCount = ENRAILSKB_BODYPART_MAX;
    }

    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EV_ICE_BROKEN);

    for (i = 0; i < bodyPartsCount; i++) {
        yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->bodyPartsPos[i]);

        sp84.x = Math_SinS(yaw) * 3.0f;
        sp84.z = Math_CosS(yaw) * 3.0f;
        sp84.y = (Rand_ZeroOne() * 4.0f) + 4.0f;

        EffectSsEnIce_Spawn(play, &self->bodyPartsPos[i], 0.6f, &sp84, &D_80B734B8, &D_80B734B0, &D_80B734B4, 30);
    }
}
}
