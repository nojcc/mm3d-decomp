/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005b8814 (0x5B8814): MenuFileSelecterState.cpp's steps of erasing a file: the two questions, the request with its
 * save's path (MenuFileSelecterState.cpp(1330)) and the message at the end. Written from the game's code. */
#include <new>
#include "grezzo/class_0063a570.h"
#include "global.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 2 words off.
void FUN_005b8814(Unk63A570* self, UiScreenContext* context) {
    switch (self->dialogs->unk_174) {
        case 4:
            switch (self->dialogs->unk_176) {
                case 1:
                    FUN_005ffe98((struct Unk5FFE98*)self->dialogs, 0x573E);
                    FUN_005ffea8(self->dialogs, 5);
                    FUN_005ff9b0((struct Unk5FF8F0*)self->dialogs);
                    break;
                case 5:
                    self->nextPage = 1;
                    FUN_005ff8f0((struct Unk5FF8F0*)self->dialogs);
                    FUN_00133acc(self->titleBar, 13);
                    FUN_001b83b8(self->unk_060, 0x575A, -1, 0);
                    break;
            }
            break;
        case 5:
            switch (self->dialogs->unk_176) {
                case 1: {
                    FUN_005ffe98((struct Unk5FFE98*)self->dialogs, 0x5725);
                    FUN_005ffea8(self->dialogs, 6);
                    FUN_005ff9b0((struct Unk5FF8F0*)self->dialogs);

                    s32 file = self->unk_5C0;

                    if (self->unk_5DC == NULL) {
                        self->unk_5DC =
                            new (FUN_001df978(D_0072F7F0, sizeof(Unk63A268), LOC_MenuFileSelecterState_cpp_1330))
                                Unk63A268;
                        self->unk_5DC->SetUnk1B(1);
                        FUN_003028f8(self->unk_5DC, FUN_00333d10(file));
                        FUN_001f1990(&D_006F8180, self->unk_5DC);
                    }
                    break;
                }
                case 5:
                    self->nextPage = 1;
                    FUN_005ff8f0((struct Unk5FF8F0*)self->dialogs);
                    FUN_00133acc(self->titleBar, 13);
                    FUN_001b83b8(self->unk_060, 0x575A, -1, 0);
                    break;
            }
            break;
        case 6: {
            s32 file = self->unk_5C0;

            if (self->unk_5DC != NULL && FUN_001cdb04((struct Unk639D78*)self->unk_5DC)) {
                self->unk_5DC->GetResult();
                self->unk_5DC->~Unk63A268();
                FUN_001dace8(D_0072F7F0, self->unk_5DC);
                self->unk_5DC = NULL;
                CommonData_Copy(&D_006B7CA0[file], &gCommonData);
                FUN_005ffe98((struct Unk5FFE98*)self->dialogs, 0x5726);
                FUN_005ffea8(self->dialogs, 7);
                FUN_005ff9b0((struct Unk5FF8F0*)self->dialogs);
                self->unk_5D8[self->unk_5C0] = 0;
                FUN_005b6fc0(self, context);
                UiAnimPlayer_Play(self->unk_4E0, self->unk_59C, 0, 0.0f);
                Audio_PlaySfx(0x10007E6);
            }
            break;
        }
        case 7:
            if (self->dialogs->unk_176 == 7) {
                self->nextPage = 0;
                UiAnimPlayer_Play(self->unk_00C, self->unk_08C, 0, 0.0f);
                UiAnimPlayer_SetAnim(self->unk_008, NULL);
                UiAnimPlayer_SetFrame(self->unk_5AC, 0.0f);
                FUN_005b7a3c(self, self->unk_5C0);
                FUN_005ff8f0((struct Unk5FF8F0*)self->dialogs);
                FUN_00133acc(self->titleBar, 13);
                FUN_001b83b8(self->unk_060, 0x571D, -1, 0);
            }
            break;
    }
}
#endif
}
