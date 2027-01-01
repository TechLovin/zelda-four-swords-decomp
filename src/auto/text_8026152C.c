/* Functions from 0x8026152C to 0x80261750, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0xD84];
    /* 0x0D84 */ s32 unk_0xD84;
    /* 0x0D88 */ u8 unk_0xD88[0x494];
    /* 0x121C */ u8 unk_0x121C;
} UnkPlayer;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8026152C {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ Vec3f mPrevPos;
    /* 0x020 */ u8 unk_0x020[0x2F4 - 0x20];
    /* 0x2F4 */ Vec3f unk_0x2F4;
    /* 0x300 */ u8 unk_0x300[0x368 - 0x300];
    /* 0x368 */ Vec3f unk_0x368;
    /* 0x374 */ u8 unk_0x374[0x3DC - 0x374];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x3F8 */ u8 mFrameTimer;
    /* 0x3F9 */ u8 mFrame;
} UnkStruct_8026152C;

typedef struct UnkStruct_8046B7B0 {
    /* 0x00 */ Vec3f offset;
    /* 0x0C */ u8 unk_0x0C[0x8];
} UnkStruct_8046B7B0; // size 0x14

extern const u8 lbl_8046B790[4][8];
extern const UnkStruct_8046B7B0 lbl_8046B7B0[7];
extern const f32 lbl_8054017C; // 32.0f
extern s32 lbl_80539D44[];     // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)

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

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* v) {
    return Vec3f_lengthSq(v) <= lbl_8054017C * FLT_EPSILON;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

void fn_8026152C(UnkStruct_8026152C* self, u8 isSlow) {
    const UnkStruct_8046B7B0* entry;

    if (Vec3f_isNear(&self->mPos, &self->mPrevPos, lbl_8054017C * FLT_EPSILON) && Vec3f_isZero(&self->unk_0x368)) {
        self->mFrameTimer = 0;
    } else {
        self->mFrameTimer++;
        if (isSlow) {
            if (self->mFrameTimer >= 0x30) {
                self->mFrameTimer = 0;
            }
        } else {
            if (self->mFrameTimer >= 0x18) {
                self->mFrameTimer = 0;
            }
        }
    }

    if (isSlow) {
        self->mFrame = lbl_8046B790[self->unk_0x3DC][self->mFrameTimer / 6];
    } else {
        self->mFrame = lbl_8046B790[self->unk_0x3DC][self->mFrameTimer / 3];
    }

    entry = &lbl_8046B7B0[self->mFrame];
    self->unk_0x2F4.x = entry->offset.x;
    self->unk_0x2F4.y = entry->offset.y;
    self->unk_0x2F4.z = entry->offset.z;
    Vec3f_add(&self->unk_0x2F4, &self->mPos);
}

void fn_8026173C(UnkPlayer* player) {
    player->unk_0x121C = 0;
    player->unk_0xD84 = 0x14;
}
