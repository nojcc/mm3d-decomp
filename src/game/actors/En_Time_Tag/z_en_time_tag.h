// The Song of Soaring engraving and other time tags. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TIME_TAG_H
#define MM3D_Z_EN_TIME_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTimeTag;

typedef void (*EnTimeTagActionFunc)(struct EnTimeTag*, PlayState*);

typedef struct EnTimeTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnTimeTagActionFunc actionFunc;
} EnTimeTag;

void EnTimeTag_SoaringEngraving_Wait(EnTimeTag* self, PlayState* play);    // 0x287630
void EnTimeTag_SoaringEngraving_GetSong(EnTimeTag* self, PlayState* play); // 0x343DBC

#define TIMETAG_SOARING_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

#ifdef __cplusplus
}
#endif

#endif
