// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mName; /* four characters */
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ void* mHeap;
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

typedef struct UnkWalker {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x238 - 0x48];
    /* 0x238 */ s32 mIsWalking;
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 mTimer;
    /* 0x24C */ s32 mTargetIndex; /* in the actor manager, -1 for none */
    /* 0x250 */ u8 unk_0x250[0x25C - 0x250];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ s32 mFrameDuration;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 mAnim;
} UnkWalker;

extern const s32 lbl_80474B58[4]; /* textures by direction: { 0x3A9, 0x3B1, 0x3A1, 0x399 } */
extern const s32 lbl_80474B68[8]; /* frame durations: { 3, 3, 4, 3, 3, 3, 4, 3 } */
extern f32 lbl_80534C00[];        /* atan table */
extern const f32 lbl_80542B0C;    /* 0.0f */
extern const f32 lbl_80542B28;    /* 40.0f */
extern const f32 lbl_80542B50;    /* 32768.0f / 3.1415927f */
extern const f32 lbl_80542B58;    /* 80.0f */
extern const f32 lbl_80542BBC;    /* 4.0f */
extern const f32 lbl_80542BC0;    /* 30.0f */

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
u8 fn_801F2618(UnkWalker* self, Vec3f* normal, s32 arg2);
UnkActorManager* fn_801F856C(void);

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_80542B50;
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(const __vec2x32float__*)&other->x;
    self->z = other->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline s32 getActorCount(void) {
    UnkActorManager* manager = fn_801F856C();
    s32 count = manager->mCount;

    return count;
}

static inline UnkActor* getActor(s32 index) {
    UnkActorManager* manager = fn_801F856C();

    return manager->mActors[index];
}

void fn_803645B4(UnkWalker* self) {
    Vec3f pos;
    UnkActor* actor;
    s32 i;
    s32 count;
    u16 angle;

    if (self->mTimer != 0 && self->mIsWalking == 0) {
        return;
    }

    if (self->mIsWalking == 0) {
        if (self->mTargetIndex >= 0) {
            actor = getActor(self->mTargetIndex);
            if (actor != NULL) {
                actor->unk_0x11C = 0;
            }
        }

        count = fn_801F856C()->mCount;
        for (i = 0; i < count; i++) {
            UnkActor* rupee = getActor(i);
            if (rupee != NULL && rupee->mName == 'RUPY') {
                Vec3f_copy(&pos, &rupee->mPos);
                pos.y += lbl_80542BBC;
                if (lbl_80542B0C == pos.z && fn_80047204(&self->mPos, &pos) < lbl_80542B58 &&
                    fn_80047204(&self->mPos, &pos) > lbl_80542BC0) {
                    self->mIsWalking = 1;
                    self->mVelocity.x = (pos.x - self->mPos.x) / lbl_80542B28;
                    self->mVelocity.y = (pos.y - self->mPos.y) / lbl_80542B28;
                    self->mTargetIndex = i;
                    self->mFrame = 0;
                    self->mFrameIndex = 0;
                    self->mFrameTimer = 3;

                    angle = atan2Angle(self->mVelocity.y, self->mVelocity.x);
                    if (angle >= 0x2000 && angle < 0x6000) {
                        self->mDirection = 0;
                    } else if (angle >= 0x6000 && angle < 0xA000) {
                        self->mDirection = 2;
                    } else if (angle >= 0xA000 && angle < 0xE000) {
                        self->mDirection = 1;
                    } else {
                        self->mDirection = 3;
                    }
                    self->mAnim = lbl_80474B58[self->mDirection];
                    self->mTimer = 60;
                    return;
                }
            }
        }
    } else {
        Vec3f_add(&self->mPos, &self->mVelocity);
        fn_801F2618(self, NULL, 0);

        actor = getActor(self->mTargetIndex);
        if (actor == NULL) {
            self->mTargetIndex = -1;
            self->mIsWalking = 0;
            self->mFrame = 0;
            self->mFrameIndex = 0;
            return;
        }

        if (self->mFrameTimer == 0) {
            self->mFrame++;
            if (self->mFrame >= 8) {
                self->mFrame = 0;
            }
            self->mFrameTimer = lbl_80474B68[self->mFrame];
        }

        Vec3f_copy(&pos, &actor->mPos);
        pos.y += lbl_80542BBC;
        if (fn_80047204(&self->mPos, &pos) < lbl_80542BBC) {
            self->mIsWalking = 0;
            self->mTimer = 30;
            self->mFrame = 0;
        } else if (self->mTimer == 0) {
            self->mIsWalking = 0;
            self->mTimer = 10;
            self->mFrame = 0;
        }
    }
}
