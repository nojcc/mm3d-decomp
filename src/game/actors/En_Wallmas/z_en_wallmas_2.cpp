/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.c:
 * EnWallmas_Init, the init slot of the actor's profile (0x686D70, actor 0xA). It inlines EnWallmas_TimerInit, which
 * EnWallmas_WaitForProximity, EnWallmas_ReturnToCeiling and EnWallmas_WaitForSwitchFlag (z_en_wallmas.cpp) call out of
 * line; in one unit with it, armcc inlines it there too. Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's:
 * - EnWallmas_Init writes the actor through thisx; the skeleton is set up by FUN_00222064 with skeleton 1 and
 *   animation 10, the model is func_003B9C2C(actor, play, 2, 1), the ice is spawned with a z rotation of 1 (mm's
 *   actor's), and the frozen case is the first branch of the if chain, where mm's returns.
 * - EnWallmas_TimerInit takes the player's yaw and leaves ACTOR_FLAG_DRAW_CULLING_DISABLED alone, and its timer is 195
 *   (mm's 130, for 30 frames a second).
 * - EnWallmas_SetupReturnToCeiling and EnWallmas_ProximityOrSwitchInit are static, as in z_en_wallmas.cpp.
 * EnWallmas_Draw (0x4637B4) is the draw slot of the same profile, and the function mm's EnWallmas_TimerInit sets.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Wallmas/z_en_wallmas.h"

extern "C" {

static CollisionCheckInfoInit sColChkInfoInit = { 3, 30, 40, 150 };

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT0,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 30, 40, 0, { 0, 0, 0 } },
};

typedef enum {
    /* 0x0 */ WALLMASTER_DMGEFF_NONE,
    /* 0x1 */ WALLMASTER_DMGEFF_STUN,
    /* 0x2 */ WALLMASTER_DMGEFF_FIRE_ARROW,
    /* 0x3 */ WALLMASTER_DMGEFF_ICE_ARROW,
    /* 0x4 */ WALLMASTER_DMGEFF_LIGHT_ARROW,
    /* 0x5 */ WALLMASTER_DMGEFF_ZORA_MAGIC,
    /* 0xF */ WALLMASTER_DMGEFF_HOOKSHOT = 0xF
} EnWallmasDamageEffect;

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, WALLMASTER_DMGEFF_STUN),
    /* Deku Stick     */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Explosives     */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Zora boomerang */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Hookshot       */ DMG_ENTRY(0, WALLMASTER_DMGEFF_HOOKSHOT),
    /* Goron punch    */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Sword          */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Goron pound    */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Fire arrow     */ DMG_ENTRY(2, WALLMASTER_DMGEFF_FIRE_ARROW),
    /* Ice arrow      */ DMG_ENTRY(1, WALLMASTER_DMGEFF_ICE_ARROW),
    /* Light arrow    */ DMG_ENTRY(2, WALLMASTER_DMGEFF_LIGHT_ARROW),
    /* Goron spikes   */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Deku spin      */ DMG_ENTRY(0, WALLMASTER_DMGEFF_STUN),
    /* Deku bubble    */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(2, WALLMASTER_DMGEFF_NONE),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, WALLMASTER_DMGEFF_STUN),
    /* Zora barrier   */ DMG_ENTRY(0, WALLMASTER_DMGEFF_ZORA_MAGIC),
    /* Normal shield  */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* Light ray      */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* Thrown object  */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Zora punch     */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Spin attack    */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
    /* Sword beam     */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* Normal Roll    */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* Unblockable    */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, WALLMASTER_DMGEFF_NONE),
    /* Powder Keg     */ DMG_ENTRY(1, WALLMASTER_DMGEFF_NONE),
};

static InitChainEntry sInitChain[] = {
    ICHAIN_S8(hintId, TATL_HINT_ID_WALLMASTER, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 5500, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(gravity, -1500, ICHAIN_STOP),
};

static void EnWallmas_SetupReturnToCeiling(EnWallmas* self) {
    self->actor.speed = 0.0f;
    self->timer = 0;
    FUN_0046bf8c(&self->skelAnime, WALLMASTER_ANIM_JUMP_UP, 1.0f, 0.0f,
                 FUN_00240c0c(&self->skelAnime, WALLMASTER_ANIM_JUMP_UP), ANIMMODE_ONCE, -3.0f);
    self->actionFunc = EnWallmas_ReturnToCeiling;
}

static void EnWallmas_ProximityOrSwitchInit(EnWallmas* self) {
    self->timer = 0;
    self->actor.draw = NULL;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (WALLMASTER_GET_TYPE(&self->actor) == WALLMASTER_TYPE_PROXIMITY) {
        self->actionFunc = EnWallmas_WaitForProximity;
    } else {
        self->actionFunc = EnWallmas_WaitForSwitchFlag;
    }
}

#ifdef NON_MATCHING
// 5 words off: the game has the flags in ip, this in r3. EnWallmas_Init inlines it.
void EnWallmas_TimerInit(EnWallmas* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.velocity.y = 0.0f;
    self->timer = 195;
    CopyF32(&self->actor.world.pos.y, &player->actor.world.pos.y);
    CopyF32(&self->actor.floorHeight, &player->actor.floorHeight);
    self->actor.draw = EnWallmas_Draw;
    self->actor.shape.rot.y = player->actor.shape.rot.y;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnWallmas_WaitToDrop;
}
#endif

void EnWallmas_Init(Actor* thisx, PlayState* play) {
    EnWallmas* self = (EnWallmas*)thisx;

    Actor_ProcessInitChain(thisx, sInitChain);
    ActorShape_Init(&thisx->shape, 0.0f, NULL, 0.5f);
    FUN_00222064(thisx, play, &self->skelAnime, 1, 10, self->jointTable, self->morphTable, WALLMASTER_LIMB_MAX);
    self->model = func_003B9C2C(thisx, play, 2, 1);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sCylinderInit);
    CollisionCheck_SetInfo(&thisx->colChkInfo, &sDamageTable, &sColChkInfoInit);

    self->switchFlag = WALLMASTER_GET_SWITCH_FLAG(thisx);
    thisx->params &= 0xFF;
    self->detectionRadius = thisx->shape.rot.x * 40.0f * 0.1f;
    thisx->shape.rot.x = 0;
    thisx->world.rot.x = 0;
    if (self->detectionRadius <= 0.0f) {
        self->detectionRadius = 200.0f;
    }

    Actor_SetFocus(thisx, 25.0f);

    if (WALLMASTER_IS_FROZEN(thisx)) {
        Actor_SpawnAsChild(&play->actorCtx, thisx, play, ACTOR_OBJ_ICE_POLY, thisx->world.pos.x,
                           thisx->world.pos.y - 15.0f, thisx->world.pos.z, thisx->world.rot.x,
                           (thisx->world.rot.y + 0x5900), 1,
                           0xFF50); // mm's OBJICEPOLY_PARAMS(80, OBJICEPOLY_SWITCH_FLAG_NONE)
        thisx->params &= ~0x80;
        EnWallmas_SetupReturnToCeiling(self);
    } else if (WALLMASTER_GET_TYPE(thisx) == WALLMASTER_TYPE_FLAG) {
        if (Flags_GetSwitch(play, self->switchFlag)) {
            Actor_Kill(thisx);
            return;
        }

        EnWallmas_ProximityOrSwitchInit(self);
    } else if (WALLMASTER_GET_TYPE(thisx) == WALLMASTER_TYPE_PROXIMITY) {
        EnWallmas_ProximityOrSwitchInit(self);
    } else {
        EnWallmas_TimerInit(self, play);
    }
}
}
