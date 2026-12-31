/* Functions from 0x801D7DB4 to 0x801D7E6C, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xC];
    /* 0xB0 */ Vec2f mGlobalPScl;
} JPABaseEmitter;

typedef struct UnkActor_801D7DB4 {
    /* 0x000 */ u8 unk_0x000[0x54];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ Vec2f unk_0x70;
    /* 0x078 */ Vec2f unk_0x78;
    /* 0x080 */ u8 unk_0x080[0x2A8 - 0x80];
    /* 0x2A8 */ JPABaseEmitter* unk_0x2A8;
    /* 0x2AC */ JPABaseEmitter* unk_0x2AC;
} UnkActor_801D7DB4;

extern const f32 lbl_8053F1A4; /* -3.0f */
extern const f32 lbl_8053F1A8; /* 3.0f */
extern const f32 lbl_8053F1AC; /* -6.0f */
extern const f32 lbl_8053F1B0; /* 6.0f */

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void Vec3f_set(Vec3f* vec, const Vec3f* src) {
    vec->x = src->x;
    vec->y = src->y;
    vec->z = src->z;
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* emitter, const Vec3f* scale) {
    Vec3f_set(&emitter->mGlobalScl, scale);
    Vec2f_set(&emitter->mGlobalPScl, scale->x, scale->y);
}

void fn_801D7DB4(UnkActor_801D7DB4* self, f32 scale) {
    f32 min;
    f32 max;

    self->mScale.x = scale;
    self->mScale.y = scale;
    self->mScale.z = scale;

    min = lbl_8053F1A4 * scale;
    max = lbl_8053F1A8 * scale;
    Vec2f_set(&self->unk_0x60, min, min);
    Vec2f_set(&self->unk_0x68, max, max);

    min = lbl_8053F1AC * scale;
    max = lbl_8053F1B0 * scale;
    Vec2f_set(&self->unk_0x70, min, min);
    Vec2f_set(&self->unk_0x78, max, max);

    if (self->unk_0x2A8 != NULL) {
        JPABaseEmitter_setGlobalScale(self->unk_0x2A8, &self->mScale);
    }
    if (self->unk_0x2AC != NULL) {
        JPABaseEmitter_setGlobalScale(self->unk_0x2AC, &self->mScale);
    }
}
