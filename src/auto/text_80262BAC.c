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

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ Vec3f mPrevPos;
    /* 0x0020 */ u8 unk_0x20[0x2F4 - 0x20];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position of the carried object
    /* 0x0300 */ u8 unk_0x300[0x324 - 0x300];
    /* 0x0324 */ Vec3f unk_0x324; // target position
    /* 0x0330 */ u8 unk_0x330[0x344 - 0x330];
    /* 0x0344 */ Vec3f unk_0x344; // velocity
    /* 0x0350 */ u8 unk_0x350[0x368 - 0x350];
    /* 0x0368 */ Vec3f unk_0x368;
    /* 0x0374 */ u8 unk_0x374[0x3DC - 0x374];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x03F8 */ u8 mFrameTimer;
    /* 0x03F9 */ u8 mFrame;
    /* 0x03FA */ u8 unk_0x3FA[0x43F - 0x3FA];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440;
    /* 0x0441 */ u8 unk_0x441;
    /* 0x0442 */ u8 unk_0x442[0xCE8 - 0x442];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xD6C - 0xCE9];
    /* 0x0D6C */ u32 mActorName; // four-character code, 'NULL' = none
    /* 0x0D70 */ u8 unk_0xD70[0x124D - 0xD70];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

typedef struct UnkStruct_8046B7B0 {
    /* 0x00 */ Vec3f offset;
    /* 0x0C */ u8 unk_0x0C[0x8];
} UnkStruct_8046B7B0; // size 0x14

extern const u8 lbl_8046B790[4][8];
extern const UnkStruct_8046B7B0 lbl_8046B7B0[7];
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */

void fn_8024F0E8(UnkPlayer* player, u32 soundId);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */

static inline u8 isNearZero(f32 value, f32 range) {
    u8 result = FALSE;

    if (-range <= value && value <= range) {
        result = TRUE;
    }
    return result;
}

static inline u8 Vec3f_isNearXY(const Vec3f* a, const Vec3f* b, f32 range) {
    u8 result = FALSE;

    if (isNearZero(a->x - b->x, range) && isNearZero(a->y - b->y, range)) {
        result = TRUE;
    }
    return result;
}

static inline u8 Vec3f_isNear(const Vec3f* a, const Vec3f* b, f32 range) {
    u8 result = FALSE;

    if (Vec3f_isNearXY(a, b, range) && isNearZero(a->z - b->z, range)) {
        result = TRUE;
    }
    return result;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* self) {
    return Vec3f_squared(self) <= 32.0f * lbl_80539D44[0];
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

/* moves *value towards target by at most step, returns the distance there was */
static inline f32 approach(f32* value, f32 target, f32 step) {
    f32 diff = target - *value;

    if (diff >= step) {
        *value += step;
    } else if (diff <= -step) {
        *value -= step;
    } else if (0.0f != diff) {
        *value = target;
    }
    return diff;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

#pragma cplusplus on
static inline f32 approachRef(f32& value, const f32& target, f32 step) {
    f32 goal = target;
    f32 diff = goal - value;

    if (diff >= step) {
        value += step;
    } else if (diff <= -step) {
        value -= step;
    } else if (0.0f != diff) {
        value = goal;
    }
    return diff;
}

extern "C" void fn_80262BAC(UnkPlayer* self) {
    const UnkStruct_8046B7B0* entry;

    if (self->mActorName == 'NIWA' && self->unk_0x441 == 0) {
        f32 diff = approachRef(self->mPos.x, self->unk_0x324.x, 0.5f);

        if (0.0f != diff) {
            self->unk_0x344.z -= 0.25f;
            if (self->unk_0x344.z <= 0.0f) {
                self->unk_0x344.z = 0.0f;
            }
            self->mPos.z += self->unk_0x344.z;
            self->mPos.z += 0.1f * sinShort(4096.0f * diff);
        } else {
            self->unk_0x344.z -= 0.25f;
            if (self->unk_0x344.z <= -4.0f) {
                self->unk_0x344.z = -4.0f;
            }
            self->mPos.z += self->unk_0x344.z;
            if (self->mPos.z <= 0.0f) {
                self->mPos.z = 0.0f;
                if (fn_80251AEC(self, 0x12)) {
                    self->unk_0xCE8 = 0;
                }
            }
        }
        self->unk_0x2F4.x = 0.0f;
        self->unk_0x2F4.y = 0.0f;
        self->unk_0x2F4.z = 18.0f;
        Vec3f_addTo(&self->unk_0x2F4, &self->mPos);
    } else {
        if (self->mPos.z >= 0.0f) {
            Vec3f_addTo(&self->mPos, &self->unk_0x344);
        }
        if (self->unk_0x43F != 0 || self->unk_0x441 != 0) {
            if (self->unk_0x344.z >= -6.0f) {
                self->unk_0x344.z -= 0.17f;
                if (self->unk_0x344.z < -6.0f) {
                    self->unk_0x344.z = -6.0f;
                }
            }
        } else {
            self->unk_0x344.z -= 0.25f;
        }
        if (self->mPos.z <= 0.0f) {
            if ((self->unk_0x43F != 0 || self->unk_0x441 != 0) && self->mPos.y < self->unk_0x324.y) {
                self->mPos.z = 8.0f;
            } else {
                self->mPos.z = 0.0f;
                self->unk_0x124D = 0;
                fn_80251AEC(self, 0x12);
            }
        }

        if (Vec3f_isNear(&self->mPos, &self->mPrevPos, 32.0f * lbl_80539D44[0]) && Vec3f_isZero(&self->unk_0x368)) {
            self->mFrameTimer = 0;
        } else {
            self->mFrameTimer++;
            if (self->mFrameTimer >= 0x18) {
                self->mFrameTimer = 0;
            }
        }
        self->mFrame = lbl_8046B790[self->mDirection][self->mFrameTimer / 3];

        entry = &lbl_8046B7B0[self->mFrame];
        self->unk_0x2F4.x = entry->offset.x;
        self->unk_0x2F4.y = entry->offset.y;
        self->unk_0x2F4.z = entry->offset.z;
        Vec3f_addTo(&self->unk_0x2F4, &self->mPos);

        if (self->unk_0x440 != 0 && self->unk_0x344.z < 0.0f) {
            fn_8024F0E8(self, 0x1000D);
            fn_8024F0E8(self, 0x2003E);
        }
    }

    if (self->unk_0x344.z < -1.0f) {
        self->mFrame = 1;
    } else {
        self->mFrame = 0;
    }
}
