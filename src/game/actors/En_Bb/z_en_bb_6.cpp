/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bb/z_en_bb.c.
 * EnBb_Init. `this` is `self`. MM3D's: the bubble is removed at once when FUN_0046bfd8 says so (0x2DB3B8); the
 * skeleton is made by FUN_004e7848; flameScaleX starts at 0.8, mm's 1.0; and it makes the flame's models and the
 * pieces', each with the other pieces' joints hidden (from 0x2DB4B4). */
#include <new>
#include "game/actors/En_Bb/z_en_bb.h"
#include "source_locations.h"
#include "z_fireobj.h"

extern "C" {

#ifdef NON_MATCHING
// About 33 words off.
static ColliderSphereInit sSphereInit = {
    {
        COL_MATERIAL_HIT3,
        AT_NONE | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_SPHERE,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x08 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 0, { { 0.0f, 0.0f, 0.0f }, 20.0f }, 100 },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, 0x1),
    /* Deku Stick     */ DMG_ENTRY(1, 0x0),
    /* Horse trample  */ DMG_ENTRY(1, 0x0),
    /* Explosives     */ DMG_ENTRY(1, 0x0),
    /* Zora boomerang */ DMG_ENTRY(1, 0x0),
    /* Normal arrow   */ DMG_ENTRY(1, 0x0),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, 0x0),
    /* Hookshot       */ DMG_ENTRY(0, 0xE),
    /* Goron punch    */ DMG_ENTRY(1, 0x0),
    /* Sword          */ DMG_ENTRY(1, 0x0),
    /* Goron pound    */ DMG_ENTRY(1, 0x0),
    /* Fire arrow     */ DMG_ENTRY(1, 0x0),
    /* Ice arrow      */ DMG_ENTRY(2, 0x3),
    /* Light arrow    */ DMG_ENTRY(2, 0x4),
    /* Goron spikes   */ DMG_ENTRY(1, 0x0),
    /* Deku spin      */ DMG_ENTRY(1, 0x0),
    /* Deku bubble    */ DMG_ENTRY(1, 0x0),
    /* Deku launch    */ DMG_ENTRY(2, 0x0),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, 0x1),
    /* Zora barrier   */ DMG_ENTRY(0, 0x5),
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
    ICHAIN_S8(hintId, 0x1C, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 10, ICHAIN_STOP),
};

void EnBb_Init(Actor* thisx, PlayState* play) {
    EnBb* self = (EnBb*)thisx;

    if (FUN_0046bfd8(play)) {
        Actor_Kill(&self->actor);
        return;
    }

    Actor_ProcessInitChain(&self->actor, sInitChain);
    FUN_004e7848(&self->actor, play, &self->skelAnime, (void*)0, (struct AnimationHeader*)0, self->jointTable,
                 self->morphTable, 7);
    self->actor.unk_020[0] |= 8;
    Collider_InitAndSetSphere(play, &self->collider, &self->actor, &sSphereInit);
    ActorShape_Init(&self->actor.shape, 1500.0f, ActorShadow_DrawCircle, 35.0f);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sEnBbColChkInfoInit);

    self->flameScaleY = 0.8f;
    self->flameScaleX = 0.8f;
    self->actor.world.pos.y += 50.0f;

    if (EN_BB_ATTACK_RANGE(&self->actor) == 0xFF) {
        self->attackRange = 200.0f;
    } else {
        self->attackRange = EN_BB_ATTACK_RANGE(&self->actor) * 4.0f;
    }

    self->pair = new (FUN_001df978(D_0072F7F0, sizeof(ModelPair), LOC_z_en_bb_cpp_382)) ModelPair();
    FUN_005efbf8(self->pair, play, NULL, 0x99, 0x40);
    FUN_0050d254(&self->actor, play, ARRAY_COUNT(self->models), self->models, 0, 1);

    FUN_0021aa14((Model*)self->models[3], 2);
    FUN_0021aa14((Model*)self->models[3], 3);
    FUN_0021aa14((Model*)self->models[3], 4);
    FUN_0021aa14((Model*)self->models[0], 0);
    FUN_0021aa14((Model*)self->models[0], 1);
    FUN_0021aa14((Model*)self->models[0], 3);
    FUN_0021aa14((Model*)self->models[0], 4);
    FUN_0021aa14((Model*)self->models[2], 0);
    FUN_0021aa14((Model*)self->models[2], 1);
    FUN_0021aa14((Model*)self->models[2], 3);
    FUN_0021aa14((Model*)self->models[2], 2);
    FUN_0021aa14((Model*)self->models[1], 0);
    FUN_0021aa14((Model*)self->models[1], 1);
    FUN_0021aa14((Model*)self->models[1], 2);
    FUN_0021aa14((Model*)self->models[1], 4);

    EnBb_SetupFlyIdle(self);
}
#endif
}
