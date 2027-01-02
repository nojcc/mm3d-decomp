// The player's form and state words (docs/player_port.md).
#ifndef MM3D_Z3DPLAYER_H
#define MM3D_Z3DPLAYER_H

#include "types.h"
#include "z3Dactor.h"
#include "z3Dcollision.h"

#define PLAYER_FORM_FIERCE_DEITY 0
#define PLAYER_FORM_GORON 1
#define PLAYER_FORM_ZORA 2
#define PLAYER_FORM_DEKU 3
#define PLAYER_FORM_HUMAN 4
#define PLAYER_BODYPART_WAIST 0 // FUN_0022323c's index, as mm's bodyPartsPos
#define PLAYER_BODYPART_MAX 18  // mm's
#define PLAYER_BODYPART_HEAD 7
// Player.doorType: the door the player stands at; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h.
#define PLAYER_DOORTYPE_TALKING -1
#define PLAYER_DOORTYPE_NONE 0
#define PLAYER_DOORTYPE_STAIRCASE 4

// The player's look in first person and with an aimed item (Player_UpdateLook).
#define PLAYER_STATE_FLAGS_1 0x11DB0 // u32
#define PLAYER_MWA_RIGHT_SLASH_1H 4
#define PLAYER_MWA_RIGHT_COMBO_1H 6
#define PLAYER_MWA_STAB_1H 12
#define PLAYER_MWA_FLIPSLASH_START 16
#define PLAYER_MWA_JUMPSLASH_START 17
#define PLAYER_MWA_JUMPSLASH_FINISH 20
#define PLAYER_MWA_ZORA_JUMPKICK_FINISH 21
#define PLAYER_MWA_ZORA_PUNCH_KICK 29
#define PLAYER_MWA_SPIN_ATTACK_1H 33 // MM3D's index; mm's is 30
#define PLAYER_MWA_BIG_SPIN_1H 35
// Player.meleeWeaponState, mm's.
#define PLAYER_MELEE_WEAPON_STATE_MINUS_1 -1
#define PLAYER_MELEE_WEAPON_STATE_0 0
#define PLAYER_MELEE_WEAPON_STATE_1 1
#define PLAYER_STATE1_FIRST_PERSON 0x100000
#define PLAYER_STATE1_ITEM_AIMED 0x8 // an item is aimed (the bow); clear in the plain look
#define PLAYER_VIEW_MODE 0x11DF1     // u8, PLAYER_VIEW_* (docs/hud.md "The view icon")
#define PLAYER_VIEW_NONE 0
#define PLAYER_VIEW_FIRST_PERSON 1
#define PLAYER_VIEW_3 3              // mm's PLAYER_UNKAA5_3: aiming an item
#define PLAYER_VIEW_4 4              // mm's PLAYER_UNKAA5_4: Player_StartCsAction starts one
#define PLAYER_VIEW_5 5              // mm's PLAYER_UNKAA5_5: Player_InCsMode counts it as a cutscene
#define PLAYER_LOOK_BASE 0x125B8     // s16[3]: focus.rot at the last motion reset
#define PLAYER_LOOK_FLAGS 0x129BC    // u32, PLAYER_LOOK_*
#define PLAYER_LOOK_GYRO 0x1         // the gyroscope sets focus.rot; stays set after the look ends
#define PLAYER_LOOK_FIRST_PERSON 0x2 // the player's draw sets it each frame the view is first person
#define PLAYER_LOOK_200 0x200        // FUN_0046bf94 sets it
#define PLAYER_LOOK_200000 0x200000  // FUN_0022ac64 sets it as A or B is pressed and clears it at the next call
#define PLAYER_LOOK_1000 0x1000      // FUN_0023121c sets these two
#define PLAYER_LOOK_20000000 0x20000000
#define PLAYER_LOOK_80000000 0x80000000 // FUN_0046aebc clears it

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: actor.shape.face, for the player.
typedef enum PlayerFace {
    /*  0 */ PLAYER_FACE_NEUTRAL,
    /*  1 */ PLAYER_FACE_NEUTRAL_BLINKING_HALF,
    /*  2 */ PLAYER_FACE_NEUTRAL_BLINKING_CLOSED,
    /*  3 */ PLAYER_FACE_NEUTRAL_2,
    /*  4 */ PLAYER_FACE_NEUTRAL_BLINKING_HALF_2,
    /*  5 */ PLAYER_FACE_NEUTRAL_BLINKING_CLOSED_2,
    /*  6 */ PLAYER_FACE_LOOK_LEFT,
    /*  7 */ PLAYER_FACE_SURPRISED,
    /*  8 */ PLAYER_FACE_HURT,
    /*  9 */ PLAYER_FACE_GASP,
    /* 10 */ PLAYER_FACE_LOOK_RIGHT,
    /* 11 */ PLAYER_FACE_LOOK_LEFT_2,
    /* 12 */ PLAYER_FACE_EYES_CLOSED_MOUTH_OPEN,
    /* 13 */ PLAYER_FACE_OPENING,
    /* 14 */ PLAYER_FACE_EYES_AND_MOUTH_OPEN,
    /* 15 */ PLAYER_FACE_SMILE,
    /* 16 */ PLAYER_FACE_MAX
} PlayerFace;

