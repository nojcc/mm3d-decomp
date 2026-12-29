/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount2/z_en_encount2.c.
 * EnEncount2_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Encount2/z_en_encount2.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: 22 models, the collision mesh from FUN_00334434, and the switch flag tested with >= 0 (0x425174). About 18
// words off: the first model is stored from the register it is returned in (0x425078).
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
        { 1, { { 0, 0, 0 }, 0 }, 1 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0xF),
    /* Deku Stick     */ DMG_ENTRY(0, 0xF),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(0, 0xF),
    /* Zora boomerang */ DMG_ENTRY(1, 0xE),
    /* Normal arrow   */ DMG_ENTRY(1, 0xE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(1, 0xE),
    /* Goron punch    */ DMG_ENTRY(0, 0xF),
    /* Sword          */ DMG_ENTRY(0, 0xF),
    /* Goron pound    */ DMG_ENTRY(0, 0xF),
    /* Fire arrow     */ DMG_ENTRY(1, 0xE),
    /* Ice arrow      */ DMG_ENTRY(1, 0xE),
    /* Light arrow    */ DMG_ENTRY(1, 0xE),
    /* Goron spikes   */ DMG_ENTRY(0, 0xF),
    /* Deku spin      */ DMG_ENTRY(0, 0xF),
    /* Deku bubble    */ DMG_ENTRY(1, 0xE),
    /* Deku launch    */ DMG_ENTRY(0, 0xF),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0xF),
    /* Zora barrier   */ DMG_ENTRY(0, 0xF),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0xE),
    /* Zora punch     */ DMG_ENTRY(0, 0xF),
    /* Spin attack    */ DMG_ENTRY(0, 0xF),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(0, 0xF),
};

static void EnEncount2_SetupIdle(EnEncount2* self) {
    self->isPopped = false;
    self->actionFunc = EnEncount2_Idle;
}

void EnEncount2_Init(Actor* thisx, PlayState* play) {
    EnEncount2* self = (EnEncount2*)thisx;
    CollisionHeader* colHeader = NULL;
    s32 i;

    self->unk_6A0 = (Model*)func_003B9C2C(&self->dyna.actor, play, 2, 1);
    self->unk_6A4 = (Model*)func_003B9C2C(&self->dyna.actor, play, 1, 1);
    for (i = 0; i < 20; i++) {
        self->unk_6A8[i] = (Model*)FUN_00203a30(&self->dyna.actor, play, 1, 0x6E, 1);
    }

    DynaPolyActor_Init(&self->dyna, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 0), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    ActorShape_Init(&self->dyna.actor.shape, 0.0f, ActorShadow_DrawCircle, 25.0f);
    self->dyna.actor.colChkInfo.mass = MASS_IMMOVABLE;
    Collider_InitAndSetJntSph(play, &self->collider, &self->dyna.actor, &sJntSphInit, &self->colElement);

    self->dyna.actor.attentionRangeType = ATTENTION_RANGE_6;
    self->dyna.actor.colChkInfo.health = 1;
    self->scale = 0.1f;
    self->switchFlag = self->dyna.actor.params & 0x7F;

    if (self->switchFlag == 0x7F) {
        self->switchFlag = -1;
    }

    if ((self->switchFlag >= 0) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    self->collider.elements[0].dim.modelSphere.radius = 57;
    self->collider.elements[0].dim.scale = 1.0f;
    self->collider.elements[0].dim.modelSphere.center.x = 0;
    self->collider.elements[0].dim.modelSphere.center.y = -4;
    self->collider.elements[0].dim.modelSphere.center.z = 0;

    self->dyna.actor.colChkInfo.damageTable = &sDamageTable;
    EnEncount2_SetupIdle(self);
}
#endif
}
