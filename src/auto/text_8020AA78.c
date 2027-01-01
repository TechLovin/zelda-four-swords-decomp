// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; // size 0x38

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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

// Same actor as in text_8020AE50.c
typedef struct UnkActor_8020AA78 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ Rect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x98 - 0x80];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x270 - 0x250];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 mOwnerId;
    /* 0x2AC */ s32 unk_0x2AC; // next direction
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1;
    /* 0x2B2 */ u8 unk_0x2B2[0x2B4 - 0x2B2];
    /* 0x2B4 */ Vec3f unk_0x2B4; // start velocity
    /* 0x2C0 */ Vec2f unk_0x2C0;
    /* 0x2C8 */ Vec2f unk_0x2C8; // target position
} UnkActor_8020AA78;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_8053EFB8;     // -0.2f
extern const f32 lbl_8053F964;     // 0.0f
extern const f32 lbl_8053F968;
extern const f32 lbl_8053F988;
extern const f32 lbl_8053F98C;
extern const f32 lbl_8053F990;
extern const f32 lbl_8053F994;
extern const f32 lbl_8053F998;
extern const f32 lbl_8053F99C;
extern const f32 lbl_8053F9A0;
extern const f32 lbl_8053F9A4;
extern const f32 lbl_8053F9A8;

s32 fn_801CD664(s32 max); // random integer in [0, max)
s32 fn_801D0280(UnkActor_8020AA78* self, s32 player);
s32 fn_801D05F8(UnkActor_8020AA78* self, Vec3f* pos, f32 range); // player in range, -1 if none
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor_8020AA78* self, u32 soundId, s32 arg2);

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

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

void fn_8020AA78(UnkActor_8020AA78* self, s32 state) {
    if (self->unk_0x230 & 0x2000) {
        switch (state) {
        case 8:
        case 11:
        case 12:
            break;
        default:
            return;
        }
    }

    switch (state) {
    case 0:
    case 3:
    case 12:
        break;
    case 1:
        fn_801D22DC(&self->mAnim, 1, 0, 0);
        Vec3f_set(&self->unk_0x2B4, lbl_8053F964, lbl_8053F964, lbl_8053F964);
        break;
    case 2:
        fn_801D22DC(&self->mAnim, 4, 0, 0);
        break;
    case 4:
        fn_801D22DC(&self->mAnim, 8, 0, 0);
        break;
    case 5:
        fn_801D22DC(&self->mAnim, 1, 0, 0);
        Vec3f_set(&self->unk_0x2B4, lbl_8053F988 * self->unk_0x2C0.x, lbl_8053F988 * self->unk_0x2C0.y,
                  lbl_8053F98C * (lbl_8053F990 * -lbl_8053EFB8));
        break;
    case 6:
        fn_801D22A0(&self->mAnim, 5, 2);
        break;
    case 7:
        self->unk_0x230 &= ~0x4000;
        self->mDirection = self->unk_0x2AC;
        fn_801D22DC(&self->mAnim, 1, 0, 0);
        self->unk_0x2B4.x = lbl_8053F964;
        self->unk_0x2B4.y = lbl_8053F964;
        switch (self->mDirection) {
        case 0:
            self->unk_0x2B4.x = lbl_8053F994;
            self->unk_0x2B4.y = lbl_8053F964;
            break;
        case 1:
            self->unk_0x2B4.x = lbl_8053F998;
            self->unk_0x2B4.y = lbl_8053F964;
            break;
        case 2:
            self->unk_0x2B4.x = lbl_8053F964;
            self->unk_0x2B4.y = lbl_8053F994;
            break;
        case 3:
            self->unk_0x2B4.x = lbl_8053F964;
            self->unk_0x2B4.y = lbl_8053F998;
            break;
        }
        self->unk_0x2B4.z = lbl_8053F98C * (lbl_8053F990 * -lbl_8053EFB8);
        self->unk_0x2B1 = self->unk_0x2B0;
        if (self->unk_0x2B1 < 1) {
            self->unk_0x2B1 = 1;
        }
        break;
    case 8: {
        Vec2f direction;
        s32 player;
        s16 angle;

        self->unk_0x230 &= ~0x2000;
        fn_801D22DC(&self->mAnim, 1, 0, 0);
        player = fn_801D05F8(self, &self->mPos, lbl_8053F964);
        if (player >= 0) {
            angle = fn_801D0280(self, player) - 0x8000;
        } else {
            angle = fn_801CD664(0x10000);
        }
        Vec2f_set(&direction, getSin(angle), getCos(angle));
        Vec2f_scale(&direction, 4.0f);
        Vec3f_set(&self->unk_0x2B4, direction.x, direction.y, lbl_8053F98C * (lbl_8053F990 * -lbl_8053EFB8));
        self->unk_0x2B1 = 3;
        break;
    }
    case 9:
        self->unk_0x230 &= ~0x8000;
        fn_801D22DC(&self->mAnim, 1, 0, 0);
        Vec3f_set(&self->unk_0x2B4, lbl_8053F9A0 * (self->unk_0x2C8.x - self->mPos.x),
                  lbl_8053F9A0 * (self->unk_0x2C8.y - self->mPos.y),
                  lbl_8053F98C * (lbl_8053F9A4 * -lbl_8053EFB8));
        break;
    case 10:
        fn_801D22DC(&self->mAnim, 4, 0, 0);
        break;
    case 11:
        fn_801D22DC(&self->mAnim, 9, 0, 0);
        fn_801F0E34(self, 0x50038, 0);
        Rect_set(&self->unk_0x060, lbl_8053F968, lbl_8053F968, lbl_8053F9A8, lbl_8053F9A8);
        Rect_copy(&self->unk_0x070, &self->unk_0x060);
        break;
    }

    self->unk_0x24C = 0;
    self->mState = state;
}
