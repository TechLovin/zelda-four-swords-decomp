// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkStruct_8053AAF8;

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct UnkActor {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240; /* which player counts it is enabled for */
    /* 0x244 */ u8 unk_0x244;
    /* 0x248 */ u32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;
extern const f32 lbl_80542F28; /* 8.0f */
extern const f32 lbl_80542F2C; /* 0.0f */
extern const f32 lbl_80542F30; /* -8.5f */
extern const f32 lbl_80542F34; /* 8.5f */
extern const f32 lbl_80542F38; /* -8.0f */

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
void fn_802A3884(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 tile);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 tile);
void* fn_802D6A9C(void);
u8 fn_802D7888(void* self, s32 index);
void fn_80375F3C(UnkActor* self);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_80375F3C(UnkActor* self) {
    u8 playerCount;
    BOOL enabled;

    self->mPos.x += lbl_80542F28;
    self->mPos.y += lbl_80542F28;
    Vec3f_set(&self->mVelocity, lbl_80542F2C, lbl_80542F2C, lbl_80542F2C);
    UnkBox_set(&self->unk_0x060, lbl_80542F30, lbl_80542F30, lbl_80542F34, lbl_80542F34);
    UnkBox_set(&self->unk_0x080, lbl_80542F38, lbl_80542F38, lbl_80542F28, lbl_80542F28);
    self->unk_0x250 = -1;
    self->unk_0x24C = self->mParams & 0xFFF;
    self->unk_0x23C = (self->mParams >> 12) & 7;
    self->unk_0x248 = self->mParams >> 27;
    self->unk_0x240 = (self->mParams >> 25) & 3;
    self->unk_0x238 = 0;
    self->unkVirtual_0x30(0xFF, 0);
    self->unk_0x244 = 0;
    self->unk_0x234 = 0;
    self->unk_0x230 = 0;

    playerCount = fn_80138A30(lbl_8053AAF8);
    enabled = FALSE;
    if (self->unk_0x240 == 0) {
        enabled = TRUE;
    } else if (self->unk_0x240 == 1) {
        if (playerCount != 2) {
            enabled = TRUE;
        }
    } else if (self->unk_0x240 == 2) {
        if (!(playerCount == 2 || playerCount == 3)) {
            enabled = TRUE;
        }
    } else if (self->unk_0x240 == 3) {
        enabled = TRUE;
    }

    if (enabled == TRUE) {
        if (self->unk_0x23C >= 3 && fn_802D7888(fn_802D6A9C(), self->unk_0x248) == 1) {
            fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0x35);
            self->unkVirtual_0x30(0xFF, 1);
            if (self->unk_0x23C == 4) {
                self->unk_0x234 = 2;
            } else {
                self->unk_0x244 = 1;
            }
        } else {
            fn_802A3884(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0xAC);
        }
    } else {
        fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0x35);
        self->unkVirtual_0x30(0xFF, 1);
        self->unk_0x234 = 2;
        self->unk_0x244 = 1;
    }
}
