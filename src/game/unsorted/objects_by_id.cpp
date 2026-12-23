/* armcc 5.04 b82 matched TU. */
/* FUN_0061b8c0 (0x61B8C0): gives an object's id if it is live and of kind 0, else 0. FUN_0061b930 (0x61B930): gives
 * an object's id if it is live and of kind 1, else 0. FUN_0015bc10 (0x15BC10): files a node under its id, in order.
 * Written from the game's code. */
#include "global.h"

static inline Unk6A3DC8Node* Find(Unk6A3DC8* table, u32 id) {
    Unk6A3DC8Node* node = table->buckets[id & 0x1FF];

    while (node != NULL) {
        if (node->id == id) {
            break;
        }
        node = node->next;
    }
    return node;
}

extern "C" {

u32 FUN_0061b8c0(u32 id) {
    Unk6A3DC8* table = D_006A3DC8;

    if (id == 0) {
        return table->current[0];
    }
    Unk6A3DC8Node* node = Find(table, id);
    u32 object = node != NULL ? node->object : 0;
    if (object != 0 && node->kind == 0) {
        return object;
    }
    return 0;
}

u32 FUN_0061b930(u32 id) {
    Unk6A3DC8* table = D_006A3DC8;

    if (id == 0) {
        return table->current[1];
    }
    Unk6A3DC8Node* node = Find(table, id);
    u32 object = node != NULL ? node->object : 0;
    if (object != 0 && node->kind == 1) {
        return object;
    }
    return 0;
}

void FUN_0015bc10(Unk6A3DC8Node* node, u32 id) {
    Unk6A3DC8* table = D_006A3DC8;
    Unk6A3DC8Node* prev = table->buckets[id & 0x1FF];

    if (prev == NULL) {
        table->buckets[id & 0x1FF] = node;
    } else if (prev->id > id) {
        node->next = prev;
        table->buckets[id & 0x1FF] = node;
    } else {
        Unk6A3DC8Node* next = prev->next;

        while (next != NULL) {
            if (next->id > id) {
                prev->next = node;
                node->next = next;
                break;
            }
            prev = next;
            next = next->next;
        }
        if (next == NULL) {
            prev->next = node;
        }
    }
}
}
