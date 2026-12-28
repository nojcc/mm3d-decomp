/* armcc 5.04 b82 matched TU. */
/* The object at 0x727970. FUN_001114e0 (0x1114E0) steps it: it takes the texture that has loaded, moves unk_82C a
 * fifth of the way to unk_830 and counts unk_834 to 60. FUN_0012b4f0 (0x12B4F0) frees what it holds and loads
 * rom:/menu/map/radar_icon.ctxb. Written from the game's code. */
#include "global.h"
#include "unk_singletons_656b44.h"
#include "sdk/error.h"

extern "C" {

void FUN_001114e0(Unk727970* self) {
    if (self->request != NULL && FUN_001cdb04(self->request)) {
        FUN_0012b5e8(self);
    }

    self->unk_82C += (self->unk_830 - self->unk_82C) * 0.2f;
    if (self->unk_82C < 0.0f) {
        self->unk_82C = 0.0f;
    } else if (self->unk_82C > 1.0f) {
        self->unk_82C = 1.0f;
    }

    self->unk_834 %= 60;
    self->unk_835 = self->unk_834 % 30;
    if (self->unk_834 >= 30) {
        self->unk_835 = 30 - self->unk_835;
    }
    if (self->unk_835 == 0) {
        self->unk_835 = 1;
    }
    self->unk_834++;
}

void FUN_0012b4f0(Unk727970* self, bool async) {
    if (self->unk_828 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_828);
        self->unk_828 = NULL;
    }
    if (self->request != NULL) {
        FUN_0012b214(self->request);
        FUN_001de154(self->request);
        self->request = NULL;
    }
    if (self->unk_836) {
        self->list.FUN_001c449c();
        RemovedCall(&self->unk_05C);
        FUN_00166cc4(&self->texture);
        self->unk_836 = 0;
    }

    self->request = FUN_0020a9dc("rom:/menu/map/radar_icon.ctxb");
    FUN_001f1990(&D_006F8180, self->request);
    if (!async) {
        FUN_00160e94(self->request);
        Sdk_PanicIfFailed(self->request->GetResult());
        FUN_0012b5e8(self);
    }
}
}
