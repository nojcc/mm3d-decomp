/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hunsui/z_obj_hunsui.c. Function body unchanged but for switchFlagOffset and val3,
 * declared at the top of the function as the identical FUN_00411550 in z_bg_dblue_movebg.c declares them (the game's
 * two copies are the same bytes). D_80B9DC70 is a global, so it has a section of its own, placed at 0x68AE60
 * (symbols/data.csv).
 * func_80B9CE64 and func_80B9D120 are mm's but for `this` and MM3D's edits: unk_18A steps by 0x4BD (mm's 0x71C,
 * 30 frames a second), unk_188 counts past 60 (mm's 40), the sine is taken without mm's `sins` local
 * (`unk_198 = Math_SinS(unk_18A) * unk_190`), and each `unk_178 == <constant>` test compares unk_178 with
 * unk_174, just set to that constant. func_80B9CE64 clears unk_194 before unk_188 and unk_186 where mm clears
 * it after them. func_80B9D4D0 sets unk_174 before setting bit 0x10 of unk_172 (mm sets it after). mm's
 * D_80B9DED8 is PlayState's, and roomCtx.curRoom.num and roomCtx.prevRoom.num are PlayState's roomNum and
 * prevRoomNum. func_80B9D094 and func_80B9D4D0 are static because MM3D inlines them; func_80B9C450 is
 * FUN_004116ac.
 * FUN_00409e04 (mm's ObjHunsui_Destroy) also frees MM3D's model (0x409E20).
 * func_80B9D0FC is mm's but for `this`. */
#include "game/actors/Obj_Hunsui/z_obj_hunsui.h"

extern "C" {

typedef struct {
    /* 0x0 */ u8 unk_00;
    /* 0x1 */ u8 unk_01;
} ObjHansuiStruct; // size = 0x2

ObjHansuiStruct D_80B9DC70[] = {
    { 1, 1 }, { 1, 0 }, { 2, 3 }, { 2, 1 }, { 2, 2 }, { 2, 0 }, { 3, 7 },
    { 3, 3 }, { 3, 5 }, { 3, 1 }, { 3, 6 }, { 3, 2 }, { 3, 4 }, { 3, 0 },
};

s32 FUN_004116ac(PlayState* play, s32 switchFlagBase, s32 arg2) {
    s32 sp2C = 1;
    s32 switchFlagOffset;
    s32 val3;

    if (arg2 < ARRAY_COUNT(D_80B9DC70)) {
        switchFlagOffset = D_80B9DC70[arg2].unk_00;
        val3 = D_80B9DC70[arg2].unk_01;

        while (switchFlagOffset--) {
            if ((1 << switchFlagOffset) & val3) {
                if (!Flags_GetSwitch(play, switchFlagBase + switchFlagOffset)) {
                    sp2C = 0;
                    break;
                }
            } else if (Flags_GetSwitch(play, switchFlagBase + switchFlagOffset)) {
                sp2C = 0;
                break;
            }
        }
    } else {
        sp2C = 0;
        switch (arg2) {
            case 14:
                if (!Flags_GetSwitch(play, switchFlagBase)) {
                    sp2C = 1;
                }

                if (Flags_GetSwitch(play, switchFlagBase + 1) && Flags_GetSwitch(play, switchFlagBase + 2) &&
                    Flags_GetSwitch(play, switchFlagBase + 3)) {
                    sp2C += 2;
                }
                break;

            case 15:
                if (!Flags_GetSwitch(play, switchFlagBase) ||
                    (Flags_GetSwitch(play, switchFlagBase + 1) && Flags_GetSwitch(play, switchFlagBase + 2) &&
                     Flags_GetSwitch(play, switchFlagBase + 3))) {
                    sp2C = 1;
                }
                break;

            default:
                break;
        }
    }
    return sp2C;
}

void func_80B9CE64(ObjHunsui* self, PlayState* play) {
    s32 sp2C;

    if (!(self->unk_172 & 2)) {
        func_80B9C5E8(self, play);
    }

    self->unk_18A += 0x4BD;
    Math_SmoothStepToF(&self->unk_190, self->unk_194, 1.0f, 0.2f, 0.01f);

    sp2C = FUN_004116ac(play, self->switchFlag, self->unk_164);

    if (!(self->unk_172 & 1)) {
        if (sp2C != self->unk_180) {
            self->csId = self->csIdList[0];
            self->unk_172 |= 0x40;
        }
    }

    if ((self->unk_172 & 1) || (sp2C != 0)) {
        self->unk_172 &= ~2;
        if (self->unk_186 == 0) {
            self->unk_172 |= 0x10;
            self->unk_174 = 240.0f;
            if (self->unk_178 == self->unk_174) {
                if (self->unk_188++ > 60) {
                    self->unk_194 = 0.0f;
                    self->unk_188 = 0;
                    self->unk_186 = 1;
                } else {
                    self->unk_194 = 8.0f;
                }
            }
        } else {
            self->unk_174 = 30.0f;
            if (self->unk_178 == self->unk_174) {
                if (self->unk_188++ > 60) {
                    self->unk_194 = 0.0f;
                    self->unk_188 = 0;
                    self->unk_186 = 0;
                } else {
                    self->unk_194 = 8.0f;
                }
            }
        }
    } else {
        self->unk_174 = -30.0f;
        if (self->unk_178 == self->unk_174) {
            self->unk_172 &= ~0x10;
            self->unk_172 |= 2;
        }
    }

    self->unk_198 = Math_SinS(self->unk_18A) * self->unk_190;
    if (!(self->unk_172 & 0x40)) {
        Math_SmoothStepToF(&self->unk_178, self->unk_174, 0.6f, 10.5f, 0.05f);
    }

    self->dyna.actor.world.pos.y = self->unk_198 + (self->dyna.actor.home.pos.y + self->unk_178);
    self->unk_180 = sp2C;
}

static void func_80B9D094(ObjHunsui* self, PlayState* play) {
    self->unk_18A += 0x4BD;
    Math_SmoothStepToF(&self->unk_190, self->unk_194, 1.0f, 0.2f, 0.01f);
    self->unk_198 = Math_SinS(self->unk_18A) * self->unk_190;
}

void func_80B9D0FC(ObjHunsui* self, PlayState* play) {
    self->unk_174 = -30.0f;
    self->actionFunc = func_80B9D120;
}

static void func_80B9D4D0(ObjHunsui* self, PlayState* play);

void func_80B9D120(ObjHunsui* self, PlayState* play) {
    if (((self->unk_160 == OBJHUNSUI_F000_5) || (self->unk_160 == OBJHUNSUI_F000_6)) &&
        (self->unk_16C != play->roomNum) && (self->unk_16C != play->prevRoomNum) &&
        ((self->unk_16D != play->roomNum) && (self->unk_16D != play->prevRoomNum))) {
        switch (self->unk_160) {
            case OBJHUNSUI_F000_5:
                play->D_80B9DED8.unk_01 = 0;
                break;

            case OBJHUNSUI_F000_6:
                play->D_80B9DED8.unk_02 = 0;
                break;
        }
        Actor_Kill(&self->dyna.actor);
        return;
    }

    func_80B9D094(self, play);
    if (!(self->unk_172 & 0x40)) {
        Math_SmoothStepToF(&self->unk_178, self->unk_174, 0.6f, 10.5f, 0.05f);
    }

    self->dyna.actor.world.pos.y = self->unk_198 + (self->dyna.actor.home.pos.y + self->unk_178);
    if (self->unk_178 == self->unk_174) {
        self->unk_172 &= ~0x10;
        self->unk_172 |= 2;
    }

    if (FUN_004116ac(play, self->switchFlag, self->unk_164)) {
        self->csId = self->csIdList[0];
        self->unk_172 |= 0x40;
        func_80B9D4D0(self, play);
    }
}

static void func_80B9D4D0(ObjHunsui* self, PlayState* play) {
    self->unk_172 &= ~2;
    self->unk_174 = 240.0f;
    self->unk_172 |= 0x10;
    self->actionFunc = func_80B9D508;
}

void FUN_00409e04(Actor* thisx, PlayState* play) {
    ObjHunsui* self = (ObjHunsui*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
