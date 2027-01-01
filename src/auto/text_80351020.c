// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0xC - 0x8];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x80 - 0x18];
    /* 0x80 */ Rect mRect; // relative to mPos
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_805425D8;     /* 0.0f */
extern const f32 lbl_80542600;     /* 0.5f */
extern const f32 lbl_80542604;     /* 3.0f */
extern const f32 lbl_80542628;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_8054262C;     /* -2.0f */

#pragma cplusplus on
extern "C" f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
extern "C" void fn_8022DF48(s32 player);
extern "C" void fn_8022E088(s32 player, s32 index, Vec3f* pos);
extern "C" s32 fn_8023DE58(s32 player); /* the player's layer */

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_80542628;
}

static inline bool isPlayerLayer(s32 layer, s32 player) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    return isPlayerLayer(layer, player);
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805425D8) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_80542600 * guess * (lbl_80542604 - x * (guess * guess)));
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_Sub(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline u8 Rect_containsPoint(const Rect* rect, const Vec3f* pos, f32 margin) {
    f32 bottom;
    f32 right;
    f32 top;
    f32 left;
    f32 y = pos->y;
    f32 x = pos->x;

    left = rect->left - margin;
    top = rect->top - margin;
    right = rect->right + margin;
    bottom = rect->bottom + margin;
    return x >= left && y >= top && x < right && y < bottom;
}

static inline u8 Rect_contains(const Rect* rect, f32 x, f32 y, f32 margin) {
    f32 left = rect->left - margin;
    f32 top = rect->top - margin;
    f32 right = rect->right + margin;
    f32 bottom = rect->bottom + margin;

    return x >= left && y >= top && x < right && y < bottom;
}

BOOL fn_80351020(UnkActor* self, s32 player) {
    s32 i;

    if (!isPlayerInLayer(player, self->mLayer)) {
        return FALSE;
    }
    for (i = 0; i < 8; i++) {
        Vec3f pos;
        s16 angle;
        f32 length;

        fn_8022E088(player, i, &pos);
        Vec3f_Sub(&pos, &self->mPos);
        pos.z = 0.0f;
        angle = atan2s(pos.y, pos.x);
        length = fastSqrt(pos.x * pos.x + pos.y * pos.y);
        Vec3f_Set(&pos, length * coss(angle), length * sins(angle), 0.0f);
        if (Rect_containsPoint(&self->mRect, &pos, -2.0f)) {
            fn_8022DF48(player);
            return TRUE;
        }
    }
    return FALSE;
}
