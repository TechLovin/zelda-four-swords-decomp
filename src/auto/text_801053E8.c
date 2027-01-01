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
    /* 0x18 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x60 */ Rect mRect; // relative to mPos
} UnkActor;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053C228;     /* 0.0f */
extern const f32 lbl_8053C22C;     /* 2.0f */
extern const f32 lbl_8053C230;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053C234;     /* 0.5f */
extern const f32 lbl_8053C238;     /* 3.0f */

#pragma cplusplus on
extern "C" f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
extern "C" void fn_8022DF48(s32 player);
extern "C" void fn_8022E088(s32 player, s32 index, Vec3f* pos);
extern "C" u8 fn_8023B0F4(s32 player, const Rect* rect, s32 layer, f32 arg3, u8 arg4);
extern "C" s32 fn_8023DE58(s32 player); /* the player's layer */
extern "C" UnkScene* fn_802D6A9C(void);

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_8053C230;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C228) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053C234 * guess * (lbl_8053C238 - x * (guess * guess)));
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

static inline void Rect_Copy(Rect* dst, const Rect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void Rect_Move(Rect* rect, const f32& x, const f32& y) {
    rect->left += x;
    rect->right += x;
    rect->top += y;
    rect->bottom += y;
}

static inline bool Rect_Contains(const Rect* rect, const Vec3f* pos) {
    return pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_801053E8(UnkActor* self, s32 player) {
    Rect rect;

    if (player < 0) {
        return FALSE;
    }
    s32 playerLayer = fn_8023DE58(player);
    s32 layer = self->mLayer;
    if (layer != playerLayer) {
        return FALSE;
    }
    Rect_Copy(&rect, &self->mRect);
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
        f32 x = self->mPos.x;
        f32 y = self->mPos.y;

        Rect_Move(&rect, x, y);
        rect.top -= lbl_8053C22C;
        if (fn_8023B0F4(player, &rect, self->mLayer, lbl_8053C228, 0)) {
            fn_8022DF48(player);
            return TRUE;
        }
        return FALSE;
    }
    for (s32 i = 0; i < 8; i++) {
        Vec3f pos;

        fn_8022E088(player, i, &pos);
        Vec3f_Sub(&pos, &self->mPos);
        pos.z = lbl_8053C228;
        s16 angle = atan2s(pos.y, pos.x);
        f32 length = fastSqrt(pos.x * pos.x + pos.y * pos.y);
        Vec3f_Set(&pos, length * coss(angle), length * sins(angle), lbl_8053C228);
        if (Rect_Contains(&rect, &pos)) {
            fn_8022DF48(player);
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset
