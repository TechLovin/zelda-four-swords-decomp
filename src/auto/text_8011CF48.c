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

typedef struct UnkActor_8011CF48 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x234 - 0x30];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ f32 mSpeed;      // speed of the camera's y
    /* 0x240 */ Vec2f mCenter;   // centre of the camera's view
    /* 0x248 */ u8 unk_0x248[0x258 - 0x248];
    /* 0x258 */ f32 mViewWidth;
} UnkActor_8011CF48;

typedef struct UnkClass_8011921C {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 unk_0x8; // frame
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ UnkActor_8011CF48** mBegin;
    /* 0x14 */ UnkActor_8011CF48** mEnd;
} UnkClass_8011921C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const s32 lbl_80464BBC[11]; // frame each state starts at
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C860; // 0.0f
extern const f32 lbl_8053C864;
extern const f32 lbl_8053C868;
extern const f32 lbl_8053C86C;
extern const f32 lbl_8053C870;
extern const f32 lbl_8053C874;
extern const f32 lbl_8053C878;
extern const f32 lbl_8053C87C; // 1.0f
extern const f32 lbl_8053C880;
extern const f32 lbl_8053C884;

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
/* first actor with that id from `first` on, mEnd if none */
UnkActor_8011CF48** fn_8011871C(UnkClass_8011921C* self, UnkActor_8011CF48** first, u32 id);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_8030C7C4(void* arg0, const Vec2f* center, f32 width); /* sets the camera's view */

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

void fn_8011CF48(UnkActor_8011CF48* self) {
    switch (self->mState) {
    case 0:
    case 9:
        break;
    case 2: {
        Vec2f center;

        if (self->mCenter.y - (self->unk_0x24.y - lbl_8053C864) >= lbl_8053C868) {
            fn_801CD950(&self->mSpeed, lbl_8053C86C, lbl_8053C870);
        } else {
            fn_801CD950(&self->mSpeed, lbl_8053C874, lbl_8053C878);
        }
        fn_801CD950(&self->mCenter.y, self->unk_0x24.y - lbl_8053C864, self->mSpeed);
        center.x = self->mCenter.x;
        center.y = self->mCenter.y;
        center.y = self->mCenter.y;
        fn_8030C7C4(lbl_8053AB10->unk_0x24, &center, self->mViewWidth);
        break;
    }
    case 1:
    case 3:
    case 4:
    case 5: {
        Vec2f center;

        center.x = self->mCenter.x;
        center.y = self->mCenter.y;
        fn_8030C7C4(lbl_8053AB10->unk_0x24, &center, self->mViewWidth);
        break;
    }
    case 6: {
        Vec2f center;

        if (fn_8011921C()->unk_0x8 >= lbl_80464BBC[6] + 20) {
            f32 remaining = lbl_80464BBC[7] - 75 - fn_8011921C()->unk_0x8;

            if (remaining < lbl_80539D44[0]) {
                self->mCenter.y = self->unk_0x24.y;
            } else {
                self->mCenter.y += lbl_8053C87C / remaining * (self->unk_0x24.y - self->mCenter.y);
            }
        }
        center.x = self->mCenter.x;
        center.y = self->mCenter.y;
        center.y = self->mCenter.y;
        fn_8030C7C4(lbl_8053AB10->unk_0x24, &center, self->mViewWidth);
        break;
    }
    case 7: {
        Vec2f center;

        center.x = self->mCenter.x;
        center.y = self->mCenter.y;
        center.y = self->mCenter.y;
        fn_8030C7C4(lbl_8053AB10->unk_0x24, &center, self->mViewWidth);
        break;
    }
    case 8: {
        Vec3f zero;
        Vec2f center;
        const Vec3f* target;
        UnkClass_8011921C* manager = fn_8011921C();
        UnkActor_8011CF48** it = fn_8011871C(manager, manager->mBegin, 'DMSW');

        if (it == fn_8011921C()->mEnd) {
            zero.x = lbl_8053C860;
            zero.y = lbl_8053C860;
            zero.z = lbl_8053C860;
            target = &zero;
        } else {
            target = &(*it)->mPos;
        }
        fn_801CD950(&self->mCenter.y, lbl_8053C880 + target->y, lbl_8053C884);
        center.x = self->mCenter.x;
        center.y = self->mCenter.y;
        fn_8030C7C4(lbl_8053AB10->unk_0x24, &center, self->mViewWidth);
        break;
    }
    }
}
