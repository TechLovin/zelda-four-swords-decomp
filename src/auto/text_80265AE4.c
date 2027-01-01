// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Partial emitter layout: only the fields used here */
typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ Vec3f mPrevPos;
    /* 0x0020 */ u8 unk_0x0020[0x3B4 - 0x20];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3C4 - 0x3B8];
    /* 0x03C4 */ u16 unk_0x3C4; // animation
    /* 0x03C6 */ u16 unk_0x3C6; // previous animation (compared with unk_0x3C4)
    /* 0x03C8 */ u16 unk_0x3C8;
    /* 0x03CA */ u16 unk_0x3CA;
    /* 0x03CC */ s32 unk_0x3CC; // frames unk_0x3D0 is kept after the player stops
    /* 0x03D0 */ s32 unk_0x3D0; // frame counter, 0-15
    /* 0x03D4 */ s32 unk_0x3D4; // frame counter, 0-11
    /* 0x03D8 */ u8 unk_0x03D8[0x1384 - 0x3D8];
    /* 0x1384 */ JPABaseEmitter* unk_0x1384;
} UnkPlayer;

extern const f32 lbl_805401F0; // 0.0f
extern const f32 lbl_805401F4;
extern const f32 lbl_80540200; // 0.5f

f32 fn_80047090(const Vec3f* v); /* PSVECMag */
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f temp;

    Vec3f_copy(&temp, a);
    Vec3f_subFrom(&temp, b);
    Vec3f_copy(dst, &temp);
}

static inline f32 getMoveDistance(const UnkPlayer* player) {
    Vec3f diff;

    Vec3f_sub(&diff, &player->mPos, &player->mPrevPos);
    return fn_80047090(&diff);
}

static inline void stopEmitter(JPABaseEmitter* emitter) {
    emitter->mStatus |= 1;
    emitter->mMaxFrame = 1;
}

void fn_80265AE4(UnkPlayer* player) {
    if (player->unk_0x3C4 != player->unk_0x3C6 || getMoveDistance(player) > lbl_80540200) {
        player->unk_0x3D0++;
        if (player->unk_0x3D0 >= 16) {
            player->unk_0x3D0 = 0;
        }
        player->unk_0x3CC = 8;
    } else if (player->unk_0x3CC > 0) {
        player->unk_0x3CC--;
    } else {
        player->unk_0x3D0 = 0;
    }

    if (player->unk_0x3D0 < 4) {
        player->unk_0x3C8 = 0x195;
    } else if (player->unk_0x3D0 < 8) {
        player->unk_0x3C8 = 0x196;
    } else if (player->unk_0x3D0 < 12) {
        player->unk_0x3C8 = 0x197;
    } else {
        player->unk_0x3C8 = 0x196;
    }

    player->unk_0x3D4++;
    if (player->unk_0x3D4 >= 12) {
        player->unk_0x3D4 = 0;
    }

    if (player->unk_0x3D4 < 3) {
        player->unk_0x3CA = 0x18F;
    } else if (player->unk_0x3D4 < 6) {
        player->unk_0x3CA = 0x190;
    } else if (player->unk_0x3D4 < 9) {
        player->unk_0x3CA = 0x191;
    } else {
        player->unk_0x3CA = 0x190;
    }

    if (player->mPos.z <= lbl_805401F0 && fn_8022461C(&player->mPos, player->mLayer) == 0x39 &&
        (player->unk_0x3C4 != player->unk_0x3C6 || getMoveDistance(player) > lbl_80540200)) {
        if (player->unk_0x1384 == NULL) {
            player->unk_0x1384 = fn_8013CC50(player->mLayer, &player->mPos, 0x4D2, 0, 0, NULL, NULL, 1, lbl_805401F4);
        } else {
            fn_8013CB44(player->unk_0x1384, &player->mPos, 0, 0, 1);
        }
    } else if (player->unk_0x1384 != NULL) {
        stopEmitter(player->unk_0x1384);
        player->unk_0x1384 = NULL;
    }
}
