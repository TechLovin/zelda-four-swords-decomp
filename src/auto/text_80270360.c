// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define DEFEAT_COUNT_MAX 9999999
#define DEFEAT_KIND_NUM 13

typedef struct UnkActor_80270360 {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ s32 mType;
} UnkActor_80270360;

typedef struct UnkRecord_80270360 {
    /* 0x000 */ u8 unk_0x000[0xC1C];
    /* 0xC1C */ s32 mKindCounts[DEFEAT_KIND_NUM];
    /* 0xC50 */ s32 mTotalCount;
} UnkRecord_80270360;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline s32 getKindIndex(s32 type) {
    switch (type) {
    case 'OKTA':
        return 0;
    case 'AMOS':
        return 1;
    case 'POOH':
        return 2;
    case 'BZBR':
        return 3;
    case 'DDRK':
        return 4;
    case 'DGTL':
        return 5;
    case 'HINO':
        return 6;
    case 'SLR1':
        return 7;
    case 'TKTA':
        return 8;
    case 'SLR2':
        return 7;
    case 'KETH':
        return 9;
    case 'BPOH':
        return 10;
    case 'MOZO':
        return 11;
    case 'Poon':
        return 12;
    default:
        return DEFEAT_KIND_NUM;
    }
}

void fn_80270360(UnkRecord_80270360* self, s32 id) {
    UnkActor_80270360* actor;

    if (self->mTotalCount < DEFEAT_COUNT_MAX) {
        self->mTotalCount++;
    }
    actor = fn_801F666C(fn_801F856C(), id);
    if (actor != NULL) {
        s32 kind = getKindIndex(actor->mType);
        if (kind < DEFEAT_KIND_NUM) {
            if (self->mKindCounts[kind] < DEFEAT_COUNT_MAX) {
                self->mKindCounts[kind]++;
            }
        }
    }
}
