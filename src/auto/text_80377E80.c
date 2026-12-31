// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkRect_80377E80 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_80377E80; /* size = 0x10 */

typedef struct UnkActor_80377E80 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x48];
    /* 0x60 */ UnkRect_80377E80 mRect;
} UnkActor_80377E80;

Vec3f* fn_8023E724(s32 player); /* the player's position */
BOOL fn_80230050(s32 player);

static inline u8 isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    f32 y = pos->y;
    f32 x = pos->x;
    u8 result = FALSE;

    if (x >= left && y >= top && x < right && y < bottom) {
        result = TRUE;
    }
    return result;
}

void fn_80377E80(UnkActor_80377E80* self) {
    f32 left = self->mRect.left;
    f32 top = self->mRect.top;
    f32 right = self->mRect.right;
    f32 bottom = self->mRect.bottom;
    s32 i;

    left += self->mPos.x;
    top += self->mPos.y;
    right += self->mPos.x;
    bottom += self->mPos.y;
    for (i = 0; i < 4; i++) {
        if (isInside(fn_8023E724(i), left, top, right, bottom) == TRUE) {
            fn_80230050(i);
        }
    }
}
