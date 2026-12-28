/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jc_Mato/z_en_jc_mato.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: Init first stores
 * the actor model func_003B9C2C makes (model, at +0x274) and sets bit 3 of the actor's byte at +0x20, and
 * despawnTimer is 38 (mm's 25 times 1.5, rounded: 20 to 30 frames a second). EnJcMato_SetupIdle is static: MM3D
 * inlines it. sSphereInit and sDamageTable are this file's data, placed at their addresses (symbols/data.csv);
 * MM3D's sphere scale is 125 (mm 100). FUN_003fc8c0 is mm's EnJcMato_Destroy by the destroy slot of the actor's
 * profile (0x67AB94): it also frees the model (0x3FC8E0). */
#include "game/actors/En_Jc_Mato/z_en_jc_mato.h"

extern "C" {

static ColliderSphereInit sSphereInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_SPHERE,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 0, { { 0, 0, 0 }, 15 }, 125 },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(1, 0x0),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0xF),
    /* UNK_DMG_0x06   */ DMG_ENTRY(1, 0x0),
    /* Hookshot       */ DMG_ENTRY(1, 0x0),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(1, 0xF),
    /* Ice arrow      */ DMG_ENTRY(1, 0xF),
    /* Light arrow    */ DMG_ENTRY(1, 0xF),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(1, 0x0),
    /* Zora barrier   */ DMG_ENTRY(1, 0x0),
    /* Normal shield  */ DMG_ENTRY(1, 0x0),
    /* Light ray      */ DMG_ENTRY(1, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0x0),
    /* Zora punch     */ DMG_ENTRY(1, 0x0),
    /* Spin attack    */ DMG_ENTRY(1, 0x0),
    /* Sword beam     */ DMG_ENTRY(1, 0x0),
    /* Normal Roll    */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(1, 0x0),
    /* Unblockable    */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(1, 0x0),
    /* Powder Keg     */ DMG_ENTRY(1, 0x0),
};

static void EnJcMato_SetupIdle(EnJcMato* self) {
    self->actionFunc = EnJcMato_Idle;
}

void EnJcMato_Init(Actor* thisx, PlayState* play) {
    EnJcMato* self = (EnJcMato*)thisx;

    self->model = func_003B9C2C(&self->actor, play, 1, 1);
    self->actor.unk_020[0] |= 8;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 24.0f);
    Collider_InitSphere(play, &self->collider);
    Collider_SetSphere(play, &self->collider, &self->actor, &sSphereInit);
    self->collider.dim.worldSphere.radius = 15;
    self->actor.colChkInfo.damageTable = &sDamageTable;
    Actor_SetScale(&self->actor, 0.008f);
    self->hitFlag = false;
    self->despawnTimer = 38;
    EnJcMato_SetupIdle(self);
}

void FUN_003fc8c0(Actor* thisx, PlayState* play) {
    EnJcMato* self = (EnJcMato*)thisx;

    Collider_DestroySphere(play, &self->collider);
    func_0048E654(&self->model);
}
}