// The mask the player wears (Player_GetMask); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64player.h, where each is GET_MASK_FROM_IA of its item action. func_80894454 compares with
// PLAYER_MASK_STONE at MM3D's value.
typedef enum PlayerMask {
    /* 0x00 */ PLAYER_MASK_NONE,
    /* 0x01 */ PLAYER_MASK_TRUTH,
    /* 0x02 */ PLAYER_MASK_KAFEIS_MASK,
    /* 0x03 */ PLAYER_MASK_ALL_NIGHT,
    /* 0x04 */ PLAYER_MASK_BUNNY,
    /* 0x05 */ PLAYER_MASK_KEATON,
    /* 0x06 */ PLAYER_MASK_GARO,
    /* 0x07 */ PLAYER_MASK_ROMANI,
    /* 0x08 */ PLAYER_MASK_CIRCUS_LEADER,
    /* 0x09 */ PLAYER_MASK_POSTMAN,
    /* 0x0A */ PLAYER_MASK_COUPLE,
    /* 0x0B */ PLAYER_MASK_GREAT_FAIRY,
    /* 0x0C */ PLAYER_MASK_GIBDO,
    /* 0x0D */ PLAYER_MASK_DON_GERO,
    /* 0x0E */ PLAYER_MASK_KAMARO,
    /* 0x0F */ PLAYER_MASK_CAPTAIN,
    /* 0x10 */ PLAYER_MASK_STONE,
    /* 0x11 */ PLAYER_MASK_BREMEN,
    /* 0x12 */ PLAYER_MASK_BLAST,
    /* 0x13 */ PLAYER_MASK_SCENTS,
    /* 0x14 */ PLAYER_MASK_GIANT,
    /* 0x15 */ PLAYER_MASK_FIERCE_DEITY,
    /* 0x16 */ PLAYER_MASK_GORON,
    /* 0x17 */ PLAYER_MASK_ZORA,
    /* 0x18 */ PLAYER_MASK_DEKU,
    /* 0x19 */ PLAYER_MASK_MAX
} PlayerMask;

// The item action an actor accepts in a talk exchange (Actor_OfferTalkExchange); from zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64player.h, as far as it is used.
#define PLAYER_IA_MINUS1 -1
#define PLAYER_IA_NONE 0
#define PLAYER_IA_LAST_USED 1   // mm's
#define PLAYER_IA_FISHING_ROD 2 // mm's
#define PLAYER_IA_SWORD_RAZOR 4 // mm's; its sword wears (0x2355EC)
#define PLAYER_IA_SWORD_TWO_HANDED 6
#define PLAYER_IA_DEKU_STICK 7
#define PLAYER_IA_ZORA_BOOMERANG 8 // mm's
#define PLAYER_IA_HOOKSHOT 13
// mm's PLAYER_IA_LETTER_TO_KAFEI (0x2D) and PLAYER_IA_LETTER_MAMA (0x33), two higher.
#define PLAYER_IA_LETTER_TO_KAFEI 0x2F
#define PLAYER_IA_LETTER_MAMA 0x35
// MM3D's item action numbers for the masks (mm's PLAYER_IA_MASK_MIN, PLAYER_IA_MASK_GIANT,
// PLAYER_IA_MASK_TRANSFORMATION_MIN and PLAYER_IA_MASK_MAX); the item is the action less 6 (mm 4).
#define PLAYER_IA_MASK_MIN 60
#define PLAYER_IA_MASK_GIANT 79
#define PLAYER_IA_MASK_TRANSFORMATION_MIN 80
#define PLAYER_IA_MASK_MAX 83
#define PLAYER_IA_BOTTLE_EMPTY 0x15
#define PLAYER_IA_BOTTLE_GOLD_DUST 0x1B

#define PLAYER_MODELGROUP_1 1
#define PLAYER_MODELGROUP_ONE_HAND_SWORD 2
#define PLAYER_MODELGROUP_DEFAULT 3 // FUN_0020a72c's model group, as mm's func_80A87880 passes it

// A path Player_UpdateOverrideInput walks the player along.
typedef struct PlayerOverrideInputEntry {
    /* 0x0 */ s8 numPoints;
    /* 0x1 */ s8 curPoint;
    /* 0x4 */ Vec3s* targetPosList;
} PlayerOverrideInputEntry; // size = 0x8

