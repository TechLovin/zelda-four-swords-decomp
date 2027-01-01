// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same object as in text_801E1E08.c */
typedef struct UnkActor_8021FDB8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x280 - 0x9C];
    /* 0x280 */ s32 unk_0x280; /* animation frame */
    /* 0x284 */ u8 unk_0x284[0x2BC - 0x284];
    /* 0x2BC */ s32 mActorId; /* the actor held by this one */
} UnkActor_8021FDB8;

u8 fn_801E1D9C(UnkActor_8021FDB8* self);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline UnkActor_8021FDB8* getActor(s32 id) {
    if (id < 0) {
        return NULL;
    }
    return fn_801F666C(fn_801F856C(), id);
}

void fn_8021FDB8(UnkActor_8021FDB8* self) {
    s32 id = self->mActorId;
    UnkActor_8021FDB8* actor;
    Vec3f pos;
    f32 offsetZ;

    if (id >= 0) {
        actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL) {
            offsetZ = 0.0f;
            switch (self->unk_0x280) {
                case 0:
                case 3:
                case 6:
                    offsetZ = 1.0f;
                    break;
                case 2:
                case 5:
                    offsetZ = -1.0f;
                    break;
                case 1:
                case 4:
                    break;
            }
            Vec3f_set(&pos, self->mPos.x, self->mPos.y, self->mPos.z + offsetZ);
            switch ((u8)actor->unk_0x90) {
                case 0:
                case 1:
                    pos.z -= 3.0f;
                    if (!fn_801E1D9C(self)) {
                        switch (self->unk_0x98) {
                            case 0:
                                pos.x += 3.0f;
                                break;
                            case 1:
                                pos.x -= 3.0f;
                                break;
                        }
                    }
                    break;
                case 2:
                case 3:
                    pos.z -= 5.0f;
                    if (!fn_801E1D9C(self)) {
                        switch (self->unk_0x98) {
                            case 0:
                                pos.x += 3.0f;
                                break;
                            case 1:
                                pos.x -= 3.0f;
                                break;
                        }
                    }
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    pos.z -= 13.0f;
                    if (!fn_801E1D9C(self)) {
                        switch (self->unk_0x98) {
                            case 0:
                                pos.x += 3.0f;
                                break;
                            case 1:
                                pos.x -= 3.0f;
                                break;
                        }
                    }
                    break;
            }
            Vec3f_copy(&actor->mPos, &pos);
        }
    }
}
