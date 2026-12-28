/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dragon/z_en_dragon.c.
 * `this` is `self` in C++, as in zeldaret/oot3d.
 * EnDragon_Init: MM3D sets the skeleton up from the object's archive, has no lines for the elements' scale, radius and
 * centre, and stores scale before the mass, the action and the hint (0x3CD3BC), where mm stores it after them.
 * Calls that take the whole actor take thisx, where mm passes &this->actor to Collider_InitAndSetJntSph (0x3CD390).
 * FUN_0030bc30, mm's EnDragon_SetupRetreatOrIdle, which EnDragon_Init inlines: the animation is 6 when the action is
 * idle and 2 when it isn't (0x30BC3C), where mm always plays the idle one; the timer is 45 (mm 30: 20 to 30 frames a
 * second); and unk_2CC isn't set.
 * EnDragon_SpawnBubbles: the two vectors are built at run time (0x242010 to 0x242080), and basePos is passed as the
 * address of a copy (0x24210C; the caller's copy is at 0x54F798).
 * The elements' limbs, centres, radii and scales in sJntSphElementsInit are MM3D's.
 * FUN_003cd420 (mm's EnDragon_Destroy) also frees the skeleton (0x3CD43C). */
#include "game/actors/En_Dragon/z_en_dragon.h"

extern "C" {

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x0),
    /* Deku Stick     */ DMG_ENTRY(0, 0x0),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0xF),
    /* Zora boomerang */ DMG_ENTRY(1, 0xF),
    /* Normal arrow   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0x0),
    /* Goron punch    */ DMG_ENTRY(0, 0x0),
    /* Sword          */ DMG_ENTRY(0, 0x0),
    /* Goron pound    */ DMG_ENTRY(0, 0x0),
    /* Fire arrow     */ DMG_ENTRY(0, 0x0),
    /* Ice arrow      */ DMG_ENTRY(0, 0x0),
    /* Light arrow    */ DMG_ENTRY(0, 0x0),
    /* Goron spikes   */ DMG_ENTRY(0, 0x0),
    /* Deku spin      */ DMG_ENTRY(0, 0x0),
    /* Deku bubble    */ DMG_ENTRY(0, 0x0),
    /* Deku launch    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x0),
    /* Zora barrier   */ DMG_ENTRY(1, 0xF),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(0, 0x0),
    /* Zora punch     */ DMG_ENTRY(1, 0xF),
    /* Spin attack    */ DMG_ENTRY(0, 0x0),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0xF),
};

static ColliderJntSphElementInit sJntSphElementsInit[8] = {
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 12, { { 0.0f, 160.0f, 0.0f }, 160.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 11, { { 0.0f, 0.0f, 0.0f }, 160.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 9, { { 0.0f, 0.0f, 0.0f }, 160.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 8, { { 240.0f, 0.0f, 0.0f }, 120.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 8, { { -120.0f, 0.0f, 0.0f }, 100.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 7, { { 0.0f, 0.0f, 0.0f }, 80.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 6, { { 240.0f, 0.0f, 0.0f }, 80.0f }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK1,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 6, { { 0.0f, 0.0f, 0.0f }, 80.0f }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HIT6,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_PLAYER,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

void EnDragon_Init(Actor* thisx, PlayState* play) {
    EnDragon* self = (EnDragon*)thisx;

    self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 0, self->jointTable, self->morphTable, DEEP_PYTHON_LIMB_MAX);

    self->actor.colChkInfo.health = 4;
    self->actor.colChkInfo.damageTable = &sDamageTable;
    self->actor.attentionRangeType = ATTENTION_RANGE_10;
    Collider_InitAndSetJntSph(play, &self->collider, thisx, &sJntSphInit, self->colliderElements);

    self->pythonIndex = EN_DRAGON_GET_PYTHON_INDEX(&self->actor);
    self->scale = 0.5f;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->action = DEEP_PYTHON_ACTION_IDLE;
    self->actor.hintId = TATL_HINT_ID_DEEP_PYTHON;
    self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;

    FUN_0030bc30(self);
}

void FUN_0030bc30(EnDragon* self) {
    FUN_002f6dcc(self, (self->action == DEEP_PYTHON_ACTION_IDLE) ? 6 : 2);
    self->state = 0;
    self->hasGrabbedPlayer = false;
    self->grabTimer = 0;
    self->timer = 45;
    self->actionFunc = FUN_0056d4a4;
}
}

static Color_RGBA8 sBubblePrimColors[] = {
    { 255, 255, 255, 255 },
    { 150, 255, 255, 255 },
    { 100, 255, 255, 255 },
};

static Color_RGBA8 sBubbleEnvColors[] = {
    { 150, 150, 150, 0 },
    { 0, 100, 0, 255 },
    { 0, 0, 255, 255 },
};

void EnDragon_SpawnBubbles(EnDragon* self, PlayState* play, Vec3fArg basePos) {
    static Vec3fCtor sBubbleVelocity(0.0f, 0.0f, 0.0f);
    static Vec3fCtor sBubbleAccel(0.0f, 0.1f, 0.0f);
    s32 bubbleCount;
    s16 colorIndex;
    s16 scale;
    Vec3f bubblePos;
    s32 i;

    bubbleCount = (s32)Rand_CenteredFloat(5.0f) + 10;
    colorIndex = 0;
    if (self->action == DEEP_PYTHON_ACTION_DEAD) {
        colorIndex = 1;
        bubbleCount = (s32)Rand_CenteredFloat(5.0f) + 10;
    }

    for (i = 0; i < bubbleCount; i++) {
        Math_Vec3f_Copy(&bubblePos, &basePos);
        sBubbleVelocity.x = Rand_ZeroFloat(1.0f) * 23.0f;
        sBubbleVelocity.y = Rand_ZeroFloat(1.0f) * 10.0f;
        sBubbleVelocity.z = Rand_ZeroFloat(1.0f) * 23.0f;
        bubblePos.x += Rand_CenteredFloat(i * 30.0f);
        bubblePos.y += Rand_CenteredFloat(5.0f);
        bubblePos.z += Rand_CenteredFloat(i * 30.0f);
        sBubbleAccel.y = Rand_ZeroFloat(1.0f) * 20.0f * 3.0f;
        scale = Rand_S16Offset(380, 240);
        EffectSsDtBubble_SpawnCustomColor(play, &bubblePos, &sBubbleVelocity, &sBubbleAccel,
                                          &sBubblePrimColors[colorIndex], &sBubbleEnvColors[colorIndex], scale, 30,
                                          false);
    }
}

extern "C" {

#ifdef NON_MATCHING
// 17 words off. Which registers hold the matrix, the limb and the actor. mm's EnDragon_PostLimbDraw; its static is
// one of this file's.
void FUN_003f924c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnDragon* self = (EnDragon*)thisx;
    static Vec3fCtor playerGrabOffsetFromJawPos(-200.0f, 120.0f, 0.0f);

    switch (limbIndex) {
        case DEEP_PYTHON_LIMB_JAW:
            FUN_00224540(&self->jawPos, mtx, &gZeroVec3f);
            FUN_00224540(&self->playerGrabPosition, mtx, &playerGrabOffsetFromJawPos);
            break;
        case DEEP_PYTHON_LIMB_HEAD_AND_COLLAR_ROOT:
            FUN_00224540(&self->focusPos, mtx, &gZeroVec3f);
            break;
    }

    Collider_UpdateSpheres(limbIndex, &self->collider, mtx);
}
#endif

void FUN_003cd420(Actor* thisx, PlayState* play) {
    EnDragon* self = (EnDragon*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