// A cutscene action the player is put in (Player_SetCsActionWithHaltedActors); from zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64player.h, as far as it is used.
#define PLAYER_CSACTION_NONE 0
#define PLAYER_CSACTION_NEG1 -1 // Kafei's: any negative number works
#define PLAYER_CSACTION_4 4
#define PLAYER_CSACTION_5 5
#define PLAYER_CSACTION_END 6
#define PLAYER_CSACTION_18 18
#define PLAYER_CSACTION_19 19
#define PLAYER_CSACTION_20 20
#define PLAYER_CSACTION_21 21
#define PLAYER_CSACTION_WAIT 7
#define PLAYER_CSACTION_15 15
#define PLAYER_CSACTION_81 0x51
#define PLAYER_CSACTION_84 84
#define PLAYER_CSACTION_9 9
#define PLAYER_CSACTION_68 68
#define PLAYER_CSACTION_145 0x91 // func_80BAFDB4; mm passes PLAYER_CSACTION_68
#define PLAYER_CSACTION_69 69
#define PLAYER_CSACTION_1 1
#define PLAYER_CSACTION_96 96
#define PLAYER_CSACTION_97 97
#define PLAYER_CSACTION_123 123
#define PLAYER_CSACTION_134 134

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h.
#define PLAYER_STATE1_1 (1 << 0)
#define PLAYER_STATE1_2 (1 << 1)
#define PLAYER_STATE1_4 (1 << 2)
#define PLAYER_STATE1_20 (1 << 5)
#define PLAYER_STATE1_TALKING (1 << 6)
#define PLAYER_STATE1_100 (1 << 8)
#define PLAYER_STATE1_DEAD (1 << 7)
#define PLAYER_STATE1_Z_TARGETING (1 << 15)
#define PLAYER_STATE1_CARRYING_ACTOR (1 << 11)
#define PLAYER_STATE1_CHARGING_SPIN_ATTACK (1 << 12)
#define PLAYER_STATE1_2000 (1 << 13)
#define PLAYER_STATE1_4000 (1 << 14)
#define PLAYER_STATE1_FRIENDLY_ACTOR_FOCUS (1 << 16)
#define PLAYER_STATE1_PARALLEL (1 << 17)
#define PLAYER_STATE1_40000 (1 << 18)
#define PLAYER_STATE1_80000 (1 << 19)
#define PLAYER_STATE1_200 (1 << 9)
#define PLAYER_STATE1_400 (1 << 10)
#define PLAYER_STATE1_100000 (1 << 20)
#define PLAYER_STATE1_200000 (1 << 21)
#define PLAYER_STATE1_400000 (1 << 22)
#define PLAYER_STATE1_800000 (1 << 23)
#define PLAYER_STATE1_USING_ZORA_BOOMERANG (1 << 24)
#define PLAYER_STATE1_ZORA_BOOMERANG_THROWN (1 << 25)
#define PLAYER_STATE1_8000000 (1 << 27)
#define PLAYER_STATE1_10000000 (1 << 28)
#define PLAYER_STATE1_20000000 (1 << 29)
#define PLAYER_STATE1_LOCK_ON_FORCED_TO_RELEASE (1 << 30)
#define PLAYER_STATE1_80000000 (1 << 31)

#define PLAYER_BOOTS_ZORA_LAND 4
#define PLAYER_BOOTS_ZORA_UNDERWATER 5 // Player.currentBoots; from zeldaret/mm's PlayerBoots
#define PLAYER_STATE2_1 (1 << 0)
#define PLAYER_STATE2_8 (1 << 3)
#define PLAYER_STATE2_10 (1 << 4)
#define PLAYER_STATE2_20 (1 << 5)
#define PLAYER_STATE2_40 (1 << 6)
#define PLAYER_STATE2_80 (1 << 7)
#define PLAYER_STATE2_400 (1 << 10)
#define PLAYER_STATE2_800 (1 << 11)
#define PLAYER_STATE2_LOCK_ON_WITH_SWITCH (1 << 13)
#define PLAYER_STATE2_20000 (1 << 17)
#define PLAYER_STATE2_40000 (1 << 18)
#define PLAYER_STATE2_USING_OCARINA (1 << 27)
#define PLAYER_STATE2_200000 (1 << 21)
#define PLAYER_STATE2_20000000 (1 << 29)
#define PLAYER_STATE3_20 (1 << 5)
#define PLAYER_STATE3_40 (1 << 6)
#define PLAYER_STATE3_80 (1 << 7)
#define PLAYER_STATE3_100 (1 << 8)
#define PLAYER_STATE3_200 (1 << 9)
#define PLAYER_STATE3_400 (1 << 10)
#define PLAYER_STATE3_1000 (1 << 12)
#define PLAYER_STATE3_2000 (1 << 13)
#define PLAYER_STATE3_80000 (1 << 19)
#define PLAYER_STATE3_400000 (1 << 22)
#define PLAYER_STATE3_ZORA_BOOMERANG_CAUGHT (1 << 23)
#define PLAYER_STATE3_1000000 (1 << 24)
#define PLAYER_STATE3_10000000 (1 << 28)
#define PLAYER_STATE3_20000000 (1 << 29)
#define PLAYER_STATE3_HOSTILE_LOCK_ON (1 << 31)

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: RespawnData.playerParams.
#define PLAYER_START_MODE_GROTTO 4
#define PLAYER_START_MODE_OWL 6
#define PLAYER_START_MODE_B 0xB
#define PLAYER_START_MODE_TELESCOPE 0xC
#define PLAYER_START_MODE_F 15
#define PLAYER_PARAMS(startBgCamIndex, initMode) ((startBgCamIndex & 0xFF) | ((initMode & 0xF) << 8))

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: PlayerModelAnimType's count.
#define PLAYER_ANIMTYPE_DEFAULT 0
#define PLAYER_ANIMTYPE_2 2
#define PLAYER_ANIMTYPE_MAX 6

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: PlayerUpperActionFunc, and the values of
// PlayerIdleType, PlayerAnimGroup and PLAYER_ANIM_NORMAL_SPEED read so far.
typedef s32 (*PlayerUpperActionFunc)(struct Player* self, struct PlayState* play);
#define PLAYER_IDLE_DEFAULT 0
#define PLAYER_ANIMGROUP_wait 0
#define PLAYER_ANIMGROUP_walk 1
#define PLAYER_ANIMGROUP_wait2waitR 6
#define PLAYER_ANIMGROUP_walk_endL 17
#define PLAYER_ANIMGROUP_walk_endR 18
#define PLAYER_ANIMGROUP_defense 19
#define PLAYER_ANIMGROUP_45_turn 25
#define PLAYER_ANIM_ADJUSTED_SPEED (2.0f / 3.0f) // mm's
#define PLAYER_ANIM_NORMAL_SPEED (3.0f / 3.0f)

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: PlayerModelType, the ones read so far.
#define PLAYER_MODELTYPE_RH_SHIELD 8
#define PLAYER_MODELTYPE_SHEATH_12 12
#define PLAYER_MODELTYPE_SHEATH_13 13
#define PLAYER_MODELTYPE_SHEATH_14 14
#define PLAYER_MODELTYPE_SHEATH_15 15

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: PlayerModelIndices.
// mm's, its enum and its struct. The animation is an index in MM3D, where mm has a pointer.
typedef enum ItemChangeType {
    /*  0 */ PLAYER_ITEM_CHG_0,
    /*  1 */ PLAYER_ITEM_CHG_1,
    /*  2 */ PLAYER_ITEM_CHG_2,
    /*  3 */ PLAYER_ITEM_CHG_3,
    /*  4 */ PLAYER_ITEM_CHG_4,
    /*  5 */ PLAYER_ITEM_CHG_5,
    /*  6 */ PLAYER_ITEM_CHG_6,
    /*  7 */ PLAYER_ITEM_CHG_7,
    /*  8 */ PLAYER_ITEM_CHG_8,
    /*  9 */ PLAYER_ITEM_CHG_9,
    /* 10 */ PLAYER_ITEM_CHG_10,
    /* 11 */ PLAYER_ITEM_CHG_11,
    /* 12 */ PLAYER_ITEM_CHG_12,
    /* 13 */ PLAYER_ITEM_CHG_13,
    /* 14 */ PLAYER_ITEM_CHG_14,
    /* 15 */ PLAYER_ITEM_CHG_MAX
} ItemChangeType;

