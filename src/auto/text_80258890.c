// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

/* same class as in text_802586D0.c */
typedef struct UnkPlayer {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mId;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3FA - 0x3E0];
    /* 0x3FA */ u8 mAnimTimer;
    /* 0x3FB */ u8 mAnimFrame;
    /* 0x3FC */ u8 unk_0x3FC;
    /* 0x3FD */ u8 unk_0x3FD; /* 1 = nothing was hit: short animation */
    /* 0x3FE */ u8 unk_0x3FE[0x5CC - 0x3FE];
    /* 0x5CC */ UnkRect unk_0x5CC; /* hit area */
    /* 0x5DC */ u8 unk_0x5DC[0xB9E - 0x5DC];
    /* 0xB9E */ u8 unk_0xB9E; /* hit area is active */
    /* 0xB9F */ u8 unk_0xB9F;
    /* 0xBA0 */ s32 unk_0xBA0; /* what fn_802A1844 found at the position */
} UnkPlayer;

extern void* lbl_8053AC98;
extern const u16 lbl_8046B200[4][4]; /* effects by kind and direction */

u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 sound);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
s32 fn_802A1844(void* arg0, const Vec3f* pos, s32 playerId, s32 layer);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_80258890(UnkPlayer* self) {
    Vec3f pos;

    Vec3f_copy(&pos, &self->mPos);
    pos.z = 0.0f;
    switch (self->mDirection) {
        case 0:
            pos.x += 16.0f;
            break;
        case 1:
            pos.x -= 16.0f;
            break;
        case 2:
            pos.y += 16.0f;
            break;
        case 3:
            pos.y -= 16.0f;
            break;
    }

    if (self->unk_0x3FD == 1) {
        if (self->mAnimTimer < 16) {
            self->mAnimFrame = 4;
        } else if (self->mAnimTimer < 19) {
            self->mAnimFrame = 5;
        } else if (self->mAnimTimer < 22) {
            self->mAnimFrame = 6;
        } else {
            self->mAnimFrame = 6;
            fn_80251AEC(self, 0);
        }
    } else {
        if (self->mAnimTimer < 12) {
            self->mAnimFrame = 0;
        } else if (self->mAnimTimer < 28) {
            self->mAnimFrame = 1;
        } else if (self->mAnimTimer < 32) {
            self->mAnimFrame = 2;
        } else if (self->mAnimTimer < 40) {
            self->mAnimFrame = 3;
        } else {
            self->mAnimFrame = 3;
            fn_80251AEC(self, 0);
        }

        if (self->mAnimTimer == 11) {
            self->unk_0xB9E = 1;
            self->unk_0x5CC.left = pos.x - 4.0f;
            self->unk_0x5CC.top = pos.y - 4.0f;
            self->unk_0x5CC.right = 4.0f + pos.x;
            self->unk_0x5CC.bottom = 4.0f + pos.y;
        }

        if (self->mAnimTimer == 12) {
            self->unk_0xBA0 = fn_802A1844(lbl_8053AC98, &pos, self->mId, self->mLayer);
            if ((self->unk_0xBA0 > 0 && self->unk_0xBA0 <= 4) || self->unk_0xB9F) {
                fn_8024F0E8(self, 0x20044);
            } else {
                self->mAnimFrame = 0;
                self->unk_0x3FD = 1;
                if (fn_8022461C(&pos, self->mLayer) == 0x39) {
                    fn_8024F0E8(self, 0x20040);
                } else if (self->unk_0xBA0 == 8) {
                    fn_8024F0E8(self, 0x2004F);
                } else {
                    fn_8024F0E8(self, 0x20066);
                }
            }
            self->unk_0xB9E = 0;
            self->unk_0xB9F = 0;
        }

        if (self->mAnimTimer == 28 && self->unk_0x3FD == 0 && self->unk_0xBA0 > 0 && self->unk_0xBA0 <= 4) {
            fn_8013CC50(self->mLayer, &self->mPos, lbl_8046B200[self->unk_0xBA0 - 1][self->mDirection], 0, 0, NULL, NULL, 1,
                        1.0f);
        }
    }

    self->mAnimTimer++;
    fn_80268B3C(self);
}
