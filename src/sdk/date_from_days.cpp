/* RVCT 4.1 b1049 matched TU. */
/* FUN_001c12c0 (0x1C12C0): the date of a day counted from 1 January 2000, for src/game/unsorted/date_from_time.cpp
 * and 0x19890C. It matches on RVCT 4.1 only. Written from the game's code. */
#include "global.h"

extern "C" {

// The date of a day counted from 1 January 2000. Each result is stored only if it has somewhere to go.
void FUN_001c12c0(s32* year, s32* month, s32* day, s32 days) {
    s32 era; // 400-year spans
    s32 dayOfEra;
    s32 century;
    s32 dayOfCentury;
    s32 cycle; // 4-year spans
    s32 dayOfCycle;
    s32 yearOfCycle;
    s32 dayOfYear; // from 1 March
    s32 y;
    s32 m;
    s32 d;

    days -= 60; // count from 1 March 2000, so that the leap day ends a year
    era = days / 146097;
    dayOfEra = days % 146097;
    if (dayOfEra < 0) {
        era--;
        dayOfEra += 146097;
    }
    century = dayOfEra / 36524;
    dayOfCentury = dayOfEra % 36524;
    cycle = dayOfCentury / 1461;
    dayOfCycle = dayOfCentury % 1461;
    yearOfCycle = dayOfCycle / 365;
    dayOfYear = dayOfCycle % 365;
    m = (5 * dayOfYear + 2) / 153;
    d = dayOfYear - (153 * m + 2) / 5 + 1;
    y = era * 400 + century * 100 + cycle * 4 + yearOfCycle + 2000;

    // The day left over at the end of a 4-year or 400-year span is 29 February.
    if (yearOfCycle == 4 || century == 4) {
        m = 11;
        d = 29;
        y--;
    }
    // Months counted from March to months counted from January.
    if (m <= 9) {
        m += 3;
    } else {
        m -= 9;
        y++;
    }

    if (year != NULL) {
        *year = y;
    }
    if (month != NULL) {
        *month = m;
    }
    if (day != NULL) {
        *day = d;
    }
}
}
