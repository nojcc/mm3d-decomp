/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.c.
 * EnHakurock_SetupWaitForSignal, in its own unit: z_en_hakurock.cpp calls it out of line. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: it also clears 0x4400 in the collider element's
 * AC damage flags. EnHakurock_Init is NON_MATCHING: see the comment on it. */
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void EnHakurock_SetupWaitForSignal(EnHakurock* self) {
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->collider.base.atFlags &= ~AT_HIT;
    self->collider.base.ocFlags1 &= ~OC1_HIT;
    self->actor.draw = NULL;
    self->actor.params = EN_HAKUROCK_TYPE_NONE;
    self->actionFunc = EnHakurock_WaitForSignal;
    self->collider.elem.acDmgInfo.dmgFlags &= ~0x4400;
}

#ifdef NON_MATCHING
// MM3D's: a damage table, two counters and two models, and OC1_NO_PUSH is cleared after the two floats (0x427758).
// About 19 words off: the game reads the fields through the other copy of the actor (0x427728). It comes within 2 with
// every field through thisx, which mm does not do.
static CollisionCheckInfoInit sColChkInfoInit = { 0, 60, 60, MASS_IMMOVABLE };

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HARD,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_ON | OC1_NO_PUSH | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x00 },
        { 0xF3CFBBFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_HARD,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 60.0f, 60.0f, -30.0f, { 0.0f, 0.0f, 0.0f } },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x0),
    /* Deku Stick     */ DMG_ENTRY(0, 0x0),
    /* Horse trample  */ DMG_ENTRY(0, 0x0),
    /* Explosives     */ DMG_ENTRY(0, 0x0),
    /* Zora boomerang */ DMG_ENTRY(0, 0x0),
    /* Normal arrow   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0x0),
    /* Goron punch    */ DMG_ENTRY(0, 0xF),
    /* Sword          */ DMG_ENTRY(0, 0x0),
    /* Goron pound    */ DMG_ENTRY(0, 0xE),
    /* Fire arrow     */ DMG_ENTRY(0, 0x0),
    /* Ice arrow      */ DMG_ENTRY(0, 0x0),
    /* Light arrow    */ DMG_ENTRY(0, 0x0),
    /* Goron spikes   */ DMG_ENTRY(0, 0xD),
    /* Deku spin      */ DMG_ENTRY(0, 0x0),
    /* Deku bubble    */ DMG_ENTRY(0, 0x0),
    /* Deku launch    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x0),
    /* Zora barrier   */ DMG_ENTRY(0, 0x0),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(0, 0x0),
    /* Zora punch     */ DMG_ENTRY(0, 0x0),
    /* Spin attack    */ DMG_ENTRY(0, 0x0),
    /* Sword beam     */ DMG_ENTRY(0, 0x0),
    /* Normal Roll    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0x0),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, 0x0),
    /* Powder Keg     */ DMG_ENTRY(0, 0x0),
};

void EnHakurock_Init(Actor* thisx, PlayState* play) {
    EnHakurock* self = (EnHakurock*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 52.0f);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sCylinderInit);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);

    if (EN_HAKUROCK_GET_TYPE(&self->actor) == EN_HAKUROCK_TYPE_BOULDER) {
        self->actor.gravity = -1.5f;
    } else {
        self->actor.terminalVelocity = -100.0f;
        self->actor.gravity = -7.0f;
        self->collider.base.ocFlags1 &= ~OC1_NO_PUSH;
    }

    EnHakurock_SetupWaitForSignal(self);
    self->unk_258 = 0;
    self->unk_25A = 0;
    self->model = func_003B9C2C(thisx, play, 2, 1);
    self->model2 = func_003B9C2C(thisx, play, 1, 1);
}
#endif
}
