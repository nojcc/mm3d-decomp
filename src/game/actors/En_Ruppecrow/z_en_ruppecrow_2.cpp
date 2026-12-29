/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ruppecrow/z_en_ruppecrow.c.
 * EnRuppecrow_Init is NON_MATCHING: see the comment on it. `this` is `self`.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Ruppecrow/z_en_ruppecrow.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: it dies first if FUN_0046bfd8 says so, and the skeleton comes from the object's archive. 19 words off: the
// game saves one register fewer (0x45DE58).
void EnRuppecrow_HandleSong(EnRuppecrow* self, PlayState* play);

static ColliderJntSphElementInit sJntSphElementsInit[1] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0xF7CFFFFF, 0x00, 0x00 },
            { 0xF7CFFFFF, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 1, { { 0, 0, 0 }, 20 }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HIT3,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static CollisionCheckInfoInit sColChkInfoInit = { 1, 15, 30, 30 };

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x1),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(1, 0x0),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(2, 0x2),
    /* Ice arrow      */ DMG_ENTRY(2, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
    /* Zora barrier   */ DMG_ENTRY(0, 0x0),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0x0),
    /* Zora punch     */ DMG_ENTRY(1, 0x0),
    /* Spin attack    */ DMG_ENTRY(1, 0x0),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0x0),
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32_DIV1000(gravity, -500, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 2000, ICHAIN_STOP),
};

void EnRuppecrow_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnRuppecrow* self = (EnRuppecrow*)thisx;
    ZARInfo* zarInfo;

    if (FUN_0046bfd8(play)) {
        Actor_Kill(thisx);
        return;
    }

    Actor_ProcessInitChain(thisx, sInitChain);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)0, self->jointTable, self->morphTable, OBJECT_CROW_LIMB_MAX);
    ActorShape_Init(&self->actor.shape, 2000.0f, ActorShadow_DrawCircle, 20.0f);

    Collider_InitJntSph(play, &self->collider);
    Collider_InitAndSetJntSph(play, &self->collider, thisx, &sJntSphInit, self->colliderElements);
    CopyF32(&self->collider.elements[0].dim.worldSphere.radius, &sJntSphInit.elements[0].dim.modelSphere.radius);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);

    Actor_SetScale(thisx, 0.01f);
    self->actor.flags |= ACTOR_FLAG_UPDATE_DURING_OCARINA;

    self->path = FUN_00333eb4(play, ENRUPPECROW_GET_PATH_INDEX(&self->actor), ENRUPPECROW_PATH_INDEX_NONE);
    if (self->path != NULL) {
        self->actionFunc = EnRuppecrow_HandleSong;
    } else {
        Actor_Kill(thisx);
    }
}
#endif
}
