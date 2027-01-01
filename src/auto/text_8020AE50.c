// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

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

typedef struct UnkActor_8020AE50 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ Rect unk_0x070;
    /* 0x080 */ Rect unk_0x080;
    /* 0x090 */ s32 unk_0x090; // spawn parameter: id of the owner
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x194 - 0xB4];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 mOwnerId;
    /* 0x2AC */ u8 unk_0x2AC[0x2B4 - 0x2AC];
    /* 0x2B4 */ Vec3f unk_0x2B4; // start velocity
} UnkActor_8020AE50;

typedef struct UnkOwner_8020AE50 {
    /* 0x000 */ u8 unk_0x000[0x340];
    /* 0x340 */ s32 unk_0x340;
} UnkOwner_8020AE50;

extern const AnimFrame* lbl_804A5D38[10];
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_8053EFB8;     // -0.2f
extern const f32 lbl_8053F964;     // 0.0f
extern const f32 lbl_8053F968;
extern const f32 lbl_8053F970; // 0.3f
extern const f32 lbl_8053F974;
extern const f32 lbl_8053F978;
extern const f32 lbl_8053F98C;
extern const f32 lbl_8053F9A8;
extern f32 lbl_8053F9AC; // 1.5f
extern const f32 lbl_8053F9B0;

s32 fn_801CD664(s32 max); // random integer in [0, max)
s32 fn_801D0280(UnkActor_8020AE50* self, s32 player);
s32 fn_801D05F8(UnkActor_8020AE50* self, Vec3f* pos, f32 range); // player in range, -1 if none
void fn_801D0ED0(UnkActor_8020AE50* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801F0E34(UnkActor_8020AE50* self, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); // actor manager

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

void fn_8020AE50(UnkActor_8020AE50* self) {
    UnkOwner_8020AE50* owner;

    fn_801D0ED0(self);
    Rect_set(&self->unk_0x060, lbl_8053F968, lbl_8053F968, lbl_8053F9A8, lbl_8053F9A8);
    Rect_copy(&self->unk_0x070, &self->unk_0x060);
    Rect_set(&self->unk_0x080, lbl_8053F968, lbl_8053F968, lbl_8053F9A8, lbl_8053F9A8);
    self->unk_0x0B0 = 0x50303;
    self->mDirection = 2;
    self->unk_0x230 |= 0x80;
    self->unk_0x194 = 1;
    self->mOwnerId = self->unk_0x090;
    owner = fn_801F666C(fn_801F856C(), self->mOwnerId);
    fn_801D2608(&self->mAnim, lbl_804A5D38, 10);
    switch (owner->unk_0x340) {
    case 0:
        self->mState = 6;
        fn_801D22DC(&self->mAnim, 5, 2, 0);
        Rect_set(&self->unk_0x060, lbl_8053F974, lbl_8053F974, lbl_8053F978, lbl_8053F978);
        Rect_copy(&self->unk_0x070, &self->unk_0x060);
        break;
    case 1:
    case 2:
        self->mState = 0;
        fn_801D22DC(&self->mAnim, 0, 0, 0);
        fn_801F0E34(self, 0x50037, 0);
        break;
    case 3: {
        Vec2f direction;
        s32 player;
        s16 angle;

        self->mState = 3;
        fn_801D22DC(&self->mAnim, 7, 0, 0);
        fn_801F0E34(self, 0x50037, 0);
        player = fn_801D05F8(self, &self->mPos, lbl_8053F964);
        if (player >= 0) {
            angle = fn_801D0280(self, player) - 0x8000;
        } else {
            angle = fn_801CD664(0x10000);
        }
        Vec2f_set(&direction, getSin(angle), getCos(angle));
        Vec2f_scale(&direction, 1.5f);
        Vec3f_set(&self->unk_0x2B4, direction.x, direction.y,
                  lbl_8053F98C * (lbl_8053F9B0 * (lbl_8053F970 * -lbl_8053EFB8)));
        self->mVelocity.x = self->unk_0x2B4.x;
        self->mVelocity.y = self->unk_0x2B4.y;
        self->mVelocity.z = self->unk_0x2B4.z;
        break;
    }
    }
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F964;
    self->unk_0x258 = lbl_8053F964;
}