typedef struct ItemChangeInfo {
    /* 0x0 */ s32 anim;
    /* 0x4 */ u8 changeFrame;
} ItemChangeInfo; // size = 0x8

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: what Player_GetEnvironmentalHazard returns.
typedef enum PlayerEnvHazard {
    /* 0 */ PLAYER_ENV_HAZARD_NONE,
    /* 1 */ PLAYER_ENV_HAZARD_HOTROOM,
    /* 2 */ PLAYER_ENV_HAZARD_UNDERWATER_FLOOR,
    /* 3 */ PLAYER_ENV_HAZARD_SWIMMING,
    /* 4 */ PLAYER_ENV_HAZARD_UNDERWATER_FREE
} PlayerEnvHazard;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/code/z_player_lib.c.
typedef struct EnvHazardTextTriggerEntry {
    /* 0x0 */ u8 flag;
    /* 0x2 */ u16 textId;
} EnvHazardTextTriggerEntry; // size = 0x4

typedef struct PlayerModelIndices {
    /* 0x0 */ u8 modelAnimType; // PLAYER_ANIMTYPE_*
    /* 0x1 */ u8 leftHandType;  // PLAYER_MODELTYPE_*
    /* 0x2 */ u8 rightHandType; // PLAYER_MODELTYPE_*
    /* 0x3 */ u8 sheathType;    // PLAYER_MODELTYPE_*
    /* 0x4 */ u8 waistType;     // PLAYER_MODELTYPE_*
} PlayerModelIndices;           // size = 0x5

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: PlayerShield.
#define PLAYER_SHIELD_NONE 0
#define PLAYER_SHIELD_HEROS_SHIELD 1
#define PLAYER_SHIELD_MIRROR_SHIELD 2

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: PlayerAgeProperties, as far as it is known.
// MM3D's voiceSfxIdOffset is a word (Player_AnimSfx_PlayVoice reads it with LDR).
typedef struct PlayerAgeProperties {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 unk_08; // mm's name: what the root's translation is scaled by
    /* 0x0C */ f32 unk_0C; // mm's name
    /* 0x10 */ char unk_10[0x1C];
    /* 0x2C */ f32 unk_2C; // mm's name: the depth FUN_002d4d3c still allows first person in
    /* 0x30 */ char unk_30[0x8];
    /* 0x38 */ f32 wallCheckRadius; // mm's
    /* 0x3C */ char unk_3C[0xBC];
    /* 0xF8 */ s32 voiceSfxIdOffset;
    /* 0xFC */ s32 surfaceSfxIdOffset; // mm's name
} PlayerAgeProperties;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: WeaponInfo. MM3D also keeps the tip and the
// base of the time before.
typedef struct WeaponInfo {
    /* 0x00 */ s32 active;
    /* 0x04 */ Vec3f tip;
    /* 0x10 */ Vec3f prevTip;
    /* 0x1C */ Vec3f base;
    /* 0x28 */ Vec3f prevBase;
} WeaponInfo; // size = 0x34

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_player_actor/z_player.c: BlureColors.
typedef struct BlureColors {
    /* 0x0 */ u8 p1StartColor[4];
    /* 0x4 */ u8 p2StartColor[4];
    /* 0x8 */ u8 p1EndColor[4];
    /* 0xC */ u8 p2EndColor[4];
} BlureColors; // size = 0x10

// mm's PlayerActionInterruptResult (Player_TryActionInterrupt).
#define PLAYER_INTERRUPT_NONE (-1)
#define PLAYER_INTERRUPT_NEW_ACTION 0
#define PLAYER_INTERRUPT_MOVE 1

// mm's: the speed follows the stick along a curve (Player_GetMovementSpeedAndYaw's speedMode).
#define SPEED_MODE_CURVED 0.018f
#define SPEED_MODE_LINEAR 0.0f // mm's

