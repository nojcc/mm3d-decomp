/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005b9014 (0x5B9014): MenuFileSelecterState.cpp's entry of a new file's name: opens the keyboard with the hint of
 * message 0x5755 and, when a name comes back, starts the file with it and the time it is
 * (MenuFileSelecterState.cpp(2912)). Written from the game's code. */
#include "z3Dsave.h"
#include "grezzo/class_0063a570.h"
#include "global.h"
#include "source_locations.h"
#include "z3Dmessage.h"
#include "grezzo/class_0063d224.h"
#include "grezzo/class_0063ba7c.h"
#include "unk_192ebc.h"
#include "unk_5d0004.h"

extern "C" {

#ifdef NON_MATCHING
// About 2 words off.
void FUN_005b9014(Unk63A570* self, UiScreenContext* context) {
    Unk5D0004 config;

    FUN_005d0004(&config);
    config.unk_000 = 0;
    config.unk_004 = 1;
    config.unk_008 = 2;
    config.unk_014 = 0;
    config.unk_020 = 8;
    config.unk_018 = 16;
    config.unk_112 = 0;
    config.unk_113 = 0;
    config.unk_114 = 1;
    config.unk_11C = 1;

    MessageMgr* mgr = MessageMgr_Get();
    UnkMessageEntry entry;

    FUN_001bdc70(&((Unk63D224*)mgr->messageSet)->table, 0x5755, &entry);

    {
        const UnkEncodedString* text = &entry.text[mgr->language];
        u16 hint[9];
        u32 length = FUN_006138a0(text, hint, sizeof(hint), FUN_006091fc());
        u32 i;

        for (i = 0; i < length; i++) {
            if (hint[i] == 0 || hint[i] == 0x7F) {
                config.unk_090[i] = 0;
                break;
            }
            config.unk_090[i] = hint[i];
        }
    }

    s32 size = FUN_005d00e0(&config, 0, 0);
    void* memory = FUN_001df978(D_0072F7F0, size + 0xFFF, LOC_MenuFileSelecterState_cpp_2912);

    FUN_00131968(FUN_001d6f7c());

    u8* aligned = (u8*)(((u32)memory + 0xFFF) & ~0xFFF);
    s32 result;

    FUN_005d017c(&result, &config, aligned, size, config.unk_090, NULL, NULL, NULL, NULL);
    if (FUN_001246b8() || FUN_0012384c()) {
        FUN_0011e6b4();
    }
    FUN_00129b78(0x3FFF);
    FUN_00129cc8(0x3FFF, 1);

    if (config.unk_138 == 2) {
        CommonData_Copy(&D_006B7CA0[self->unk_5C0], &gCommonData);
        wcscpy((wchar_t*)D_006B7CA0[self->unk_5C0].save.playerName, (const wchar_t*)(aligned + config.unk_144 * 2));

        Unk192EBC time;

        time = FUN_00192ebc();
        D_006B7CA0[self->unk_5C0].unk_03526 = FUN_001bd21c(&time.ms);
        D_006B7CA0[self->unk_5C0].unk_03528 = FUN_001bd274(&time.ms);
        D_006B7CA0[self->unk_5C0].unk_03529 = FUN_001bd15c(&time.ms);
        D_006B7CA0[self->unk_5C0].unk_0352A = FUN_001bd1b4(&time.ms);
        D_006B7CA0[self->unk_5C0].unk_0352B = FUN_001bd2cc(&time.ms);
        self->nextPage = 4;
        FUN_005ffe98((struct Unk5FFE98*)self->dialogs, 0x5728);
        FUN_005ffea8(self->dialogs, 11);
        FUN_005ff830((struct Unk5FF8F0*)self->dialogs, 0, 1);
        FUN_00133b0c(self->titleBar);
    } else {
        FUN_005b7a3c(self, self->unk_5C0);
        UiAnimPlayer_Play(self->unk_008, self->unk_080, 0, 0.0f);
        FUN_005b6fc0(self, context);
        FUN_00133acc(self->titleBar, 13);
    }

    self->unk_5D2 = 0;
    MessageMgr_Get();
    UiAnimPlayer_Play(self->unk_0A4, self->unk_0AC, 0, 0.0f);
    FUN_001dace8(D_0072F7F0, memory);
}
#endif
}
