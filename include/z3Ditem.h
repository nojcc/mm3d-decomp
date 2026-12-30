// Items, inventory slots, upgrades and item icons (docs/items.md).
#ifndef MM3D_Z3DITEM_H
#define MM3D_Z3DITEM_H

#include "types.h"
#include "z3Dactor.h"
#include "z3Dcollision.h"

// Item buttons, in this order in both arrays (docs/items.md).
#define EQUIP_BUTTON_B 0
#define EQUIP_BUTTON_Y 1
#define EQUIP_BUTTON_X 2
#define EQUIP_BUTTON_I 3
#define EQUIP_BUTTON_II 4
#define ITEM_OCARINA 0x00
#define ITEM_SWORD_GREAT_FAIRY 0x10
#define ITEM_MASK_GREAT_FAIRY 0x40
#define ITEM_MASK_ROMANI 0x3C
#define ITEM_BOW 0x01
#define ITEM_ARROW_FIRE 0x02
#define ITEM_ARROW_ICE 0x03
#define ITEM_ARROW_LIGHT 0x04
#define ITEM_BOMB 0x06
#define ITEM_BOMBCHU 0x07
#define ITEM_DEKU_STICK 0x08
#define ITEM_DEKU_NUT 0x09
#define ITEM_MAGIC_BEANS 0x0A
#define ITEM_POWDER_KEG 0x0C
#define ITEM_PICTOGRAPH_BOX 0x0D
#define ITEM_HOOKSHOT 0x0F
#define ITEM_BOTTLE 0x12 // empty
#define ITEM_SHIELD_MIRROR 0x52
#define ITEM_POTION_RED 0x13
#define ITEM_POTION_GREEN 0x14
#define ITEM_POTION_BLUE 0x15
#define ITEM_FISHING_ROD 0x5C // mm's
#define ITEM_REMAINS_ODOLWA 0x5D
#define ITEM_FAIRY 0x16
#define ITEM_HOT_SPRING_WATER 0x20
#define ITEM_HYLIAN_LOACH 0x26 // mm's; Inventory_UpdateBottleItem starts its timer
#define ITEM_OBABA_DRINK 0x27  // Madame Aroma's drink, in a bottle
#define ITEM_MOONS_TEAR 0x28
#define ITEM_SWORD_KOKIRI 0x4D
#define ITEM_SWORD_RAZOR 0x4E
#define ITEM_SWORD_GILDED 0x4F
#define ITEM_SWORD_DEITY 0x50
#define ITEM_BOMB_BAG_20 0x56
#define ITEM_BOMB_BAG_30 0x57
#define ITEM_BOMB_BAG_40 0x58
#define ITEM_DEKU_NUTS_5 0x8D
#define ITEM_DEKU_NUTS_10 0x8E
#define ITEM_BOMBS_5 0x8F
#define ITEM_BOMBS_10 0x90
#define ITEM_BOMBS_20 0x91
#define ITEM_BOMBS_30 0x92
// The transformation masks, the masks' first four: Deku, Goron, Zora, Fierce Deity.
#define ITEM_ROOM_KEY 0x2D
#define ITEM_LETTER_TO_KAFEI 0x2F
#define ITEM_MASK_DEKU 0x32
#define ITEM_MASK_GORON 0x33
#define ITEM_MASK_ZORA 0x34
#define ITEM_MASK_FIERCE_DEITY 0x35
#define ITEM_MASK_TRUTH 0x36
#define ITEM_MASK_KAFEIS_MASK 0x37
#define ITEM_MASK_ALL_NIGHT 0x38
#define ITEM_MASK_BUNNY 0x39
#define ITEM_MASK_KEATON 0x3A
#define ITEM_MASK_GARO 0x3B
#define ITEM_MASK_CIRCUS_LEADER 0x3D
#define ITEM_MASK_POSTMAN 0x3E
#define ITEM_SKULL_TOKEN 0x6E
#define ITEM_MASK_COUPLE 0x3F
#define ITEM_MASK_GIBDO 0x41
#define ITEM_MASK_DON_GERO 0x42
#define ITEM_MASK_KAMARO 0x43
#define ITEM_MASK_CAPTAIN 0x44
#define ITEM_MASK_STONE 0x45
#define ITEM_MASK_BREMEN 0x46
#define ITEM_MASK_BLAST 0x47
#define ITEM_MASK_SCENTS 0x48
#define ITEM_MASK_GIANT 0x49
#define ITEM_FC 0xFC // mm's
#define ITEM_FD 0xFD // mm's
#define ITEM_NONE 0xFF
#define SLOT_OCARINA 0 // SaveData.items
#define SLOT_NONE 0xFF
#define SLOT_BOW 1
#define SLOT_BOMB 6
#define SLOT_PICTOGRAPH_BOX 13
#define SLOT_HOOKSHOT 15
#define MASK_SLOTS_FIRST 24
#define SLOT_MASK_BUNNY 32
#define BOTTLE_SLOTS_FIRST 48
#define INVENTORY_SLOTS 55 // items, masks, then seven bottles (docs/items.md)

