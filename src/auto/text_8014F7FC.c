// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* same object as in text_8014F9FC.c */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x198 - 0x9C];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x250 - 0x19C];
    /* 0x250 */ s32 unk_0x250; /* actor ID, -1 for none */
    /* 0x254 */ s32 unk_0x254; /* player index, -1 for none */
} UnkActor;

extern u8 lbl_8049F9B4[];          /* vtable */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053D1D4;     /* 0.0f */
extern const f32 lbl_8053D1E0;     /* 15.0f */
extern const f32 lbl_8053D1E4;     /* -15.0f */
extern const f32 lbl_8053D1E8;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053D1EC;     /* 3.0f */

void dtor_80084580(void* ptr);                       /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);   /* base class destructor */
f32 fn_80093340(const f32* table, f32 y, f32 x);     /* atan2, in radians */
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
BOOL fn_8022F784(s32 index, s32 arg1, const Vec3f* pos);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053D1E8;
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* pushes the player away from this actor */
static inline void releasePlayer(UnkActor* self) {
    Vec3f velocity;

    velocity.x = velocity.y = velocity.z = lbl_8053D1D4;
    if (self->unk_0x98 == 2) {
        Vec3f_set(&velocity, lbl_8053D1D4, lbl_8053D1E0, lbl_8053D1D4);
    } else {
        Vec3f_set(&velocity, lbl_8053D1D4, lbl_8053D1E4, lbl_8053D1D4);
    }
    if (self->unk_0x254 >= 0) {
        f32 x = self->mPos.x;
        f32 y = self->mPos.y;
        f32 z = self->mPos.z;
        Vec3f* playerPos = fn_8023E724(self->unk_0x254);

        self->mPos.x = playerPos->x;
        self->mPos.y = playerPos->y;
        self->mPos.z = playerPos->z;
        if (fn_801F2618(self, NULL, 0)) {
            s32 angle = atan2Angle(x - self->mPos.x, y - self->mPos.y);

            velocity.x = lbl_8053D1EC * sins(angle);
            velocity.y = lbl_8053D1EC * coss(angle);
        }
        self->mPos.x = x;
        self->mPos.y = y;
        self->mPos.z = z;
        fn_8022F784(self->unk_0x254, self->mId, &velocity);
    }
}

/* same code as fn_8014F76C */
static inline void releaseActor(UnkActor* self) {
    s32 id = self->unk_0x250;

    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            Vec3f vec;

            vec.x = vec.y = vec.z = lbl_8053D1D4;
            vec.z = lbl_8053D1EC;
            Vec3f_copy(&actor->unk_0x03C, &vec);
            self->unk_0x250 = -1;
            fn_801F0E34(self, 0x40008, 0);
        }
    }
}

UnkActor* fn_8014F7FC(UnkActor* self, s16 shouldDelete) {
    if (self != NULL) {
        Vec3f velocity;

        self->vtable = lbl_8049F9B4;
        velocity.x = velocity.y = velocity.z = lbl_8053D1D4;
        if (self->unk_0x98 == 2) {
            Vec3f_set(&velocity, lbl_8053D1D4, lbl_8053D1E0, lbl_8053D1D4);
        } else {
            Vec3f_set(&velocity, lbl_8053D1D4, lbl_8053D1E4, lbl_8053D1D4);
        }
        if (self->unk_0x254 >= 0) {
            f32 x = self->mPos.x;
            f32 y = self->mPos.y;
            f32 z = self->mPos.z;
            Vec3f* playerPos = fn_8023E724(self->unk_0x254);

            self->mPos.x = playerPos->x;
            self->mPos.y = playerPos->y;
            self->mPos.z = playerPos->z;
            if (fn_801F2618(self, NULL, 0)) {
                s32 angle = atan2Angle(x - self->mPos.x, y - self->mPos.y);

                velocity.x = lbl_8053D1EC * sins(angle);
                velocity.y = lbl_8053D1EC * coss(angle);
            }
            self->mPos.x = x;
            self->mPos.y = y;
            self->mPos.z = z;
            fn_8022F784(self->unk_0x254, self->mId, &velocity);
        }
        releaseActor(self);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
