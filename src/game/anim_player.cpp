/* armcc 5.04 b82 matched TU. */
/* Material animation players (include/z3Dactor.h). No assert string names the file these come
 * from, so the name is a placeholder: rename it when one turns up. */
#include "global.h"

void AnimPlayerList::Update() {
    for (int i = 0; i < count; i++) {
        players[i].Update();
    }
}