// SaveData.upgrades: the wallet, 0 holds 99 rupees and 1 holds 200.
#define UPGRADE_WALLET_SHIFT 12
#define UPGRADE_WALLET_MASK 0x3000
// SaveData.upgrades' fields, the index into gUpgradeMasks, gUpgradeShifts and gUpgradeCapacities.
#define UPGRADE_QUIVER 0
#define UPGRADE_BOMB_BAG 1
#define UPGRADE_WALLET 4
#define UPGRADE_STICKS 6
#define UPGRADE_NUTS 7
#define UPGRADE_COUNT 8

// SaveData.equipment.swordShield's fields, the index into gEquipMasks and gEquipShifts; from zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, include/z64save.h.
#define EQUIP_TYPE_SWORD 0
#define EQUIP_TYPE_SHIELD 1
#define EQUIP_VALUE_SHIELD_NONE 0
#define EQUIP_VALUE_SHIELD_HERO 1
// MM3D reads the mask first, where mm reads the equipment first: func_808FA4F4 (En_Rr) matches only so (FUN_002b8a4c,
// En_GirlA, matches either way).
#define GET_CUR_EQUIP_VALUE(equip) \
    ((gEquipMasks[equip] & gCommonData.save.equipment.swordShield) >> gEquipShifts[equip])
#define GET_CUR_UPG_VALUE(upg) ((gCommonData.save.upgrades & gUpgradeMasks[upg]) >> gUpgradeShifts[upg])
#define CUR_CAPACITY(upg) gUpgradeCapacities[upg][GET_CUR_UPG_VALUE(upg)]

#define UPGRADE_LEVELS 4

// sItemIconFrames: no icon.
#define ITEM_ICON_NONE 0xFF
#define ITEM_ICON_COUNT 0xA0

extern uint8_t sItemIconFrames[ITEM_ICON_COUNT];                   // 0x006562F0
extern uint8_t gUpgradeShifts[UPGRADE_COUNT];                      // 0x00626C54
extern uint32_t gUpgradeNegMasks[UPGRADE_COUNT];                   // 0x00626CDC
extern uint16_t gEquipMasks[];                                     // 0x00626D4C
extern uint8_t gEquipShifts[];                                     // 0x00626D7C
extern uint32_t gBitFlags[32];                                     // 0x00626C5C
extern uint8_t gItemSlots[];                                       // 0x00626CFC
extern uint32_t gUpgradeMasks[UPGRADE_COUNT];                      // 0x00626D5C
extern uint16_t gUpgradeCapacities[UPGRADE_COUNT][UPGRADE_LEVELS]; // 0x00626D80

// What an Item_DropCollectible drop is (its params' low byte); from zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, include/z_en_item00.h. EnScopecoin_CheckCollectible drops ITEM00_RUPEE_RED with MM3D's value.
typedef enum Item00Type {
    /* 0x00 */ ITEM00_RUPEE_GREEN,
    /* 0x01 */ ITEM00_RUPEE_BLUE,
    /* 0x02 */ ITEM00_RUPEE_RED,
    /* 0x03 */ ITEM00_RECOVERY_HEART,
    /* 0x04 */ ITEM00_BOMBS_A,
    /* 0x05 */ ITEM00_ARROWS_10,
    /* 0x06 */ ITEM00_HEART_PIECE,
    /* 0x07 */ ITEM00_HEART_CONTAINER,
    /* 0x08 */ ITEM00_ARROWS_30,
    /* 0x09 */ ITEM00_ARROWS_40,
    /* 0x0A */ ITEM00_ARROWS_50,
    /* 0x0B */ ITEM00_BOMBS_B,
    /* 0x0C */ ITEM00_DEKU_NUTS_1,
    /* 0x0D */ ITEM00_DEKU_STICK,
    /* 0x0E */ ITEM00_MAGIC_JAR_BIG,
    /* 0x0F */ ITEM00_MAGIC_JAR_SMALL,
    /* 0x10 */ ITEM00_MASK,
    /* 0x11 */ ITEM00_SMALL_KEY,
    /* 0x12 */ ITEM00_FLEXIBLE,
    /* 0x13 */ ITEM00_RUPEE_HUGE,
    /* 0x14 */ ITEM00_RUPEE_PURPLE,
    /* 0x15 */ ITEM00_3_HEARTS,
    /* 0x16 */ ITEM00_SHIELD_HERO,
    /* 0x17 */ ITEM00_DEKU_NUTS_10,
    /* 0x18 */ ITEM00_NOTHING,
    /* 0x19 */ ITEM00_BOMBS_0,
    /* 0x1A */ ITEM00_BIG_FAIRY,
    /* 0x1B */ ITEM00_MAP,
    /* 0x1C */ ITEM00_COMPASS,
    /* 0x1D */ ITEM00_MUSHROOM_CLOUD,

    /* 0xFF */ ITEM00_NO_DROP = -1
} Item00Type;

