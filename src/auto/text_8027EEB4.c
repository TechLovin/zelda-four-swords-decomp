// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0xA0];
    /* 0xA0 */ s32 unk_0xA0;
    /* 0xA4 */ u8 unk_0xA4[0xB7 - 0xA4];
    /* 0xB7 */ u8 unk_0xB7;
} UnkBF0;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ Vec3f mPrevPos;
    /* 0x0020 */ u8 unk_0x20[0x368 - 0x20];
    /* 0x0368 */ Vec3f unk_0x368; /* sliding velocity */
    /* 0x0374 */ u8 unk_0x374[0x3F8 - 0x374];
    /* 0x03F8 */ u8 mFrameTimer;
    /* 0x03F9 */ u8 mFrame;
    /* 0x03FA */ u8 unk_0x3FA[0x434 - 0x3FA];
    /* 0x0434 */ u8 unk_0x434;
    /* 0x0435 */ u8 unk_0x435[0xBF0 - 0x435];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
    /* 0x0BF4 */ u8 unk_0xBF4[0x1240 - 0xBF4];
    /* 0x1240 */ s32 unk_0x1240; /* state */
} UnkPlayer;

extern s32 lbl_80539D44[];     // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)
extern const f32 lbl_8054035C; // 32.0f
extern const f32 lbl_80540360; // 0.0f

f32 fn_8022C6AC(s32 index);
u8 fn_80234ECC(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
u8 fn_80250D30(UnkPlayer* player);
void fn_80251AEC(UnkPlayer* player, s32 state);

static inline u8 isNearZero(f32 value, f32 range) {
    u8 result = FALSE;

    if (-range <= value && value <= range) {
        result = TRUE;
    }
    return result;
}

static inline u8 Vec3f_isNearXY(const Vec3f* a, const Vec3f* b, f32 range) {
    u8 result = FALSE;

    if (isNearZero(a->x - b->x, range) && isNearZero(a->y - b->y, range)) {
        result = TRUE;
    }
    return result;
}

static inline u8 Vec3f_isNear(const Vec3f* a, const Vec3f* b, f32 range) {
    u8 result = FALSE;

    if (Vec3f_isNearXY(a, b, range) && isNearZero(a->z - b->z, range)) {
        result = TRUE;
    }
    return result;
}

static inline f32 UnkPlayer_getInput(const UnkPlayer* player) {
    return fn_8022C6AC(player->mIndex);
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* v) {
    return Vec3f_lengthSq(v) <= lbl_8054035C * FLT_EPSILON;
}

void fn_8027EEB4(UnkPlayer* player) {
    if ((!fn_80240808(player) || !fn_80234ECC(fn_80240644(player))) && fn_80250D30(player)) {
        fn_80251AEC(player, 0xD);
    } else if (player->unk_0x1240 != 3 && player->unk_0xBF0->unk_0xB7 != 0 && Vec3f_isZero(&player->unk_0x368) &&
               player->unk_0xBF0->unk_0xA0 == 0) {
        fn_80251AEC(player, 0);
        player->mFrameTimer = 0;
    } else if (player->unk_0xBF0->unk_0xB7 != 0 && fn_8022C6AC(player->mIndex) == 0.0f &&
               player->unk_0xBF0->unk_0xA0 == 0) {
        player->mFrameTimer = 0;
    } else if (player->unk_0xBF0->unk_0xB7 == 0 &&
               Vec3f_isNear(&player->mPos, &player->mPrevPos, lbl_8054035C * FLT_EPSILON) &&
               player->unk_0xBF0->unk_0xA0 == 0 && player->unk_0x434 == 0) {
        fn_80251AEC(player, 0);
        player->mFrameTimer = 0;
    } else {
        if (player->unk_0xBF0->unk_0xB7 != 0) {
            if (player->mFrameTimer % 3 == 0) {
                player->mFrameTimer += 2;
            } else {
                player->mFrameTimer++;
            }
        } else {
            player->mFrameTimer++;
        }
        if (player->mFrameTimer >= 0x18) {
            player->mFrameTimer = 0;
        }
    }
    player->mFrame = player->mFrameTimer / 3;
}
