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
    /* 0x1FC */ s32 timer; // MM3D's kick-out delay; the transition waits until it passes 30
} EnTimeTag;

void EnTimeTag_SoaringEngraving_Wait(EnTimeTag* self, PlayState* play);    // 0x287630
void EnTimeTag_SoaringEngraving_GetSong(EnTimeTag* self, PlayState* play); // 0x343DBC

void EnTimeTag_Diary_AfterOcarina(EnTimeTag* self, PlayState* play);          // 0x3842CC
void EnTimeTag_Diary_Wait(EnTimeTag* self, PlayState* play);                  // 0x25B0F4
void EnTimeTag_Diary_Cutscene(EnTimeTag* self, PlayState* play);              // 0x342DB8
void EnTimeTag_Diary_TeachEvanSongSnippets(EnTimeTag* self, PlayState* play); // 0x3EB2E0

void EnTimeTag_RooftopOath_Wait(EnTimeTag* self, PlayState* play);      // 0x2AC2F8
void EnTimeTag_RooftopOath_DoNothing(EnTimeTag* self, PlayState* play); // 0x57CFF4
void EnTimeTag_RooftopOath_Cutscene(EnTimeTag* self, PlayState* play);  // 0x259FB8

void EnTimeTag_KickOut_DoNothing(EnTimeTag* self, PlayState* play);      // 0x581008
void EnTimeTag_KickOut_Transition(EnTimeTag* self, PlayState* play);     // 0x586938
void EnTimeTag_KickOut_WaitForTime(EnTimeTag* self, PlayState* play);    // 0x58C640
void EnTimeTag_KickOut_WaitForTrigger(EnTimeTag* self, PlayState* play); // 0x25F4A4

#define TIMETAG_SOARING_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define TIMETAG_DIARY_TIMER(thisx) ((thisx)->home.rot.x)
#define TIMETAG_DIARY_SONG(thisx) ((thisx)->home.rot.z)
#define TIMETAG_DIARY_GET_TYPE(thisx) ((thisx)->params & 0x7F)

#define TIMETAG_KICKOUT_HOUR(thisx) ((thisx)->home.rot.x)
#define TIMETAG_KICKOUT_MINUTE(thisx) ((thisx)->home.rot.y)
#define TIMETAG_KICKOUT_GET_TEXT(thisx) (((thisx)->params >> 5) & 0xFF)
#define TIMETAG_GET_TYPE(thisx) (((thisx)->params & 0xE000) >> 0xD)
#define TIMETAG_KICKOUT_GET_EXIT_INDEX(thisx) ((thisx)->params & 0x1F)
#define TIMETAG_KICKOUT_DOOR 0

typedef enum {
    /* 0 */ TIMETAG_DIARY_MIKAU,
    /* 1 */ TIMETAG_DIARY_LULU
} TimeTagDiaryType;

typedef enum {
    /* 0 */ TIMETAG_DIARY_SONG_EVAN_PART1,
    /* 1 */ TIMETAG_DIARY_SONG_EVAN_PART2
} TimeTagDiarySong;

#ifdef __cplusplus
}
#endif

#endif