// The player code's static variables, as far as the C reads them.
typedef struct PlayerStatics {
    /* 0x000 */ char unk_000[0x3];
    /* 0x003 */ u8 unk_003; // FUN_001fe9bc gives 0x003 to 0x006 back to Player::unk_11E3F
    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ u8 unk_006;
    /* 0x007 */ char unk_007[0x4D];
    /* 0x054 */ f32 waterSpeedFactor; // mm's sWaterSpeedFactor
    /* 0x058 */ char unk_058[0xF0];
    /* 0x148 */ f32 unk_148; // FUN_0022ac64's top speed for the animation
    /* 0x14C */ char unk_14C[0x34];
    /* 0x180 */ f32 unk_180; // added to the speed of a throw with the Giant's Mask (FUN_0025f1d8)
    /* 0x184 */ f32 unk_184; // the upward speed of that throw
    /* 0x188 */ char unk_188[0xA4];
    /* 0x22C */ s32 upperBodyIsBusy; // mm's sUpperBodyIsBusy (Player_TryActionInterrupt)
    /* 0x230 */ s32 floorType;       // mm's sPlayerFloorType
    /* 0x234 */ char unk_234[0x24];
    /* 0x258 */ s32 useHeldItem;              // mm's sPlayerUseHeldItem (Player_UpperAction_5)
    /* 0x25C */ s32 heldItemButtonIsHeldDown; // mm's sPlayerHeldItemButtonIsHeldDown
    /* 0x260 */ s32 unk_260;                  // mm's D_80862B6C: the skeleton's movement flags
} PlayerStatics;

struct Player;
struct Input;

typedef void (*AfterPutAwayFunc)(struct PlayState* play, struct Player* self); // mm's

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h: AnimSfxEntry. MM3D's sound id is a word.
typedef struct AnimSfxEntry {
    /* 0x0 */ u32 sfxId;
    /* 0x4 */ s16 flags;
} AnimSfxEntry; // size = 0x8

// What the player does for a cutscene action; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_player_actor/z_player.c. MM3D's type is a word (FUN_001dec28 reads it with LDR).
typedef struct PlayerCsActionEntry {
    /* 0x0 */ s32 type;  // mm's PLAYER_CSTYPE_*
    /* 0x4 */ void* ptr; // mm's: the animation argument or the function
} PlayerCsActionEntry;   // size = 0x8

