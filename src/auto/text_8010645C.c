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

/* Same object as in text_8010666C.c and text_8010673C.c */
typedef struct UnkActor_8010645C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x274 - 0x70];
    /* 0x274 */ Vec3f unk_0x274; /* mPos when all players got on */
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ u8 unk_0x288[0x290 - 0x288];
    /* 0x290 */ s32 mState;
    /* 0x294 */ u8 unk_0x294[0x29C - 0x294];
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ s32 mTimer;
} UnkActor_8010645C;

extern void* lbl_8053AAF8;
extern const f32 lbl_8053C270; /* 8.0f */
extern const f32 lbl_8053C274; /* 0.0f */
extern const f32 lbl_8053C27C; /* -0.1f */
extern const f32 lbl_8053C280; /* 0.999f */

void fn_80136798(void* self, s32 arg1, s32 arg2);
void fn_801F5930(UnkActor_8010645C* self);
void fn_8022DF48(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_8023DF68(s32 player, const Vec3f* offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus on
static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
#pragma cplusplus reset

static inline u8 isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom) {
        result = TRUE;
    }
    return result;
}

static inline BOOL isPlayerLayer(s32 layer, s32 player) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

static inline u8 isPlayerInRect(s32 layer, s32 player, const Vec3f* center, const UnkRect* rect) {
    Vec3f pos;
    f32 x;
    f32 y;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (!isPlayerLayer(layer, player)) {
        return FALSE;
    }
    Vec3f_copy(&pos, fn_8023E724(player));
    x = lbl_8053C270 + center->x;
    y = lbl_8053C270 + center->y;
    left = rect->left + x;
    top = rect->top + y;
    right = rect->right + x;
    bottom = rect->bottom + y;
    if (isInside(&pos, left, top, right, bottom)) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 isPlayerOn(const UnkActor_8010645C* self, s32 player) {
    Vec3f pos;
    f32 x;
    f32 y;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (!isPlayerLayer(self->mLayer, player)) {
        return FALSE;
    }
    Vec3f_copy(&pos, fn_8023E724(player));
    x = lbl_8053C270 + self->mPos.x;
    y = lbl_8053C270 + self->mPos.y;
    left = self->mRect.left + x;
    top = self->mRect.top + y;
    right = self->mRect.right + x;
    bottom = self->mRect.bottom + y;
    if (isInside(&pos, left, top, right, bottom)) {
        return TRUE;
    }
    return FALSE;
}

/* state 0: starts once all players are on */
static inline void waitForPlayers(UnkActor_8010645C* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!isPlayerOn(self, i)) {
            return;
        }
    }
    self->mState = 1;
    Vec3f_copy(&self->unk_0x274, &self->mPos);
}

/* state 1: moves up with the players */
static inline void moveUp(UnkActor_8010645C* self) {
    Vec3f offset;
    s32 i;

    self->mTimer++;
    Vec3f_set(&offset, lbl_8053C274, lbl_8053C27C, lbl_8053C274);
    Vec3f_add(&self->mPos, &offset);
    self->unk_0x280 *= lbl_8053C280;
    self->unk_0x284 *= lbl_8053C280;
    for (i = 0; i < 4; i++) {
        fn_8022DF48(i);
        fn_8023DF68(i, &offset);
    }
    if (self->mTimer >= 120) {
        self->mState = 2;
        self->mTimer = 0;
    }
}

void fn_8010645C(UnkActor_8010645C* self) {
    Vec3f offset;
    s32 i;

    fn_801F5930(self);
    switch (self->mState) {
        case 3:
            break;
        case 0:
            for (i = 0; i < 4; i++) {
                if (!isPlayerInRect(self->mLayer, i, &self->mPos, &self->mRect)) {
                    return;
                }
            }
            self->mState = 1;
            Vec3f_copy(&self->unk_0x274, &self->mPos);
            break;
        case 1:
            self->mTimer++;
            Vec3f_set(&offset, lbl_8053C274, lbl_8053C27C, lbl_8053C274);
            Vec3f_add(&self->mPos, &offset);
            self->unk_0x280 *= lbl_8053C280;
            self->unk_0x284 *= lbl_8053C280;
            for (i = 0; i < 4; i++) {
                fn_8022DF48(i);
                fn_8023DF68(i, &offset);
            }
            if (self->mTimer >= 120) {
                self->mState = 2;
                self->mTimer = 0;
            }
            break;
        case 2:
            fn_802D9FF4(fn_802D6A9C(), self->unk_0x29C, self->unk_0x2A0);
            fn_80136798(lbl_8053AAF8, 0xD, 0);
            self->mState = 3;
            break;
    }
}
