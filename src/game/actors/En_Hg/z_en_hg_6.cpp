/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hg/z_en_hg.c.
 * EnHg_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the skeleton comes from the object's archive, two of its limbs are hidden, and
// gravity is set before the health (0x2DF734). 10 words off: the registers of
// the flag and of the constants 0 and 1 (0x2DF6D0, 0x2DF724).
static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT0,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 18, 46, 0, { 0, 0, 0 } },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x1),
    /* Deku Stick     */ DMG_ENTRY(1, 0xD),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0xF),
    /* Zora boomerang */ DMG_ENTRY(3, 0xC),
    /* Normal arrow   */ DMG_ENTRY(3, 0xC),
    /* UNK_DMG_0x06   */ DMG_ENTRY(2, 0xF),
    /* Hookshot       */ DMG_ENTRY(0, 0x1),
    /* Goron punch    */ DMG_ENTRY(2, 0xF),
    /* Sword          */ DMG_ENTRY(1, 0xF),
    /* Goron pound    */ DMG_ENTRY(1, 0xF),
    /* Fire arrow     */ DMG_ENTRY(3, 0x2),
    /* Ice arrow      */ DMG_ENTRY(3, 0x3),
    /* Light arrow    */ DMG_ENTRY(1, 0x4),
    /* Goron spikes   */ DMG_ENTRY(2, 0xF),
    /* Deku spin      */ DMG_ENTRY(0, 0x1),
    /* Deku bubble    */ DMG_ENTRY(1, 0xD),
    /* Deku launch    */ DMG_ENTRY(2, 0xF),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
    /* Zora barrier   */ DMG_ENTRY(0, 0x0),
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

static CollisionCheckInfoInit2 sColChkInfoInit2 = {
    0, 0, 0, 0, 0x80,
};

static void EnHg_SetupWait(EnHg* self) {
    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_IDLE);
    self->actionFunc = EnHg_Wait;
}

void EnHg_Init(Actor* thisx, PlayState* play) {
    EnHg* self = (EnHg*)thisx;
    s16 csId = self->actor.csId;
    s32 i;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 36.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)4, self->jointTable, self->morphTable, PAMELAS_FATHER_GIBDO_LIMB_MAX);
    FUN_0021aa14(self->skelAnime.model, 0);
    FUN_0021aa14(self->skelAnime.model, 1);
    self->actor.unk_020[0] |= 8;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit2);
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_75_20) || CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE)) {
        Actor_Kill(&self->actor);
    }
    self->actor.attentionRangeType = ATTENTION_RANGE_1;
    self->actor.gravity = -1.0f;
    self->actor.colChkInfo.health = 0;
    for (i = 0; i < ARRAY_COUNT(self->csIdList); i++) {
        if (csId == CS_ID_NONE) {
            break;
        }
        self->csIdList[i] = csId;
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }
    EnHg_SetupWait(self);
}
#endif
}
