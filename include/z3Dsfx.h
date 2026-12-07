// Sound effect ids, as MM3D's calls pass them; the names are the N64 game's for the same call. An enemy sound's id is
// the N64 game's enemy-bank id + 0xFFCC68 (NA_SE_EN_STALKID_ATTACK: 0x3831 there, 0x1000499 here).
#ifndef MM3D_Z3DSFX_H
#define MM3D_Z3DSFX_H

// EnMinideath_Dead's sound, played every frame; the N64 game's passes NA_SE_EN_COMMON_EXTINCT_LEV - SFX_FLAG.
#define NA_SE_EN_COMMON_EXTINCT_LEV 0x1000688
// EffectSsEnFire_SpawnVec3f's ignition sound; the N64 game's 0x2822.
#define NA_SE_EV_FLAME_IGNITION 0x1000278
#define NA_SE_EV_BOMBERS_WALK 0x1000382
#define NA_SE_EV_BOMBERS_LAND 0x1000383
#define NA_SE_EV_BUTTERFRY_TO_FAIRY 0x100033D
#define NA_SE_PL_SIT_ON_HORSE 0x1000033
#define NA_SE_EV_CONVEYOR_SHUTTER_OPEN 0x1000401
// EnElfgrp's fairy group, played every frame; the N64 game's 0x2988 with SFX_FLAG off.
#define NA_SE_SY_SPIRAL_DASH 0x10007C5
#define NA_SE_EV_KID_HORSE_NEIGH 0x100029A
#define NA_SE_EV_IKANA_BLOCK_SWITCH 0x10003FC
#define NA_SE_EN_PAMET_DEAD 0x1000562
#define NA_SE_EN_AKINDONUTS_HIDE 0x10005EF
#define NA_SE_EV_OBJECT_STICK 0x100041E
#define NA_SE_EV_COW_CRY 0x1000335
#define NA_SE_EV_GLASSBROKEN_IMPACT 0x1000350
#define NA_SE_EN_PIRATE_ATTACK 0x1000600
#define NA_SE_EN_PO_DISAPPEAR 0x10004DC
#define NA_SE_EN_COMMON_WATER_SLW 0x1000529
#define NA_SE_EN_OCTAROCK_JUMP 0x100052A
#define NA_SE_EN_DAIOCTA_LAND 0x100052B
#define NA_SE_EN_DAIOCTA_SINK 0x100052C
#define NA_SE_EN_COMMON_WATER_MID 0x100052D
#define NA_SE_EN_DEKU_MOUTH 0x10004C4
#define NA_SE_EN_DEKU_ATTACK 0x10004C5
#define NA_SE_EN_MIZUBABA1_MOUTH 0x10004C8
#define NA_SE_EN_MIZUBABA1_ATTACK 0x10004C9
#define NA_SE_EN_STALKID_ATTACK 0x1000499
#define NA_SE_EN_STALKID_APPEAR 0x10005EE
#define NA_SE_EN_STALKID_DAMAGE 0x100049A
#define NA_SE_EN_STALKID_DEAD 0x100049B
#define NA_SE_EN_PO_ROLL 0x1000556
#define NA_SE_EV_BLOCK_BOUND 0x100028B
#define NA_SE_EV_DIVE_INTO_WATER_L 0x100031B
#define NA_SE_IT_BOMB_EXPLOSION 0x10001F5
#define NA_SE_EN_OCTAROCK_DEAD1 0x100052E
#define NA_SE_EV_STONE_SWITCH_ON 0x10002A5
#define NA_SE_EV_FAIRY_GROUP_FRY 0x10003DE
#define NA_SE_EN_BAKUO_APPEAR 0x1000631
#define NA_SE_EN_AMOS_VOICE 0x10004B0
// MsgEvent_PlayError's sound; the N64 game's 0x4806.
#define NA_SE_SY_ERROR 0x1000772
// ObjHgdoor's door; the N64 game's 0x298A.
#define NA_SE_EV_WOOD_DOOR_OPEN_SPEEDY 0x10003E0
// EnHitTag's rupee sound; the N64 game's 0x4803.
#define NA_SE_SY_GET_RUPY 0x100076F

// The sequence an object's sound plays in (Audio_PlayObjSoundBgm); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/tables/sequence_table.h.
#define NA_BGM_GENERAL_SFX 0

#endif