// The player actor, as far as it is known; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64player.h.
// The offsets are MM3D's, from the functions that read each field.
typedef struct Player {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 currentShield; // PLAYER_SHIELD_*
    /* 0x1F9 */ s8 currentBoots;  // PLAYER_BOOTS_* (func_801242B4)
    /* 0x1FA */ s8 heldItemButton;
    /* 0x1FB */ s8 heldItemAction;      // PLAYER_IA_*
    /* 0x1FC */ u8 heldItemId;          // ITEM_*
    /* 0x1FD */ s8 prevBoots;           // mm's
    /* 0x1FE */ s8 itemAction;          // PLAYER_IA_*
    /* 0x1FF */ uint8_t transformation; // PLAYER_FORM_*
    /* 0x200 */ char unk_200[0x4];
    /* 0x204 */ u8 modelGroup; // PLAYER_MODELGROUP_*
    /* 0x205 */ char unk_205[0x2];
    /* 0x207 */ u8 modelAnimType; // PLAYER_ANIMTYPE_*
    /* 0x208 */ u8 leftHandType;  // PLAYER_MODELTYPE_*
    /* 0x209 */ u8 rightHandType; // PLAYER_MODELTYPE_*
    /* 0x20A */ u8 sheathType;    // PLAYER_MODELTYPE_*
    /* 0x20B */ u8 currentMask;   // PLAYER_MASK_*
    /* 0x20C */ s8 unk_20C;       // mm's unk_154: the item button pressed last
    /* 0x20D */ u8 prevMask;      // mm's
    /* 0x20E */ char unk_20E[0x2];
    /* 0x210 */ void** rightHandDLists;
    /* 0x214 */ void** leftHandDLists;
    /* 0x218 */ void** sheathDLists;
    /* 0x21C */ void** waistDLists;
    /* 0x220 */ char unk_220[0x114];
    /* 0x334 */ SkelAnime skelAnime;
    /* 0x3C0 */ char unk_3C0[0x14];
    /* 0x3D4 */ SkelAnime skelAnimeUpper; // mm's
    /* 0x460 */ char unk_460[0x484];
    /* 0x8E4 */ Actor* heldActor;
    /* 0x8E8 */ char unk_8E8[0x14];
    /* 0x8FC */ Actor* rightHandActor; // mm's
    /* 0x900 */ char unk_900[0x14];
    /* 0x914 */ s8 doorType; // PLAYER_DOORTYPE_*
    /* 0x915 */ s8 doorDirection;
    /* 0x916 */ char unk_916[0x1];
    /* 0x917 */ s8 doorNext; // used with spiral staircase
    /* 0x918 */ Actor* doorActor;
    /* 0x91C */ s16 getItemId;        // GI_*; GI_MAX while a bottle is held out (EnTest5_HandleBottleAction)
    /* 0x91E */ u16 getItemDirection; // the yaw the offered item was accepted at; the offer reads it with ldrh
    /* 0x920 */ Actor* interactRangeActor;
    /* 0x924 */ char unk_924[0x4];
    /* 0x928 */ Actor* rideActor;
    /* 0x92C */ u8 csAction;     // PLAYER_CSACTION_*
    /* 0x92D */ u8 prevCsAction; // PLAYER_CSACTION_*
    /* 0x92E */ char unk_92E[0x2];
    /* 0x930 */ Actor* csActor;
    /* 0x934 */ char unk_934[0x4];
    /* 0x938 */ Vec3f unk_3A0; // mm's unk_3A0 (DoorWarp1 sets x and z)
    /* 0x944 */ char unk_944[0xE];
    /* 0x952 */ union {
        s16 haltActorsDuringCsAction; // Player_SetCsActionWithHaltedActors
    } cv;
    /* 0x954 */ s16 subCamId; // mm's
    /* 0x956 */ char unk_956[0x66];
    /* 0x9BC */ ColliderCylinder cylinder;        // EnWallmas_Drop reads dim.height
    /* 0xA14 */ ColliderQuad meleeWeaponQuads[4]; // MM3D's 2 and 3 copy 0 and 1 for the player alone
    /* 0xC14 */ char unk_C14[0x14];
    /* 0xC28 */ u8 unk_C28; // D_006919C6's byte for the shield (FUN_002138a0)
    /* 0xC29 */ char unk_C29[0xC3];
    /* 0xCEC */ ColliderJntSph unk_CEC; // three spheres that take the melee weapon's damage too
    /* 0xD0C */ char unk_D0C[0xF0];
    /* 0xDFC */ Actor* focusActor; // the actor locked on to
    /* 0xE00 */ char unk_E00[0x8];
    /* 0xE08 */ s32 meleeWeaponEffectIndex[3];
    /* 0xE14 */ void (*actionFunc)(struct Player* self, struct PlayState* play);
    /* 0xE18 */ char unk_E18[0x10F94];
    /* 0x11DAC */ PlayerAgeProperties* ageProperties;
    /* 0x11DB0 */ u32 stateFlags1; // PLAYER_STATE1_*
    /* 0x11DB4 */ u32 stateFlags2; // PLAYER_STATE2_*
    /* 0x11DB8 */ u32 stateFlags3; // PLAYER_STATE3_*
    /* 0x11DBC */ char unk_11DBC[0x4];
    /* 0x11DC0 */ Actor* unk_11DC0; // the thrown boomerang (FUN_00353e54)
    /* 0x11DC4 */ char unk_11DC4[0x4];
    /* 0x11DC8 */ Actor* tatlActor;
    /* 0x11DCC */ s16 tatlTextId;
    /* 0x11DCE */ s8 unk_11DCE; // MM3D's: a cutscene id set with tatlTextId (CS_ID_GLOBAL_TALK when unset; EnYb_Update)
    /* 0x11DCF */ s8 exchangeItemAction; // PLAYER_IA_*: the item being shown
    /* 0x11DD0 */ Actor* talkActor;      // mm's talkActor: the actor the player talks to
    /* 0x11DD4 */ char unk_11DD4[0x4];
    /* 0x11DD8 */ Actor* ocarinaInteractionActor;
    /* 0x11DDC */ f32 ocarinaInteractionDistance;
    /* 0x11DE0 */ char unk_11DE0[0xC];
    /* 0x11DEC */ f32 closestSecretDistSq;
    /* 0x11DF0 */ s8 idleType; // mm's (PLAYER_IDLE_*)
    /* 0x11DF1 */ u8 viewMode; // PLAYER_VIEW_* (PLAYER_VIEW_MODE); mm's unk_AA5
    /* 0x11DF2 */ char unk_11DF2[0xE];
    /* 0x11E00 */ s16 unk_11E00; // Player_StartMode_Telescope clears it
    /* 0x11E02 */ char unk_11E02[0x4];
    /* 0x11E06 */ Vec3s headLimbRot;  // mm's name, at mm's offset plus 0x1135A
    /* 0x11E0C */ Vec3s upperLimbRot; // mm's name
    /* 0x11E12 */ char unk_11E12[0x6];
    /* 0x11E18 */ f32 unk_ABC;                           // mm's name
    /* 0x11E1C */ f32 unk_AC0;                           // mm's name (ObjKendoKanban_Settled sets it)
    /* 0x11E20 */ PlayerUpperActionFunc upperActionFunc; // mm's
    /* 0x11E24 */ f32 skelAnimeUpperBlendWeight;         // mm's
    /* 0x11E28 */ char unk_11E28[0x4];
    /* 0x11E2C */ u16 unk_ACC; // mm's unk_ACC (func_800B7128 reads a halfword)
    /* 0x11E2E */ char unk_11E2E[0x2];
    /* 0x11E30 */ f32 speedXZ;
    /* 0x11E34 */ s16 yaw; // what DynaPolyActor_TransformCarriedActor turns with a rotating platform
    /* 0x11E36 */ s16 parallelYaw;
    /* 0x11E38 */ u16 underwaterTimer;     // mm's name
    /* 0x11E3A */ s8 meleeWeaponAnimation; // PLAYER_MWA_*; the game reads it signed (LDRSB), as mm declares it
    /* 0x11E3B */ s8 meleeWeaponState;
    /* 0x11E3C */ s8 unk_ADC;               // mm's name, at mm's offset plus 0x11360
    /* 0x11E3D */ s8 unk_ADD;               // mm's name; func_8083FCF0 reads it signed (0x21FC94)
    /* 0x11E3E */ u8 controlStickDataIndex; // where controlStickSpinAngles was written last
    /* 0x11E3F */ u8 unk_11E3F;
    /* 0x11E40 */ s8 controlStickSpinAngles[6]; // mm keeps 4; its frames are shorter
    /* 0x11E46 */ char unk_11E46[0x6];
    /* 0x11E4C */ union {
        s8 actionVar1;
    } av1; // mm's av1 (EnToto_SoundCheck)
    /* 0x11E4D */ char unk_11E4D[0x1];
    /* 0x11E4E */ union {
        s16 actionVar2;
        s16 csDelayTimer; // mm's (Player_Action_StartWarpSongArrive)
    } av2;                // mm's av2 (BossHakugin_Throw)
    /* 0x11E50 */ char unk_11E50[0x4];
    /* 0x11E54 */ Vec3f unk_AF0[2]; // mm's name, at mm's offset plus 0x11364 like unk_B08
    /* 0x11E6C */ f32 unk_B08;      // mm's name; the great fairy's training compares it with 0.85f
    /* 0x11E70 */ f32 unk_B0C;      // mm's name, at mm's offset plus 0x11364 like unk_B08
    /* 0x11E74 */ f32 unk_B10[6];   // mm's name, at mm's offset plus 0x11364
    /* 0x11E8C */ s16 unk_B28;      // mm's name, at mm's offset plus 0x11364 like unk_B08 (FUN_0023bd34 tests it for 0)
    /* 0x11E8E */ s16 unk_11E8E;    // FUN_0020ec38 sets it; FUN_001fad04 counts it down
    /* 0x11E90 */ char unk_11E90[0x1];
    /* 0x11E91 */ u8 unk_B2B;    // mm's: EnOt's func_80B5CEC8 sets 29 near the seahorse
    /* 0x11E92 */ s16 unk_11E92; // FUN_003e07f0 sets it to 58
    /* 0x11E94 */ char unk_11E94[0xC];
    /* 0x11EA0 */ f32 unk_B38; // mm's name, at mm's offset plus 0x11368 like unk_B40 (FUN_00221488)
    /* 0x11EA4 */ char unk_11EA4[0x4];
    /* 0x11EA8 */ f32 unk_B40; // mm's name, at mm's offset plus 0x11368 like turnRate (Player_UpperAction_4)
    /* 0x11EAC */ char unk_11EAC[0x4];
    /* 0x11EB0 */ f32 unk_B48; // mm's name, at mm's offset plus 0x11368
    /* 0x11EB4 */ char unk_11EB4[0x2];
    /* 0x11EB6 */ s16 turnRate; // mm's
    /* 0x11EB8 */ char unk_11EB8[0x4];
    /* 0x11EBC */ f32 yDistToLedge; // mm's name
    /* 0x11EC0 */ char unk_11EC0[0x6];
    /* 0x11EC6 */ u8 textboxBtnCooldownTimer; // mm's is an s8
    /* 0x11EC7 */ char unk_11EC7[0x3];
    /* 0x11ECA */ s16 unk_B62; // mm's name, at mm's offset plus 0x11368 like turnRate
    /* 0x11ECC */ char unk_11ECC[0x1];
    /* 0x11ECD */ u8 unk_11ECD; // FUN_00227a68 sets it to 60, or 10
    /* 0x11ECE */ char unk_11ECE[0x2];
    /* 0x11ED0 */ s16 fallStartHeight; // mm's
    /* 0x11ED2 */ s16 fallDistance;    // mm's, at mm's offset plus 0x11368 like turnRate
    /* 0x11ED4 */ char unk_11ED4[0x8];
    /* 0x11EDC */ s32 unk_11EDC; // the floor's kind: FUN_00220374 picks its dust by it
    /* 0x11EE0 */ u8 unk_B74;    // mm's names, after their offsets there (func_800B8D50)
    /* 0x11EE1 */ u8 unk_B75;
    /* 0x11EE2 */ s16 unk_B76;
    /* 0x11EE4 */ f32 unk_B78;
    /* 0x11EE8 */ f32 unk_B7C;
    /* 0x11EEC */ char unk_11EEC[0x6];
    /* 0x11EF2 */ s16 unk_11EF2; // FUN_002082ec and FUN_00200ab4 clear it
    /* 0x11EF4 */ char unk_11EF4[0x4];
    /* 0x11EF8 */ s16 unk_B8C; // mm's name (EnHakurock_Stalactite_StuckInGround sets 4)
    /* 0x11EFA */ char unk_11EFA[0xE];
    /* 0x11F08 */ WeaponInfo meleeWeaponInfo[3];
    /* 0x11FA4 */ MtxF unk_11FA4;
    /* 0x11FD4 */ MtxF shieldMf;
    /* 0x12004 */ char unk_12004[0x3A];
    /* 0x1203E */ u8 bodyIsBurning;       // mm's name
    /* 0x1203F */ u8 bodyFlameTimers[17]; // mm's name; one fewer than mm's
    /* 0x12050 */ u8 unk_D57;             // mm's (func_800BC270)
    /* 0x12051 */ u8 unk_12051;           // 4 with a sword on B lets FUN_0020ba34 hold
    /* 0x12052 */ char unk_12052[0x6];
    /* 0x12058 */ AfterPutAwayFunc afterPutAwayFunc; // mm's
    /* 0x1205C */ s8 invincibilityTimer;
    /* 0x1205D */ char unk_1205D[0x3];
    /* 0x12060 */ char unk_12060[0x4C];
    /* 0x120AC */ void* unk_120AC;           // MM3D's: the skeleton playerInit is given
    /* 0x120B0 */ struct ZARInfo* unk_120B0; // MM3D's: the object's archive
    /* 0x120B4 */ struct ZARInfo* unk_120B4; // MM3D's: the archive of object 0x285
    /* 0x120B8 */ char unk_120B8[0x4];
    /* 0x120BC */ Vec3f unk_120BC;
    /* 0x120C8 */ char unk_120C8[0x20]; // MM3D's: a Unk63A7B8
    /* 0x120E8 */ char unk_120E8[0x46C];
    /* 0x12554 */ void* unk_12554; // MM3D's: a model of FUN_00203a30
    /* 0x12558 */ char unk_12558[0x60];
    /* 0x125B8 */ Vec3s lookBase; // PLAYER_LOOK_BASE
    /* 0x125BE */ char unk_125BE[0x3FE];
    /* 0x129BC */ u32 lookFlags; // PLAYER_LOOK_* (PLAYER_LOOK_FLAGS)
    /* 0x129C0 */ char unk_129C0[0xC];
    /* 0x129CC */ struct Input* pad; // the pad state the player reads
    /* 0x129D0 */ u8* unk_129D0;     // FUN_001e0eb0 tests its first byte's bit 3
    /* 0x129D4 */ char unk_129D4[0x8];
    /* 0x129DC */ struct Unk1D7194* unk_129DC; // MM3D's
    /* 0x129E0 */ char unk_129E0[0x5C];
    /* 0x12A3C */ MtxF* unk_12A3C; // FUN_0059c1e0 lights materials through it
    /* 0x12A40 */ char unk_12A40[0x54];
    /* 0x12A94 */ f32 unk_12A94; // how far that reaches
    /* 0x12A98 */ char unk_12A98[0x9];
    /* 0x12AA1 */ u8 unk_12AA1; // FUN_001ddfb0 sets it to 29
    /* 0x12AA2 */ char unk_12AA2[0x42];
    /* 0x12AE4 */ f32 unk_12AE4; // FUN_001ddfb0: 1 - curFrame / endFrame
    /* 0x12AE8 */ char unk_12AE8[0x2];
    /* 0x12AEA */ s16 unk_12AEA; // an actor id; FUN_0059c4f0 resets it to -1 when it matches
    /* 0x12AEC */ char unk_12AEC[0x1];
    /* 0x12AED */ u8 unk_12AED; // flags FUN_00231fc8 ORs in (8 from the cutscene manager)
    /* 0x12AEE */ char unk_12AEE[0xFE];
    // mm's (PLAYER_BODYPART_MAX of them); FUN_0022323c returns one. Only 17 fit before EnTest3's own fields at 0x12CB8,
    // and Goht's flashes pick one of 17 where mm picks one of 18.
    /* 0x12BEC */ Vec3f bodyPartsPos[PLAYER_BODYPART_MAX - 1];
} Player; // size = 0x12CB8

