// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* See text_801DA7C0.c */
typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0;

/* See text_801DA504.c */
typedef struct UnkClass_801DA504 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ Rect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0xD8 - 0x80];
    /* 0x0D8 */ s32 unk_0x0D8; /* elapsed frames */
    /* 0x0DC */ s32 unk_0x0DC; /* total frames */
    /* 0x0E0 */ u8 unk_0x0E0[0x230 - 0xE0];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
    /* 0x2C0 */ u8 unk_0x2C0[0x336 - 0x2C0];
    /* 0x336 */ u16 unk_0x336;
    /* 0x338 */ u16 unk_0x338;
    /* 0x33A */ u8 unk_0x33A[0x33C - 0x33A];
    /* 0x33C */ u16 unk_0x33C; /* frames until it looks for a target again */
    /* 0x33E */ u8 unk_0x33E;
    /* 0x33F */ u8 unk_0x33F;
} UnkClass_801DA504;

extern const f32 lbl_8053F1CC; /* 0.0f */
extern const f32 lbl_8053F1D8; /* 1.0f */
extern const f32 lbl_8053F1DC; /* -1.0f */
extern const f32 lbl_8053F224; /* 1.2f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
BOOL fn_801DA994(UnkAnim_801DA7C0* self, s32 pattern, s32 mode); /* starts the pattern unless it's already playing */
void fn_801DA9E8(UnkAnim_801DA7C0* self, s32 pattern, s32 mode); /* starts the pattern */
void* fn_801DAC6C(void);
void fn_801DAE24(void* self);
void fn_801E631C(UnkClass_801DA504* self);
void fn_801E6394(UnkClass_801DA504* self);
void fn_801F0E34(UnkClass_801DA504* actor, u32 soundId, s32 arg2);

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_801D9C58(UnkClass_801DA504* self, u32 state) {
    self->unk_0x336 = 0;
    if (self->mState == 17) {
        self->mFlags &= ~0x80;
    }

    switch (state) {
        case 2:
            fn_801DA9E8(&self->mAnim, 3, 0);
            fn_801F0E34(self, 0x40052, 0);
            break;
        case 3:
            fn_801DA9E8(&self->mAnim, 4, 0);
            fn_801F0E34(self, 0x4005D, 0);
            break;
        case 4:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA994(&self->mAnim, 0, 2);
            break;
        case 5:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            switch (self->mState) {
                case 6:
                case 7:
                    fn_801DA9E8(&self->mAnim, 2, 0);
                    break;
                default:
                    fn_801DA9E8(&self->mAnim, 1, 0);
                    break;
            }
            fn_801F0E34(self, 0x40052, 0);
            break;
        case 6:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 3, 0);
            fn_801F0E34(self, 0x40052, 0);
            break;
        case 7:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 4, 0);
            fn_801F0E34(self, 0x4005D, 0);
            if (self->mState == 5) {
                self->mFlags |= 0x4000;
            } else {
                self->mFlags &= ~0x4000;
            }
            break;
        case 8:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 5, 0);
            fn_801F0E34(self, 0x40056, 0);
            fn_801E6394(self);
            fn_801E631C(self);
            break;
        case 9:
            self->mFlags &= ~0x280;
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 6, 0);
            fn_801F0E34(self, 0x40057, 0);
            fn_801E631C(self);
            break;
        case 10:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 7, 0);
            break;
        case 11:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F224;
            fn_801DA994(&self->mAnim, 8, 2);
            if (self->mState != 12) {
                self->unk_0x33C = fn_801CD664(241) + 120;
            }
            break;
        case 12:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 9, 0);
            break;
        case 13:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 14, 0);
            break;
        case 14:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 15, 0);
            break;
        case 15:
            self->unk_0x33F = 0;
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 10, 0);
            break;
        case 16:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 11, 0);
            break;
        case 17:
            self->mFlags |= 0x80;
            self->unk_0x250 = -1;
            self->unk_0x336 = fn_801CD664(1) + 240;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA994(&self->mAnim, 12, 2);
            fn_801F0E34(self, 0x40057, 0);
            fn_801E631C(self);
            break;
        case 18:
            self->unk_0x250 = -1;
            self->unk_0x258 = lbl_8053F1CC;
            fn_801DA9E8(&self->mAnim, 13, 0);
            break;
        case 19:
            /* no hitbox */
            Rect_set(&self->unk_0x060, lbl_8053F1D8, lbl_8053F1D8, lbl_8053F1DC, lbl_8053F1DC);
            Rect_copy(&self->unk_0x070, &self->unk_0x060);
            self->unk_0x258 = lbl_8053F1CC;
            self->unk_0x254 = lbl_8053F1CC;
            Vec3f_set(&self->mVelocity, lbl_8053F1CC, lbl_8053F1CC, lbl_8053F1CC);
            self->unk_0x0D8 = 16;
            self->unk_0x0DC = 16;
            fn_801F0E34(self, 0x4005A, 0);
            break;
        case 20:
            fn_801DAE24(fn_801DAC6C());
            break;
    }

    self->unk_0x24C = 0;
    self->mState = state;
}
