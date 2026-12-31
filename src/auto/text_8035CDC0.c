// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkStruct_8035CDC0 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x25C - 0x18];
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s16 mAngle;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ s16 unk_0x270;
} UnkStruct_8035CDC0;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const f32 lbl_80542938;
extern const f32 lbl_8054293C;

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

#pragma pack(push, 4)
typedef struct PSVec3f {
    __vec2x32float__ xy;
    f32 z;
} PSVec3f;
#pragma pack(pop)

void fn_8035CDC0(Vec3f* out, UnkStruct_8035CDC0* self) {
    Vec3f pos;
    Vec3f temp;
    s16 prevAngle = self->mAngle;

    self->mAngle += 0x400;
    temp.x = self->unk_0x264 - lbl_8054293C + lbl_80542938 * cosShort(self->mAngle);
    temp.y = self->unk_0x268 + self->unk_0x25C - lbl_80542938 + lbl_80542938 * sinShort(self->mAngle);
    temp.z = self->mPos.z;
    Vec3f_copy(&pos, &temp);

    if (self->mAngle >= 0x4000 && prevAngle < 0x4000) {
        if (self->unk_0x270 < 0) {
            self->unk_0x270 = -0x4000;
        } else {
            self->unk_0x270 = -0x8000;
        }
    }
    Vec3f_copy(out, &pos);
}
