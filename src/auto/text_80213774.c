// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} UnkColor; // size 0x4

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xB0 - 0xA4];
    /* 0xB0 */ Vec2f mGlobalPScl;
    /* 0xB8 */ UnkColor mGlobalPrmClr;
} JPABaseEmitter;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x70[0xB0 - 0x70];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x230 - 0xB4];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of the current state
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ UnkColor unk_0x4;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FB48; /* 1.0f */
extern const f32 lbl_8053FB54; /* 0.0f */
extern const f32 lbl_8053FB58; /* -1.0f */
extern const f32 lbl_8053FB5C; /* 8.0f */
extern const f32 lbl_8053FB60; /* -8.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801CD664(s32 max);
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void Vec3f_set(Vec3f* vec, const Vec3f* src) {
    vec->x = src->x;
    vec->y = src->y;
    vec->z = src->z;
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* emitter, const Vec3f* scale) {
    Vec3f_set(&emitter->mGlobalScl, scale);
    Vec2f_set(&emitter->mGlobalPScl, scale->x, scale->y);
}

static inline void JPABaseEmitter_setGlobalPrmColor(JPABaseEmitter* emitter, u8 r, u8 g, u8 b) {
    emitter->mGlobalPrmClr.r = r;
    emitter->mGlobalPrmClr.g = g;
    emitter->mGlobalPrmClr.b = b;
}

void fn_80213774(UnkActor* self, s32 state) {
    JPABaseEmitter* emitter;
    UnkColor color;

    switch (state) {
        case 0:
        case 1:
            if (state == 0) {
                self->unk_0x230 &= ~0x4000;
            }
            UnkRect_set(&self->mRect, 1.0f, 1.0f, -1.0f, -1.0f);
            break;
        case 2:
            UnkRect_set(&self->mRect, 1.0f, 1.0f, -1.0f, -1.0f);
            if (self->mState == 0 || self->mState == 1) {
                self->unk_0x250 = fn_801CD664(21) + 10;
            } else {
                self->unk_0x250 = fn_801CD664(121) + 60;
            }
            break;
        case 3:
            UnkRect_set(&self->mRect, 1.0f, 1.0f, -1.0f, -1.0f);
            fn_801D22DC(&self->mAnim, 0, 0, 0);
            emitter = fn_8013CC50(self->mLayer, &self->mPos, 0x1DA, 0, 0, NULL, NULL, 1, 1.0f);
            if (emitter != NULL) {
                JPABaseEmitter_setGlobalScale(emitter, &self->mScale);
                color = lbl_8053AB10->unk_0x2C->unk_0x4;
                JPABaseEmitter_setGlobalPrmColor(emitter, color.r, color.g, color.b);
            }
            fn_801F0E34(self, 0x50033, 0);
            break;
        case 4:
            UnkRect_set(&self->mRect, -8.0f * self->mScale.x, -8.0f * self->mScale.y, 8.0f * self->mScale.x,
                        8.0f * self->mScale.y);
            self->unk_0x250 = fn_801CD664(61) + 30;
            fn_801D22A0(&self->mAnim, 1, 2);
            fn_801F0E34(self, 0x50035, 0);
            break;
        case 5:
            UnkRect_set(&self->mRect, -8.0f * self->mScale.x, -8.0f * self->mScale.y, 8.0f * self->mScale.x,
                        8.0f * self->mScale.y);
            fn_801D22DC(&self->mAnim, 2, 0, 0);
            break;
        case 6:
            UnkRect_set(&self->mRect, -8.0f * self->mScale.x, -8.0f * self->mScale.y, 8.0f * self->mScale.x,
                        8.0f * self->mScale.y);
            fn_801D22DC(&self->mAnim, 3, 0, 0);
            break;
    }

    self->mTimer = 0;
    self->mState = state;
    if (self->mState == 0) {
        self->unk_0xB0 = 0;
    } else if (self->mRect.right - self->mRect.left > 0.0f && self->mRect.bottom - self->mRect.top > 0.0f) {
        if (self->unk_0x230 & 0x2000) {
            self->unk_0xB0 = 0x40004;
        } else {
            self->unk_0xB0 = 0x11101;
        }
    } else if (self->unk_0x230 & 0x2000) {
        self->unk_0xB0 = 0;
    } else {
        self->unk_0xB0 = 0x1000;
    }
}
