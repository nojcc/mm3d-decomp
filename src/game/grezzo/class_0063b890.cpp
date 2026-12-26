/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B890 (include/grezzo/class_0063b964.h): slot 2, which starts another effect at this one's
 * end, once, or at intervals. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md).
 * No zeldaret counterpart. The destructor is not defined here, so this file does not emit the vtable. */
#include "grezzo/class_0063b964.h"

bool Unk63B890::vfunc_08(const Unk63B890Effect* effect, const Unk63B890Part* part) {
    f32 at = effect->time / effect->length;

    switch (mode) {
        case 0: {
            f32 lead = effect->step * 0.9f;

            if ((effect->time + lead > effect->length || part->ended) && target != NULL) {
                Start(effect, part);
            }
            break;
        }
        case 1:
            if (!started) {
                if (target != NULL) {
                    Start(effect, part);
                }
                started = true;
            }
            break;
        case 2:
            if (next <= at && at <= last) {
                if (target != NULL) {
                    Start(effect, part);
                }
                next += interval;
            }
            break;
    }
    return true;
}