// mm's Player_StopHorizontalMovement.
static inline void Player_StopHorizontalMovement(Player* self) {
    self->speedXZ = 0.0f;
    self->actor.speed = 0.0f;
}

extern PlayerStatics D_0068D59C;
extern s8 D_0068F800[];                  // mm's sItemItemActions
extern s8 D_0068DFEA[];                  // mm's sActionHandlerList4
extern s8 D_0068DFFD[];                  // mm's sActionHandlerListIdle
extern BlureColors D_006908D1[];         // mm's D_8085CF88
extern PlayerCsActionEntry D_0068FE10[]; // mm's sPlayerCsActionInitFuncs
extern PlayerCsActionEntry D_00690330[]; // mm's sPlayerCsActionUpdateFuncs

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_player_actor/z_player.c: struct_8085E368,
// where Player_CsAction_19's sparkle appears.
typedef struct struct_8085E368 {
    /* 0x0 */ Vec3s base;
    /* 0x6 */ Vec3s range;
} struct_8085E368; // size = 0xC

extern s32 D_00691170[];             // animation indices by form (mm's D_8085E354)
extern struct_8085E368 D_00691184[]; // by form (mm's D_8085E368)
// mm's GetItemEntry, as far as FUN_00230e44 (0x230EA4, 0x230F10) and FUN_001fb9f8 (0x1FBAE4) read it.
typedef struct GetItemEntry {
    /* 0x0 */ u8 itemId; // mm's name
    /* 0x1 */ char unk_1[0x1];
    /* 0x2 */ s16 gid;   // mm's name
    /* 0x4 */ u8 textId; // mm's name
    /* 0x5 */ char unk_5[0x3];
} GetItemEntry; // size = 0x8

extern GetItemEntry D_0068F220[]; // mm's sGetItemTable
extern s8 D_0068DFF3[];           // mm's sActionHandlerList5
extern AnimSfxEntry D_0068FD80[]; // MM3D's, for FUN_00507e14's animation 408
extern AnimSfxEntry D_00690B5C[]; // mm's D_8085D604
extern AnimSfxEntry D_00690B7C[]; // mm's D_8085D60C
extern AnimSfxEntry D_00690B9C[]; // MM3D's, for the giant's mask
extern AnimSfxEntry D_00690B6C[]; // MM3D's, for FUN_002302b4's other animation
extern s32 D_0068D820[];          // mm's D_8085CFBC, as animation indices
extern s32 D_0068D828[];          // mm's D_8085CFC4

// mm's sActionHandlerList10
extern s8 DAT_0068d5e0[];

#endif
