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

/* a push that fades out over mTimer frames */
typedef struct UnkKnockback {
    /* 0x0 */ s32 mTimer;
    /* 0x4 */ Vec2f mVelocity;
} UnkKnockback; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x60 - 0x8];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0xC4 - 0x70];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0x198 - 0xC5];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 mState; /* set by fn_80205E0C */
    /* 0x24C */ u8 unk_0x24C[0x350 - 0x24C];
    /* 0x350 */ s32 unk_0x350; /* index into lbl_8046A238 */
    /* 0x354 */ u8 unk_0x354[0x35C - 0x354];
    /* 0x35C */ UnkKnockback mKnockback;
} UnkActor;

typedef struct UnkStruct_8046A238 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 unk_0x08; /* passed to fn_80238548 */
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkStruct_8046A238; // size 0x14

extern const UnkStruct_8046A238 lbl_8046A238[4];
extern const f32 lbl_8053F8A8; // 1.0f
extern const f32 lbl_8053F8AC; // 0.0f
extern const f32 lbl_8053F8B0;
extern const f32 lbl_8053F8B4;
extern const f32 lbl_8053F8B8;

void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
void fn_801D2978(UnkKnockback* self, const Vec2f* to, const Vec2f* from, s32 timer, f32 speed);
u8 fn_801F2740(UnkActor* self, s32 player); /* mask of the players touching the actor */
void fn_801F3128(UnkActor* actor, Vec2f* center);
void fn_801F31C4(UnkActor* actor, UnkRect* rect);
u8 fn_801F329C(UnkActor* self, s32 player);
void fn_80205E0C(UnkActor* self, s32 state);
u8 fn_802064E0(UnkActor* self);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
void fn_802397B4(UnkRect* rect, s32 layer, s32 id);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void convertPos(const Vec2f* pos, Vec3f* result) {
    Vec3f worldPos;

    Vec3f_set(&worldPos, pos->x, pos->y, lbl_8053F8AC);
    fn_801CD0D0(&worldPos, result);
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

u8 fn_80206CA8(UnkActor* self) {
    u8 mask = 0;
    s32 i;

    if (!self->unk_0x0C4 && self->mRect.right - self->mRect.left > lbl_8053F8AC &&
        self->mRect.bottom - self->mRect.top > lbl_8053F8AC && !fn_802064E0(self)) {
        switch (self->mState) {
        case 2: {
            f32 left = self->mRect.left;
            f32 top = self->mRect.top;
            f32 right = self->mRect.right;
            f32 bottom = self->mRect.bottom;

            UnkRect_set(&self->mRect, lbl_8053F8B0, lbl_8053F8B4, lbl_8053F8B8, lbl_8053F8B8);
            mask = fn_801F2740(self, -1);
            UnkRect_set(&self->mRect, left, top, right, bottom);
            if (mask) {
                Vec2f center;

                fn_801F3128(self, &center);
                for (i = 0; i < 4; i++) {
                    if (mask & (1 << i)) {
                        Vec2f pos;

                        if (fn_801F329C(self, i)) {
                            Vec3f result;
                            Vec3f worldPos;

                            Vec3f_set(&worldPos, center.x, center.y, lbl_8053F8AC);
                            fn_801CD0D0(&worldPos, &result);
                            Vec2f_set(&pos, result.x, result.y);
                        } else {
                            Vec2f_set(&pos, center.x, center.y);
                        }
                        fn_80238548(i, 0, &pos, lbl_8046A238[self->unk_0x350].unk_0x08);
                        if (self->mState != 5) {
                            fn_801D2978(&self->mKnockback, &pos, (Vec2f*)fn_8023E724(i), 24, lbl_8053F8A8);
                            fn_80205E0C(self, 5);
                        }
                    }
                }
            }
            break;
        }
        case 3:
        case 4:
        case 9:
            break;
        default: {
            UnkRect rect;

            fn_801F31C4(self, &rect);
            fn_802397B4(&rect, self->mLayer, self->mId);
            break;
        }
        }
    }
    return mask;
}
