// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkColor_802B5284 {
    /* 0x0 */ s32 r;
    /* 0x4 */ s32 g;
    /* 0x8 */ s32 b;
    /* 0xC */ s32 a;
} UnkColor_802B5284; // size 0x10

typedef struct UnkActor_802B5284 {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x2E0 - 0x244];
    /* 0x2E0 */ UnkColor_802B5284 unk_0x2E0; // current color
    /* 0x2F0 */ UnkColor_802B5284 unk_0x2F0; // target color
    /* 0x300 */ UnkColor_802B5284 unk_0x300;
    /* 0x310 */ s32 unk_0x310; // current value for fn_80128C58
    /* 0x314 */ s32 unk_0x314; // target value
    /* 0x318 */ UnkColor_802B5284 unk_0x318; // color step
} UnkActor_802B5284;

void fn_80128C58(u8 arg0);
void fn_8013A884(const GXColor* color);

static inline u32 packColor(s32 r, s32 g, s32 b, s32 a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}

void fn_802B3838(UnkActor_802B5284* self) {
    GXColor color;

    self->unk_0x310 -= 4;
    if (self->unk_0x2E0.r > self->unk_0x2F0.r) {
        self->unk_0x2E0.r += self->unk_0x318.r;
    } else {
        self->unk_0x2E0.r = self->unk_0x2F0.r;
    }
    if (self->unk_0x2E0.g > self->unk_0x2F0.g) {
        self->unk_0x2E0.g += self->unk_0x318.g;
    } else {
        self->unk_0x2E0.g = self->unk_0x2F0.g;
    }
    if (self->unk_0x2E0.b > self->unk_0x2F0.b) {
        self->unk_0x2E0.b += self->unk_0x318.b;
    } else {
        self->unk_0x2E0.b = self->unk_0x2F0.b;
    }
    if (self->unk_0x310 <= self->unk_0x314) {
        self->unk_0x310 = self->unk_0x314;
        self->unk_0x2E0.r = self->unk_0x2F0.r;
        self->unk_0x2E0.g = self->unk_0x2F0.g;
        self->unk_0x2E0.b = self->unk_0x2F0.b;
        self->unk_0x240 = 9;
    }
    fn_80128C58(self->unk_0x310);
    *(u32*)&color = packColor(self->unk_0x2E0.r, self->unk_0x2E0.g, self->unk_0x2E0.b, self->unk_0x2E0.a);
    fn_8013A884(&color);
}
