/* armcc 5.04 b82 matched TU. */
/* FUN_001107f8 (0x1107F8): queues a copy of the frame's color buffer into the image of the object's part at +0x0C,
 * halved when the screen's object has unk_C5 set; nothing shows which file it is from. FUN_0011232c (0x11232C), of
 * ScreenCapture.cpp, which the location record of its allocation names: steps a capture: once requested, captures one
 * eye, then the other, or copies the first image when the screen's object has unk_C5 clear. Written from the game's
 * code. */
#include "global.h"
#include "source_locations.h"
#include "grezzo/class_0063ba7c.h"
#include "grezzo/screen_capture.h"

struct Unk7ABF28Part {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();
};

struct Unk7ABF28Target {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u8* data;
};

struct Unk7ABF28 {
    /* 0x000 */ char unk_000[0x204];
    /* 0x204 */ Unk7ABF28Part* unk_204;
    /* 0x208 */ char unk_208[0x2C];
    /* 0x234 */ Unk7ABF28Target* unk_234;
};

struct Unk68D568 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk7ABF28* unk_0C;
    /* 0x10 */ Unk7ABF28* unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
};

// A pixel of the screen's frame.
struct ScreenPixel {
    u8 b;
    u8 g;
    u8 r;
};

extern "C" {

void FUN_001107f8(Unk68D568* self) {
    if (self != NULL && self->unk_14 && self->unk_15) {
        u8* output;
        void* input;
        s32 size;
        s32 skip;

        FUN_0012961c();
        output = self->unk_0C->unk_234->data + 0x38000;
        input = FUN_0013618c(FUN_001d6f7c()->unk_A8, 0x8CE0);
        size = 0xBB800;
        skip = 0;
        if (FUN_001d6f7c()->unk_C5) {
            skip = 0x1E00;
            size >>= 1;
        }
        FUN_001368b4(input, 0x3C00 - skip, skip + 0x400, output, 0x3C00 - skip, skip + 0x400, size);
        self->unk_10->unk_204->vfunc_30();
        self->unk_0C->unk_204->vfunc_30();
    }
}

void FUN_0011232c(ScreenCapture* self, s32 index) {
    switch (self->step) {
        case 0:
            if (self->request) {
                self->step = 1;
            }
            break;
        case 1: {
            s32 small = self->request == 2;

            FUN_001205e0(self, index, 0, small);
            if (FUN_001d6f7c()->unk_C5) {
                FUN_001205e0(self, index, 1, small);
            } else {
                u32 size = small ? 0x40000 : 0x46500;

                if (self->images[1] == NULL) {
                    self->images[1] = (u8*)FUN_001df978(D_0072F7F0, size, LOC_ScreenCapture_cpp_124);
                }
                memcpy(self->images[1], self->images[0], size);
            }
            self->done = 1;
            self->request = 0;
            self->step = 0;
            break;
        }
    }
}

#ifdef NON_MATCHING
// FUN_001205e0 (0x1205E0): copies one eye's screen, 400 columns of 240 pixels, into its image: 512 pixels a row,
// dimmed, in 16 bits when small, else 400 a row. About 34 words off: armcc exchanges the loops of the small image.
void FUN_001205e0(ScreenCapture* self, s32 index, s32 eye, s32 small) {
    if (self->images[eye] == NULL) {
        u32 size = small ? 0x40000 : 0x46500;

        self->images[eye] = (u8*)FUN_001df978(D_0072F7F0, size, LOC_ScreenCapture_cpp_216);
    }

    u8* source = eye == 0 ? self->unk_0C[index] : self->unk_14[index];

    if (small) {
        u16* row = (u16*)self->images[eye];
        const ScreenPixel(*columns)[240] = (const ScreenPixel(*)[240])source;

        for (u32 y = 0; y < 240; y++) {
            for (u32 x = 0; x < 400; x++) {
                row[x] = ((columns[x][y].r >> 5) << 11) | ((columns[x][y].g >> 4) << 5) | (columns[x][y].b >> 5);
            }
            row += 512;
        }
    } else {
        ScreenPixel* row = (ScreenPixel*)self->images[eye];
        const ScreenPixel(*columns)[240] = (const ScreenPixel(*)[240])source;

        for (u32 y = 0; y < 240; y++) {
            for (u32 x = 0; x < 400; x++) {
                row[x] = columns[x][239 - y];
            }
            row += 400;
        }
    }
}
#endif
}
