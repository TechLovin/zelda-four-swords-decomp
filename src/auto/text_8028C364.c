// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8028C364 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x128];
    /* 0x198 */ s32 unk_0x198;
} UnkStruct_8028C364;

s32 fn_80238CB4(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline s32 UnkStruct_8028C364_GetUnk198(UnkStruct_8028C364* self) {
    return self->unk_0x198;
}

BOOL fn_8028C364(UnkStruct_8028C364* self, u8 direction) {
    f32 min;
    f32 max;
    f32 base;
    s32 i;

    if (direction <= 1) {
        min = self->unk_0x06C + self->mPos.y;
        max = self->unk_0x064 + self->mPos.y;
        base = self->mPos.x;
    } else {
        min = self->unk_0x068 + self->mPos.x;
        max = self->unk_0x060 + self->mPos.x;
        base = self->mPos.y;
    }

    for (i = 0; i < 4; i++) {
        if (fn_80238CB4(i) == UnkStruct_8028C364_GetUnk198(self)) {
            if (direction <= 1) {
                f32 y = fn_8023E724(i)->y;
                if (y < max && min < y) {
                    return FALSE;
                }
                if (direction == 0) {
                    if (fn_8023E724(i)->x > base) {
                        return FALSE;
                    }
                } else if (fn_8023E724(i)->x < base) {
                    return FALSE;
                }
            } else {
                f32 x = fn_8023E724(i)->x;
                if (x < max && min < x) {
                    return FALSE;
                }
                if (direction == 2) {
                    if (fn_8023E724(i)->y > base) {
                        return FALSE;
                    }
                } else if (fn_8023E724(i)->y < base) {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}
