// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} Vec3fPair;

typedef struct UnkActor_80373EC8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x23C - 0x18];
    /* 0x23C */ s32 unk_0x23C; /* sprite index */
    /* 0x240 */ u8 unk_0x240[0x4];
    /* 0x244 */ f32 mHeight;
} UnkActor_80373EC8;

extern const f32 lbl_80475060[4]; /* 0.0f, 2.0f, 4.0f, 8.0f */
extern const char lbl_804750AC[];
extern const f32 lbl_80542E88; /* 0.0f */
extern const f32 lbl_80542E90;
extern const f32 lbl_80542E94;
extern const f32 lbl_80542E98;
extern const f32 lbl_80542E9C;

void fn_801F06F0(UnkActor_80373EC8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

static inline f32 getRemainder(f32 value, f32 divisor) {
    f32 quotient = (s32)(value / divisor);

    return value - quotient * divisor;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    ((Vec3fPair*)self)->xy = ((Vec3fPair*)self)->xy - ((const Vec3fPair*)other)->xy;
    self->z -= other->z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f temp;

    Vec3f_copy(&temp, a);
    Vec3f_subFrom(&temp, b);
    Vec3f_copy(dst, &temp);
}

void fn_80373EC8(UnkActor_80373EC8* self) {
    Vec3f pos;
    Vec3f drawPos;
    Vec3f offset;
    f32 phase;
    s32 index;

    Vec3f_copy(&pos, &self->mPos);
    phase = self->mHeight - lbl_80542E90 * (s32)(self->mHeight / lbl_80542E90);
    if (phase < lbl_80542E94) {
        index = 0;
    } else if (phase < lbl_80542E98) {
        index = 1;
    } else if (phase < lbl_80542E9C) {
        index = 2;
    } else {
        index = 3;
    }

    self->mPos.y -= self->mHeight;
    self->mPos.y += lbl_80475060[index];
    fn_801F06F0(self, lbl_804750AC, self->unk_0x23C + 0x469, lbl_80542E94, lbl_80542E94, NULL, -1);
    if (index == 0) {
        Vec3f_copy(&self->mPos, &pos);
        return;
    }

    Vec3f_set(&offset, lbl_80542E88, self->mHeight, lbl_80542E88);
    Vec3f_sub(&drawPos, &pos, &offset);
    Vec3f_copy(&self->mPos, &drawPos);
    fn_801F06F0(self, lbl_804750AC, index + 0x469, lbl_80542E94, lbl_80542E94, NULL, -1);
    Vec3f_copy(&self->mPos, &pos);
}
