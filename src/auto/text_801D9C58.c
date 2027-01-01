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
