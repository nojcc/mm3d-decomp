/* armcc 5.04 b82 matched TU. */
/* The state that Message_ParseText keeps (include/grezzo/class_0063d224.h): its constructor, its destructor and the
 * method that ends a parse. No assert string names the file. */
#include "grezzo/class_0063d224.h"

UnkMessageParser::UnkMessageParser() {
    unk_04 = 0;
    unk_05 = 0;
    running = 0;
    stopped = 0;
    unk_08 = 0;
    text.encoding = NULL;
    text.data = NULL;
    text.size = 0;
}

#ifdef NON_MATCHING
// 3 words off: the game stores the vtable's address before it sets a register to 0, armcc after.
UnkMessageParser::~UnkMessageParser() {
    unk_04 = 0;
    unk_05 = 0;
    running = 0;
    stopped = 0;
    unk_08 = 0;
    text.encoding = NULL;
    text.data = NULL;
    text.size = 0;
}
#endif

void UnkMessageParser::Stop() {
    if (running) {
        stopped = true;
    }
}
