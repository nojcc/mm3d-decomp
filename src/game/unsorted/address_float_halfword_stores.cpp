/* armcc 5.04 b82 matched TU. */
/* Stores a function address, a float argument, or a halfword. No assert string names the file. */
#include "global.h"
#include "game/actors/Actor_249/z_actor_249.h"
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"
#include "game/actors/En_Kusa2/z_en_kusa2.h"
#include "game/actors/Obj_Mure/z_obj_mure.h"
#include "game/actors/Obj_Switch/z_obj_switch.h"
#include "game/actors/En_Fu_Kago/z_en_fu_kago.h"
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"
#include "sound/track.h"

extern "C" {

void FUN_003106b0(void);
void FUN_0046e618(EnKusa2* self, PlayState* play);   // 0x46E618
void FUN_0047f6b8(EnKendoJs* self, PlayState* play); // 0x47F6B8
void FUN_00491c80(void);

void FUN_002ae8a4(Unk4C8100* self) {
    self->actionFunc = FUN_00528848;
}

void FUN_002d296c(ObjMure* self, PlayState* play) {
    self->actionFunc = ObjMure_CulledState;
}

void FUN_003ec8fc(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_EyeSwitchClosing;
}

void FUN_00416f38(char* self) {
    *(void**)(self + 524) = (void*)FUN_003106b0;
}

void FUN_00418618(ObjSwitch* self) {
    self->actionFunc = ObjSwitch_LargeFloorSwitchRiseUp;
}

void FUN_00425c54(EnFuKago* self) {
    self->actionFunc = func_80ACF9A8;
}

void FUN_004afcdc(EnKusa2* self, PlayState* play) {
    self->actionFunc = FUN_0046e618;
}

void FUN_004e0218(EnKusa2* self) {
    self->actionFunc = FUN_0046e618;
}

void FUN_004e3204(EnKendoJs* self) {
    self->actionFunc = FUN_0047f6b8;
}

void FUN_004e3a30(EnRailSkb* self) {
    self->actionFunc = FUN_00481db4;
}

void FUN_004e7ca4(char* self) {
    *(void**)(self + 3836) = (void*)FUN_00491c80;
}

void FUN_005d77d8(Unk63B520* self, f32 value) {
    self->state.unk_E8 = value;
}

void FUN_005d7874(Unk63B520* self, f32 value) {
    self->unk_018 = value;
}

void FUN_005d7a04(Unk63B520* self, f32 value) {
    self->unk_014 = value;
}

void FUN_005d7ec8(Unk63B520* self, f32 value) {
    self->unk_010 = value;
}

void FUN_005d7f94(Unk63B520* self, f32 value) {
    self->unk_00C = value;
}

void FUN_005d8114(Unk63B520* self, f32 value) {
    self->unk_008 = value;
}

void FUN_004eb9a8(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004eb9b8(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004eb9c8(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004ebf80(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004f5e84(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004f5e94(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004f5ea4(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}
}
