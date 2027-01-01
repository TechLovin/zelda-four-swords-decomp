/* Functions from 0x80304D64 to 0x80304FB0, found by decomp-toolkit. */
#include "common.h"

#define PRIORITY_MAX 5

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

/* Same type as in text_803066F0.c */
typedef struct UnkEntry_80504A38 {
    /* 0x00 */ s32 mPriority;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 mLayer;
    /* 0x0C */ s32 mPlayer; /* -1: mPos is a world position, otherwise a position on this player's screen */
    /* 0x10 */ Vec3f mPos;
    /* 0x1C */ s32 mTile;
    /* 0x20 */ u8 mKind;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 mActive;
    /* 0x25 */ u8 mDone;
} UnkEntry_80504A38; /* size 0x28 */

extern UnkEntry_80504A38 lbl_80504A38[4][16];
extern UnkEntry_80504A38 lbl_80505438[4][40];

void fn_80304D64(void) {
    UnkEntry_80504A38* entry;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        entry = lbl_80504A38[i];
        for (j = 0; j < 16; entry++, j++) {
            if (entry->mDone == 1) {
                entry->mActive = 0;
                entry->mDone = 0;
                entry->unk_0x04 = -1;
            } else if (entry->mActive == 1) {
                if (entry->mPriority < PRIORITY_MAX) {
                    entry->mPriority++;
                }
            }
        }
        entry = lbl_80505438[i];
        for (j = 0; j < 40; entry++, j++) {
            if (entry->mDone == 1 && entry->mPriority == 0) {
                entry->mActive = 0;
                entry->mDone = 0;
                entry->unk_0x04 = -1;
                entry->mPlayer = -1;
            } else if (entry->mDone == 1) {
                entry->mPlayer = -1;
                entry->mPriority = 0;
            } else if (entry->mActive == 1) {
                if (entry->mPriority < PRIORITY_MAX) {
                    entry->mPriority++;
                }
            }
        }
    }
}
