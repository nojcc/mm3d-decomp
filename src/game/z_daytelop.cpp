/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0015d6e4 (0x15D6E4): the setup of the "Dawn of the day" screen, where mm has DayTelop_Init: the view, the next
 * day below day 9, the graphics (mm's DayTelop_LoadGraphics, inlined) and the sound. Written from the game's code. */
#include <new>
#include <stdio.h>
#include "global.h"
#include "z_daytelop.h"
#include "z3Daudio.h"
#include "z3Dmessage.h"
#include "unk_7ce458.h"
#include "grezzo/class_00639d78.h"
#include "source_locations.h"
#include "sound/seq_player_mgr.h"

extern "C" {

#ifdef NON_MATCHING
// About 16 words off.
static inline void DayTelop_LoadGraphics(Unk15D6E4* self) {
    char path[0x44];
    const char* language = FUN_001464bc(MessageMgr_Get());

    sprintf(path, D_00668880[CURRENT_DAY - 1], language);

    Unk639D78* dayRequest = FUN_0020a9dc(path);

    FUN_001f1990(&D_006F8180, dayRequest);
    FUN_00160e94(dayRequest);
    Sdk_PanicIfFailed(dayRequest->GetResult());
    self->dayTexture = new (FUN_001df978(D_0072F7F0, sizeof(Unk63BADC), LOC_z_daytelop_cpp_596)) Unk63BADC();
    self->dayTexture->vfunc_00(dayRequest->GetData());
    FUN_0012b214(dayRequest);
    FUN_001de154(dayRequest);

    if (gCommonData.save.day < 4) {
        sprintf(path, D_00668890[CURRENT_DAY - 1], language);

        Unk639D78* hoursRequest = FUN_0020a9dc(path);

        FUN_001f1990(&D_006F8180, hoursRequest);
        FUN_00160e94(hoursRequest);
        Sdk_PanicIfFailed(hoursRequest->GetResult());
        self->hoursTexture = new (FUN_001df978(D_0072F7F0, sizeof(Unk63BADC), LOC_z_daytelop_cpp_618)) Unk63BADC();
        self->hoursTexture->vfunc_00(hoursRequest->GetData());
        FUN_0012b214(hoursRequest);
        FUN_001de154(hoursRequest);
    } else {
        FUN_00139208();
    }
}

void FUN_0015d6e4(Unk15D6E4* self) {
    FUN_0012a724();
    self->dayTexture = NULL;
    self->hoursTexture = NULL;
    FUN_00145a84(D_0072F7F0);
    FUN_0014efd0();
    FUN_001393e0(self->view, self->gfxCtx);
    self->main = FUN_00138a78;
    self->destroy = FUN_00138d10;
    self->transitionCountdown = 120;
    self->alpha = 0;
    FUN_00160b9c((Unk160B9C*)self, &self->unk_360);

    if (gCommonData.save.day < 9) {
        if (gCommonData.save.day == 0) {
            FUN_00139098();
        }
        Sram_IncrementDay();
        SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_BGM_MAIN, 0, 1);
        SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_BGM_SUB, 0, 1);
        Unk7CE458::Get().unk_04[0].unk_1C[0] = 0;
    }

    DayTelop_LoadGraphics(self);
    Audio_PlaySfx(0x10007ED);
    self->unk_13C = 2;
}
#endif
}
