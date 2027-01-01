// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* set up by fn_8031DD28 */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPosition;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

extern const f32 lbl_805419B8; /* 0.0f */

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */

BOOL fn_8031DAB0(UnkActor* self, s32 layer, const Vec3f* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 3) {
        self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_805419B8;
        self->mState = 5;
        return FALSE;
    }
    if (type == 14) {
        if (self->mState != 7) {
            self->unk_0x248 = 10;
            self->mState = 7;
        }
        return FALSE;
    }
    if (type == 13) {
        if (self->mState != 6) {
            self->unk_0x248 = 10;
            self->mState = 6;
        }
        return FALSE;
    }
    if (type != 0 && type != 0x27 && type != 2 &&
        (type != 0x28 || (s32)self->mPosition.y % 16 <= 8) &&
        (type != 0x29 || (s32)self->mPosition.y % 16 >= 8) &&
        (type != 0x2C || (s32)self->mPosition.y % 16 <= 8) &&
        (type != 0x2D || (s32)self->mPosition.y % 16 >= 8) &&
        (type != 0x2A || (s32)self->mPosition.x % 16 <= 8) &&
        (type != 0x2B || (s32)self->mPosition.x % 16 >= 8) &&
        (type != 0x2E || (s32)self->mPosition.x % 16 <= 8) &&
        (type != 0x2F || (s32)self->mPosition.x % 16 >= 8)) {
        return TRUE;
    }
    return FALSE;
}
