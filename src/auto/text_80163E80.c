// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPosition;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters: bits 0-1 type, bits 2-6 unk_0x270 */
    /* 0x094 */ s16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x108 - 0x96];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x196 - 0x10C];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x230 - 0x197];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x268 - 0x264];
    /* 0x268 */ s32 mType;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ s16 unk_0x290;
    /* 0x294 */ Vec3f unk_0x294;
    /* 0x2A0 */ Vec3f unk_0x2A0;
    /* 0x2AC */ Vec3f unk_0x2AC;
    /* 0x2B8 */ Vec3f mCorners[4];
    /* 0x2E8 */ s32 unk_0x2E8;
    /* 0x2EC */ s32 unk_0x2EC;
    /* 0x2F0 */ s32 unk_0x2F0;
    /* 0x2F4 */ s32 unk_0x2F4;
    /* 0x2F8 */ s32 unk_0x2F8;
    /* 0x2FC */ s32 unk_0x2FC;
} UnkActor;

extern Vec2f lbl_804A0410[4]; /* corner offsets: (+-80, +-40) */
extern s32 lbl_8053AB58;

extern const f32 lbl_8053D6C0; /* 0.0f */
extern const f32 lbl_8053D6C4; /* 1.0f */
extern const f32 lbl_8053D6F8;
extern const f32 lbl_8053D744;
extern const f32 lbl_8053D764;
extern const f32 lbl_8053D768;
extern const f32 lbl_8053D76C;
extern const f32 lbl_8053D770;

void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

static inline void setVec2f(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void copyVec3f(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80163E80(UnkActor* self) {
    s32 i;

    self->unk_0x94 = 0;
    setVec2f(&self->unk_0x60, lbl_8053D764, lbl_8053D764);
    setVec2f(&self->unk_0x68, lbl_8053D768, lbl_8053D768);
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 5;
    self->unk_0x27C = lbl_8053D6C4;
    self->unk_0x280 = lbl_8053D6C4;
    self->unk_0x284 = lbl_8053D744;
    self->unk_0x274 = lbl_8053D6C0;
    self->unk_0x278 = lbl_8053D6F8;
    self->unk_0x254 = 0;
    self->unk_0x2A0.x = self->unk_0x2A0.y = self->unk_0x2A0.z = lbl_8053D6C0;
    copyVec3f(&self->unk_0x294, &self->mPosition);
    copyVec3f(&self->unk_0x2AC, &self->mPosition);
    self->unk_0x260 = 0;
    self->unk_0x288 = lbl_8053D6C0;
    self->unk_0x28C = lbl_8053D6C0;
    lbl_8053AB58 = 0;
    self->unk_0x2E8 = 0;

    for (i = 0; i < 4; i++) {
        copyVec3f(&self->mCorners[i], &self->mPosition);
        self->mCorners[i].x += lbl_804A0410[i].x;
        self->mCorners[i].y += lbl_804A0410[i].y;
    }

    self->unk_0x2EC = -1;
    self->unk_0x2F0 = -1;
    self->unk_0x2F4 = 0;
    self->unk_0x2F8 = 0;
    self->unk_0x2FC = 0;
    self->unk_0x26C = -1;
    self->unk_0x290 = 0;
    self->unk_0x270 = (self->unk_0x90 >> 2) & 0x1F;
    self->unk_0x196 = 1;
    self->mType = self->unk_0x90 & 3;
    self->unk_0x108 = 10000;

    switch (self->mType) {
    case 0:
        fn_802D7440(fn_802D6A9C(), 0);
        self->mState = 0;
        break;
    case 1:
        self->unk_0x290 = 0x8000;
        setVec2f(&self->unk_0x60, lbl_8053D76C, lbl_8053D76C);
        setVec2f(&self->unk_0x68, lbl_8053D770, lbl_8053D770);
        self->unk_0x288 = lbl_8053D6C4;
        self->mState = 12;
        break;
    case 2:
        self->mState = 14;
        break;
    }
}
