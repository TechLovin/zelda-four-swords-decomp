// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 mPlayerMask; /* one bit per player */
} UnkStruct_8053AAF8;

extern UnkEntry_80504A38 lbl_80504A38[4][16];
extern UnkStruct_8053AAF8* lbl_8053AAF8;

#pragma cplusplus on

extern "C" {
s32 fn_8022EA0C(s32 index);
s32 fn_8023DE58(s32 player); /* the player's layer */
s32 fn_80307830(s32 arg0, s32 layer, Vec3f* pos, s32 tile, u8 arg4, u8 arg5, u8 arg6, u8 arg7);
}

static inline BOOL isPlayerActive(UnkStruct_8053AAF8* self, s32 index) {
    return self->mPlayerMask & (u8)(1 << index);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

s32 fn_80307830(s32 arg0, s32 layer, Vec3f* pos, s32 tile, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    u8 flag;
    s32 result;
    s32 i;
    s32 j;
    UnkEntry_80504A38* entry;

    if (layer < 8) {
        return 0;
    }
    result = 0;
    flag = arg4 != 0;
    for (i = 0; i < 4; i++) {
        s32 index = fn_8022EA0C(i);

        if (!isPlayerActive(lbl_8053AAF8, i)) {
            continue;
        }
        if (layer != fn_8023DE58(index)) {
            continue;
        }
        entry = lbl_80504A38[i];
        for (j = 0; j < 16; entry++, j++) {
            if (entry->mActive == 1 && entry->unk_0x04 == arg0) {
                break;
            }
        }
        if (j < 16) {
            entry->mLayer = layer;
            Vec3f_copy(&entry->mPos, pos);
            entry->mTile = tile;
            entry->unk_0x21 = flag;
            entry->unk_0x22 = arg6;
            result = 1;
        } else {
            entry = lbl_80504A38[i];
            for (j = 0; j < 16; entry++, j++) {
                if (entry->mActive != 1) {
                    entry->unk_0x04 = arg0;
                    entry->mLayer = layer;
                    Vec3f_copy(&entry->mPos, pos);
                    entry->mTile = tile;
                    entry->mActive = 1;
                    entry->mPriority = 1;
                    if (arg5) {
                        if (arg7 == 4) {
                            entry->mKind = 3;
                        } else {
                            entry->mKind = (arg7 & 3) | 4;
                        }
                    } else {
                        entry->mKind = 2;
                    }
                    entry->unk_0x21 = flag;
                    entry->unk_0x23 = 0;
                    entry->unk_0x22 = arg6;
                    result = 1;
                    break;
                }
            }
        }
    }
    return result;
}
