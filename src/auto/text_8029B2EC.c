/* Functions from 0x8029B2EC to 0x8029B484, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} Rect;

typedef struct UnkActor_8029B2EC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f unk_0x054;
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Rect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x108 - 0xC0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x1A4 - 0x10C];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ Vec3f unk_0x238;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x250 */ Vec3f unk_0x250;
    /* 0x25C */ s32 unk_0x25C[4];
    /* 0x26C */ s32 unk_0x26C[4];
    /* 0x27C */ s32 unk_0x27C[8];
    /* 0x29C */ s32 unk_0x29C[4];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B5 */ u8 unk_0x2B5;
    /* 0x2B6 */ u8 unk_0x2B6;
    /* 0x2B7 */ u8 unk_0x2B7;
    /* 0x2B8 */ u8 unk_0x2B8;
    /* 0x2B9 */ u8 unk_0x2B9;
    /* 0x2BA */ u8 unk_0x2BA;
    /* 0x2BB */ u8 unk_0x2BB;
    /* 0x2BC */ u8 unk_0x2BC[4];
    /* 0x2C0 */ u8 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x2CC - 0x2C8];
    /* 0x2CC */ s32 unk_0x2CC;
    /* 0x2D0 */ u8 unk_0x2D0[0x2FC - 0x2D0];
    /* 0x2FC */ s32 unk_0x2FC[4];
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310[4];
} UnkActor_8029B2EC;

extern const f32 lbl_80540674; /* 0.0f */
extern const f32 lbl_80540680; /* -48.0f */
extern const f32 lbl_80540684; /* 48.0f */
extern const f32 lbl_80540688; /* 1.0f */

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void Rect_set(Rect* rect, f32 x1, f32 y1, f32 x2, f32 y2) {
    rect->x1 = x1;
    rect->y1 = y1;
    rect->x2 = x2;
    rect->y2 = y2;
}

void fn_8029B2EC(UnkActor_8029B2EC* self) {
    s32 i;

    Rect_set(&self->unk_0x060, lbl_80540680, lbl_80540680, lbl_80540684, lbl_80540684);
    Rect_set(&self->unk_0x080, lbl_80540680, lbl_80540680, lbl_80540684, lbl_80540684);
    self->unk_0x0B8 = 1;
    self->unk_0x0BC = 3;
    self->unk_0x1A4 = 4;
    self->unk_0x108 = 10000;
    Vec3f_set(&self->unk_0x250, lbl_80540674, lbl_80540674, lbl_80540674);
    self->unk_0x2AC = 0;
    self->unk_0x24C = FALSE;
    self->unk_0x248 = 0;
    Vec3f_set(&self->unk_0x054, lbl_80540688, lbl_80540688, lbl_80540688);
    self->unk_0x230 = 0;
    self->unk_0x244 = self->mParams & 3;
    self->unk_0x2B9 = (self->mParams >> 2) & 1;
    self->unk_0x2B5 = FALSE;
    self->unk_0x2B8 = FALSE;
    self->unk_0x2B0 = (self->mParams >> 3) & 3;
    self->unk_0x2B4 = TRUE;
    self->unk_0x2B6 = TRUE;
    self->unk_0x2B7 = TRUE;
    if (self->unk_0x244 == 0) {
        self->unk_0x2B6 = FALSE;
    } else if (self->unk_0x244 == 1) {
        self->unk_0x2B6 = FALSE;
        self->unk_0x2B7 = FALSE;
    }

    for (i = 0; i < 4; i++) {
        self->unk_0x25C[i] = -1;
        self->unk_0x26C[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        self->unk_0x27C[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x29C[i] = 0;
    }

    self->unk_0x2CC = 0;
    self->unk_0x2C0 = FALSE;
    self->unk_0x2BA = FALSE;
    self->unk_0x2BB = FALSE;
    for (i = 0; i < 4; i++) {
        self->unk_0x2BC[i] = FALSE;
    }
    self->unk_0x2C4 = 0;
    self->unk_0x234 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x2FC[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x310[i] = 0;
    }
    self->unk_0x30C = 0;
    self->unk_0x238.x = self->mPos.x;
    self->unk_0x238.y = self->mPos.y;
    self->unk_0x238.z = self->mPos.z;
}
