/* armcc 5.04 b82 matched TU. */
/* Six copies of the code that empties a LinkList (include/grezzo/link_list.h): no entries, and the end node linked to
 * itself. No assert string names the file. */
#include "global.h"
#include "grezzo/link_list.h"

extern "C" {

void FUN_0012a0a0(LinkList* list) {
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void FUN_0012a0b8(LinkList* list) {
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void FUN_0012a0d0(LinkList* list) {
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void FUN_0014960c(LinkList* list) {
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void FUN_0016bcd4(LinkList* list) {
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

void FUN_0061c3a4(LinkList* list) {
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}
}
