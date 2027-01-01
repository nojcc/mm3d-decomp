/* armcc 5.04 b82 matched TU. */
/* The object at 0x727970. FUN_001114e0 (0x1114E0) steps it: it takes the texture that has loaded, moves unk_82C a
 * fifth of the way to unk_830 and counts unk_834 to 60. FUN_0012b4f0 (0x12B4F0) frees what it holds and loads
 * rom:/menu/map/radar_icon.ctxb. Written from the game's code.
 * The destructor (0x161094) frees the same things as FUN_0012b4f0; the calls on unk_05C are NOPs in the game
 * (0x161100, 0x161130). */
#include "global.h"
#include "unk_singletons_656b44.h"
#include "sdk/error.h"

Unk727970::~Unk727970() {
    if (unk_828 != NULL) {
        FUN_001b6574(FUN_001df8b8(), unk_828);
        unk_828 = NULL;
    }
    if (request != NULL) {
        FUN_0012b214(request);
        FUN_001de154(request);
        request = NULL;
    }
    if (unk_836) {
        list.FUN_001c449c();
        RemovedCall(&unk_05C);
        FUN_00166cc4(&texture);
        unk_836 = 0;
    }
}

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

// 0x59C844: draws the tile at (48, 16) of 16 by 16, or at (24, 56) of 8 by 8, by unk_837.
void FUN_0059c844(Unk727970* self, const Vec2f* pos) {
    if (self->unk_837) {
        FUN_0059d144(self, pos->x, pos->z, 16, 16, 48, 16, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    } else {
        FUN_0059d144(self, pos->x, pos->z, 8, 8, 24, 56, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    }
}

#ifdef NON_MATCHING
// The three draw one of the radar's icons, of 16 by 16 or 8 by 8. 2 (0x59CD1C) and 4 words off: the registers of the
// tile's corner and size, and the order of their stores.
void FUN_0059cc8c(Unk727970* self, const Vec2f* pos) {
    if (self->unk_837) {
        FUN_0059d144(self, pos->x, pos->z, 16, 16, 48, 0, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    } else {
        FUN_0059d144(self, pos->x, pos->z, 8, 8, 24, 48, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    }
}

void FUN_0059cd1c(Unk727970* self, const Vec2f* pos) {
    if (self->unk_837) {
        FUN_0059d144(self, pos->x, pos->z, 16, 16, 16, 0, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    } else {
        FUN_0059d144(self, pos->x, pos->z, 8, 8, 8, 48, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    }
}

void FUN_0059cdb0(Unk727970* self, const Vec2f* pos) {
    if (self->unk_837) {
        FUN_0059d144(self, pos->x, pos->z, 16, 16, 32, 0, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    } else {
        FUN_0059d144(self, pos->x, pos->z, 8, 8, 16, 48, 0, 1.0f, 1.0f, 1.0f, self->unk_82C);
    }
}
#endif
}
