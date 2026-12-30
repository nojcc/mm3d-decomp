/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_An/z_en_an.c.
 * EnAn_UpdateFace. `this` is `self`. MM3D's differences:
 * - an eleventh face, 10, holds the eyes closed, once they close, during ENAN_ANIM_HUG_LOOP and during ENAN_ANIM_HUG
 *   at frame 10 or earlier or 11 or later (0x52094C to 0x5209AC), and sMouthIndices has an entry for it; the table is
 *   const, as it is in .constdata (0x623FDC);
 * - the eyes start again from ENAN_EYES_COMFORT on (0x5209E8, mm: past ENAN_EYES_HALF2);
 * - they then stay open for 45 to 89 frames with every face: MM3D calls FUN_001f7488(30, 30), which is mm's
 *   Rand_S16Offset with base and range scaled by 3/2 (0x5209F4 to 0x5209FC), where mm calls Rand_S16Offset(30, 30) for
 *   some faces and sets 8 for the others. */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

void EnAn_UpdateFace(EnAn* self) {
    static const s16 sMouthIndices[ENAN_FACE_MAX] = {
        ENAN_MOUTH_CLOSED, // ENAN_FACE_0
        ENAN_MOUTH_OPEN,   // ENAN_FACE_1
        ENAN_MOUTH_CLOSED, // ENAN_FACE_2
        ENAN_MOUTH_HAPPY,  // ENAN_FACE_3
        ENAN_MOUTH_OPEN,   // ENAN_FACE_4
        ENAN_MOUTH_CLOSED, // ENAN_FACE_5
        ENAN_MOUTH_HAPPY,  // ENAN_FACE_6
        ENAN_MOUTH_OPEN,   // ENAN_FACE_7
        ENAN_MOUTH_HAPPY,  // ENAN_FACE_8
        ENAN_MOUTH_HAPPY,  // ENAN_FACE_9
        ENAN_MOUTH_HAPPY,  // ENAN_FACE_10
    };
    s32 skipBlink = false;

    if (self->stateFlags & ENAN_STATE_UPDATE_EYES) {
        if (DECR(self->eyeTimer) == 0) {
            switch (self->faceIndex) {
                case ENAN_FACE_2:
                case ENAN_FACE_4:
                case ENAN_FACE_6:
                    if ((self->eyeTexIndex == ENAN_EYES_SAD) || (self->eyeTexIndex == ENAN_EYES_CLOSED)) {
                        skipBlink = true;
                        self->eyeTexIndex = ENAN_EYES_SAD;
                    }
                    break;

                case ENAN_FACE_5:
                case ENAN_FACE_7:
                    if ((self->eyeTexIndex == ENAN_EYES_RELIEVED_CLOSED) || (self->eyeTexIndex == ENAN_EYES_HALF1)) {
                        skipBlink = true;
                        self->eyeTexIndex = ENAN_EYES_RELIEVED_CLOSED;
                    }
                    break;

                case ENAN_FACE_8:
                    if ((self->eyeTexIndex == ENAN_EYES_COMFORT) || (self->eyeTexIndex == ENAN_EYES_CLOSED)) {
                        skipBlink = true;
                        self->eyeTexIndex = ENAN_EYES_COMFORT;
                    }
                    break;

                case ENAN_FACE_10:
                    if (self->eyeTexIndex >= ENAN_EYES_CLOSED) {
                        if (((self->animIndex == ENAN_ANIM_HUG) && (FUN_004d19ec(&self->skelAnime) >= 11.0f)) ||
                            (self->animIndex == ENAN_ANIM_HUG_LOOP) ||
                            ((self->animIndex == ENAN_ANIM_HUG) && (FUN_004d19ec(&self->skelAnime) <= 10.0f))) {
                            skipBlink = true;
                            self->eyeTexIndex = ENAN_EYES_CLOSED;
                        }
                    }
                    break;
            }

            if (!skipBlink) {
                if ((self->eyeTexIndex == ENAN_EYES_COMFORT) || (self->eyeTexIndex == ENAN_EYES_SAD)) {
                    self->eyeTexIndex = ENAN_EYES_OPEN;
                } else if (self->eyeTexIndex == ENAN_EYES_RELIEVED_CLOSED) {
                    self->eyeTexIndex = ENAN_EYES_HALF1;
                }
            }

            if (!skipBlink) {
                self->eyeTexIndex++;

                if (self->eyeTexIndex >= ENAN_EYES_COMFORT) {
                    self->eyeTimer = FUN_001f7488(30, 30);
                    self->eyeTexIndex = ENAN_EYES_OPEN;
                }
            }
        }
    }

    self->mouthTexIndex = sMouthIndices[self->faceIndex];
}
}
