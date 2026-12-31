// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_80339374 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x108 - 0x96];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248[4];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[4];
    /* 0x260 */ u8 unk_0x260[4];
    /* 0x264 */ UnkEffect* mEffect1;
    /* 0x268 */ UnkEffect* mEffect2;
    /* 0x26C */ s32 unk_0x26C[4];
} UnkActor_80339374;

extern const f32 lbl_805420AC; /* 16.0f */
extern const f32 lbl_805420BC;
extern const f32 lbl_805420C8;
extern const f32 lbl_805420D8;
extern const f32 lbl_805420DC;
extern const f32 lbl_805420E0;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_80339374(UnkActor_80339374* self) {
    s32 i;

    self->unk_0x094 = self->mParams & 0xF;
    self->unk_0x108 = 10000;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x238 = (self->mParams >> 4) & 0xF;
    self->unk_0x23C = (self->mParams >> 8) & 0xF;
    self->unk_0x258 = lbl_805420C8;
    self->mEffect1 = NULL;
    self->mEffect2 = NULL;

    for (i = 0; i < 4; i++) {
        self->unk_0x25C[i] = 0;
        self->unk_0x26C[i] = 0;
        self->unk_0x248[i] = 0;
        self->unk_0x260[i] = 0;
    }

    if (self->mEffect1 == NULL) {
        Vec3f pos;

        setVec3f(&pos, self->mPos.x, lbl_805420AC + self->mPos.y, self->mPos.z);
        self->mEffect1 = fn_8013CC50(self->mLayer, &pos, 0x4E0, 1, 2, NULL, NULL, 1, lbl_805420BC);
    }
    if (self->mEffect2 == NULL) {
        Vec3f pos;

        setVec3f(&pos, self->mPos.x, lbl_805420AC + self->mPos.y, self->mPos.z);
        self->mEffect2 = fn_8013CC50(self->mLayer, &pos, 0x4E1, 1, 2, NULL, NULL, 1, lbl_805420BC);
    }

    UnkRect_set(&self->unk_0x060, lbl_805420D8, lbl_805420D8, lbl_805420DC, lbl_805420E0);
}
