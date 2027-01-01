// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80364D0C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1A0 - 0x18];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x238 - 0x1A4];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mDirection; /* 0-3 */
    /* 0x240 */ s16 mAngle;     /* towards the 'EOWL' actor */
    /* 0x242 */ u8 unk_0x242[0x24C - 0x242];
    /* 0x24C */ s32 mOwlIndex; /* of the 'EOWL' actor in the manager, -1 when unset */
    /* 0x250 */ u8 unk_0x250[0x25C - 0x250];
    /* 0x25C */ s32 unk_0x25C; /* timer */
    /* 0x260 */ s32 unk_0x260; /* what the timer restarts from */
    /* 0x264 */ s32 unk_0x264; /* animation frame, 0 or 1 */
    /* 0x268 */ u8 unk_0x268[0x4];
    /* 0x26C */ s32 unk_0x26C;
} UnkActor_80364D0C;

typedef struct UnkManager_80364D0C {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_80364D0C* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_80364D0C;

extern f32 lbl_80534C00[]; /* atan table */
extern const s32 lbl_80474320[][4];
extern const s32 lbl_80474450[][2];
extern const f32 lbl_80542B50; /* radians to s16 angle */
extern const f32 lbl_80542B58;

#pragma cplusplus on

extern "C" {
UnkManager_80364D0C* fn_801F856C(void);          /* actor manager */
f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_80364D0C(UnkActor_80364D0C* self);
}

static inline s32 getCount(const UnkManager_80364D0C* self) { return self->mCount; }
static inline UnkActor_80364D0C* getActor(const UnkManager_80364D0C* self, s32 index) { return self->mActors[index]; }

static inline s32 getDirection(const UnkActor_80364D0C* self) { return self->mDirection; }

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80542B50;
}

static inline void findOwl(UnkActor_80364D0C* self) {
    s32 count = getCount(fn_801F856C());
    s32 i;

    for (i = 0; i < count; i++) {
        UnkActor_80364D0C* actor = fn_801F856C()->mActors[i];

        if (actor != NULL && actor->mName == 'EOWL') {
            self->mOwlIndex = i;
            break;
        }
    }
}

static inline void updateDirection(UnkActor_80364D0C* self, s32 index) {
    s32 oldDirection = self->mDirection;
    UnkActor_80364D0C* owl = getActor(fn_801F856C(), index);

    if (owl == NULL) {
        self->mOwlIndex = -1;
    } else if (fn_80047204(&self->mPos, &owl->mPos) >= lbl_80542B58) {
        self->mDirection = 0;
    } else {
        u16 angle;

        self->mAngle = atan2Angle(owl->mPos.y - self->mPos.y, owl->mPos.x - self->mPos.x);
        angle = self->mAngle;
        if (angle >= 0x2000 && angle < 0x6000) {
            self->mDirection = 0;
        } else if (angle >= 0x6000 && angle < 0xA000) {
            self->mDirection = 2;
        } else if (angle >= 0xA000 && angle < 0xE000) {
            self->mDirection = 1;
        } else {
            self->mDirection = 3;
        }
    }
    if (self->mDirection != oldDirection) {
        self->unk_0x26C = lbl_80474320[self->unk_0x238][self->mDirection];
        self->unk_0x25C = lbl_80474450[self->unk_0x238][0];
    }
}

void fn_80364D0C(UnkActor_80364D0C* self) {
    s32 index = self->mOwlIndex;

    if (index < 0) {
        s32 count = getCount(fn_801F856C());
        s32 i;

        for (i = 0; i < count; i++) {
            UnkActor_80364D0C* actor = fn_801F856C()->mActors[i];

            if (actor != NULL && actor->mName == 'EOWL') {
                self->mOwlIndex = i;
                break;
            }
        }
    } else {
        s32 oldDirection = getDirection(self);
        UnkActor_80364D0C* owl = getActor(fn_801F856C(), index);

        if (owl == NULL) {
            self->mOwlIndex = -1;
        } else if (fn_80047204(&self->mPos, &owl->mPos) >= lbl_80542B58) {
            self->mDirection = 0;
        } else {
            u16 angle;

            self->mAngle = atan2Angle(owl->mPos.y - self->mPos.y, owl->mPos.x - self->mPos.x);
            angle = self->mAngle;
            if (angle >= 0x2000 && angle < 0x6000) {
                self->mDirection = 0;
            } else if (angle >= 0x6000 && angle < 0xA000) {
                self->mDirection = 2;
            } else if (angle >= 0xA000 && angle < 0xE000) {
                self->mDirection = 1;
            } else {
                self->mDirection = 3;
            }
        }
        if (self->mDirection != oldDirection) {
            self->unk_0x26C = lbl_80474320[self->unk_0x238][self->mDirection];
            self->unk_0x25C = lbl_80474450[self->unk_0x238][0];
        }
    }
    if (self->unk_0x25C == 0) {
        self->unk_0x25C = self->unk_0x260;
        self->unk_0x264 ^= 1;
    }
}