// A collectible on the ground (rupee, heart, ...); the N64 game's EnItem00, as far as the functions
// here read it. unk1A4 is 0xC0 bytes later than the N64 game's (ObjMure3's func_8098F680).
struct EnItem00;
typedef void (*EnItem00ActionFunc)(struct EnItem00*, struct PlayState*);

typedef struct EnItem00 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnItem00ActionFunc actionFunc;
    /* 0x1FC */ s16 collectibleFlag;
    /* 0x1FE */ s16 getItemId;
    /* 0x200 */ s16 unk14C;
    /* 0x202 */ s16 unk14E;
    /* 0x204 */ s16 unk150;
    /* 0x206 */ s16 unk152; // the N64 game's names, after their offsets there
    /* 0x208 */ f32 unk154;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ s8 unk1A4;
    /* 0x265 */ char unk_265[0x3];
    /* 0x268 */ void* model; // MM3D's
} EnItem00;                  // size = 0x26C

// What an actor gives (Actor_OfferGetItem); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64item.h, as far
// as it is used.
#define GI_NONE 0x00
#define GI_RUPEE_GREEN 0x01
#define GI_RUPEE_BLUE 0x02
#define GI_RUPEE_RED 0x04 // EnTrt_PayForMushroom's offer
#define GI_RUPEE_10 0x03
#define GI_RUPEE_HUGE 0x07
#define GI_WALLET_ADULT 0x08
#define GI_RECOVERY_HEART 0x0A
#define GI_HEART_PIECE 0x0C
#define GI_QUIVER_30 0x22
#define GI_REMAINS_ODOLWA 0x55
#define GI_MASK_DEKU 0x78
#define GI_MASK_FIERCE_DEITY 0x7B
#define GI_MASK_KEATON 0x80
#define GI_LETTER_TO_MAMA 0xA1
#define GI_MASK_GARO 0x81
#define GI_MASK_ROMANI 0x82
#define GI_MASK_CIRCUS_LEADER 0x83
#define GI_PENDANT_OF_MEMORIES 0xAB
#define GI_HEART_CONTAINER 0x0D
#define GI_MOONS_TEAR 0x96
#define GI_DEED_LAND 0x97
#define GI_DEKU_STICKS_1 0x19
#define GI_MAGIC_BEANS 0x35
#define GI_OCARINA_OF_TIME 0x4C
#define GI_BOMBERS_NOTEBOOK 0x50
#define GI_POTION_RED_BOTTLE 0x59
#define GI_POTION_RED 0x5B
#define GI_MASK_KAMARO 0x89
#define GI_MASK_BREMEN 0x8C
#define GI_MASK_BLAST 0x8D
#define GI_MASK_KAFEIS_MASK 0x8F
#define GI_MILK 0x92
#define GI_TINGLE_MAP_CLOCK_TOWN 0xB4
#define GI_TINGLE_MAP_WOODFALL 0xB5
#define GI_TINGLE_MAP_SNOWHEAD 0xB6
#define GI_TINGLE_MAP_ROMANI_RANCH 0xB7
#define GI_TINGLE_MAP_GREAT_BAY 0xB8
#define GI_TINGLE_MAP_STONE_TOWER 0xB9
#define GI_RUPEE_PURPLE 0xBA // MM3D's id; mm's is 0x05
#define GI_MAX 0xBB          // MM3D's count

#endif
