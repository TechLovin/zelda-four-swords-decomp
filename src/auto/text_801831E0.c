// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef union {
    GXColor color;
    u32 value;
} UnkColor;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131F2];
    /* 0x131F2 */ u8 unk_0x131F2;
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x101];
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196[0x9A];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ UnkColor unk_0x234;
    /* 0x238 */ u8 unk_0x238;
    /* 0x239 */ u8 unk_0x239;
    /* 0x23A */ u8 unk_0x23A;
    /* 0x23C */ s32 unk_0x23C[3];
    /* 0x248 */ s32 unk_0x248[3];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s16 unk_0x264;
    /* 0x268 */ Vec3f unk_0x268;
    /* 0x274 */ s32 unk_0x274;
} UnkActor;

extern const f32 lbl_8053DECC; /* 0.0f */
extern const f32 lbl_8053DED8;
extern const f32 lbl_8053DEDC;

void fn_8018330C(GXColor* color);
UnkScene* fn_802D6A9C(void);

void fn_801831E0(UnkActor* self) {
    GXColor color;

    self->unk_0x060.left = lbl_8053DED8;
    self->unk_0x060.top = lbl_8053DED8;
    self->unk_0x060.right = lbl_8053DEDC;
    self->unk_0x060.bottom = lbl_8053DEDC;
    self->unk_0x080.left = lbl_8053DED8;
    self->unk_0x080.top = lbl_8053DED8;
    self->unk_0x080.right = lbl_8053DEDC;
    self->unk_0x080.bottom = lbl_8053DEDC;
    self->unk_0x248[0] = 0;
    self->unk_0x248[1] = 0;
    self->unk_0x248[2] = 0;
    self->unk_0x23C[0] = 0;
    self->unk_0x23C[1] = 0;
    self->unk_0x23C[2] = 0;
    self->unk_0x25C = self->unk_0x090 & 1;
    self->unk_0x260 = (self->unk_0x090 >> 8) & 1;
    self->unk_0x254 = 0;
    self->unk_0x238 = 0;
    self->unk_0x239 = 0;
    self->unk_0x23A = 0;
    if (fn_802D6A9C()->unk_0x131F2 == 1) {
        fn_8018330C(&color);
        self->unk_0x234.color.r = color.r;
        self->unk_0x234.color.g = color.g;
        self->unk_0x234.color.b = color.b;
        self->unk_0x234.color.a = color.a;
        self->unk_0x238 = self->unk_0x234.value >> 24;
        self->unk_0x239 = self->unk_0x234.value >> 16;
        self->unk_0x23A = self->unk_0x234.value >> 8;
    }
    self->unk_0x268.x = self->unk_0x268.y = self->unk_0x268.z = lbl_8053DECC;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053DECC;
    self->unk_0x258 = 0;
    self->unk_0x264 = 0;
    self->unk_0x195 = 1;
    self->unk_0x274 = 0;
    self->unk_0x230 = 0;
}
