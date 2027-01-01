// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_802E9884 {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ s32 mState;
    /* 0x240 */ u8 unk_0x240[0x270 - 0x240];
    /* 0x270 */ f32 mSize; /* width, the height is 3/4 of it */
    /* 0x274 */ u8 unk_0x274[0x28D - 0x274];
    /* 0x28D */ u8 mDirection; /* 0: up, 1: down, 2: left, 3: right */
    /* 0x28E */ u8 unk_0x28E[0x290 - 0x28E];
    /* 0x290 */ const u8* mPath; /* list of directions, ended by 0xFF */
    /* 0x294 */ u8 unk_0x294[0x297 - 0x294];
    /* 0x297 */ u8 unk_0x297; /* set until the far edge is reached */
} UnkStruct_802E9884;

void* fn_802D6A9C(void);
void fn_802D9CB0(void* self);

BOOL fn_802E9884(UnkStruct_802E9884* self, const Vec3f* pos) {
    s32 x = (s32)pos->x % 512;
    s32 y = (s32)pos->y % 384 - 30;
    s32 edge;

    if (self->unk_0x297 == 0) {
        if (*self->mPath == 0xFF) {
            self->mState = 7;
            return FALSE;
        }
        switch (*self->mPath) {
        case 0:
            if (y - (s32)self->mSize * 3 / 4 / 2 < 16) {
                return TRUE;
            }
            break;
        case 1:
            if (y + (s32)self->mSize * 3 / 4 / 2 > 368) {
                return TRUE;
            }
            break;
        case 2:
            if (x - (s32)self->mSize / 2 < 16) {
                return TRUE;
            }
            break;
        case 3:
            if (x + (s32)self->mSize / 2 > 496) {
                return TRUE;
            }
            break;
        }
    } else {
        switch (self->mDirection) {
        case 0:
            edge = y + (s32)self->mSize * 3 / 4 / 2;
            if (edge < 368 && edge > 352) {
                self->unk_0x297 = 0;
            }
            break;
        case 1:
            edge = y - (s32)self->mSize * 3 / 4 / 2;
            if (edge > 32 && edge < 48) {
                self->unk_0x297 = 0;
            }
            break;
        case 2:
            edge = x + (s32)self->mSize / 2;
            if (edge < 496 && edge > 480) {
                self->unk_0x297 = 0;
            }
            break;
        case 3:
            edge = x - (s32)self->mSize / 2;
            if (edge > 16 && edge < 32) {
                self->unk_0x297 = 0;
            }
            break;
        }
        if (self->unk_0x297 == 0) {
            fn_802D9CB0(fn_802D6A9C());
        }
    }
    return FALSE;
}
#pragma cplusplus reset
