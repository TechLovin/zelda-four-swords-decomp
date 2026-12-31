// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor_803435F8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x118 - 0x10C];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x230 - 0x11C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 mType;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260;
    /* 0x261 */ u8 unk_0x261;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
} UnkActor_803435F8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805422EC;
extern const f32 lbl_805422F8;
extern const f32 lbl_80542310;
extern const f32 lbl_80542314;
extern const f32 lbl_80542348;

void fn_8034335C(UnkActor_803435F8* self, s32 layer, Vec3f* pos);

void fn_803435F8(UnkActor_803435F8* self) {
    self->unk_0x244 = self->mParams & 0xFFF;
    self->unk_0x118 = 0x80;
    self->unk_0x230 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x234 = 0;
    self->unk_0x260 = 0;
    self->unk_0x238 = 0;
    self->unk_0x248 = (self->mParams >> 12) & 3;
    self->mType = (self->mParams >> 16) & 0xF;
    self->unk_0x261 = 0;
    self->unk_0x250 = 0x100000D;
    self->unk_0x108 = 10000;
    self->unk_0x080.left = lbl_80542310;
    self->unk_0x080.top = lbl_80542310;
    self->unk_0x080.right = lbl_80542314;
    self->unk_0x080.bottom = lbl_80542314;
    self->unk_0x060.left = lbl_80542310;
    self->unk_0x060.top = lbl_80542310;
    self->unk_0x060.right = lbl_80542314;
    self->unk_0x060.bottom = lbl_80542314;
    self->unk_0x070.left = lbl_80542310;
    self->unk_0x070.top = lbl_80542310;
    self->unk_0x070.right = lbl_80542314;
    self->unk_0x070.bottom = lbl_80542314;
    self->unk_0x254 = lbl_805422F8;
    self->unk_0x258 = lbl_805422F8;
    self->unk_0x25C = lbl_805422F8;

    switch (self->mType) {
        case 0:
            self->unk_0x080.left = lbl_805422EC;
            self->unk_0x080.top = lbl_805422EC;
            self->unk_0x080.right = lbl_805422EC;
            self->unk_0x080.bottom = lbl_805422EC;
            self->unk_0x060.left = lbl_805422EC;
            self->unk_0x060.top = lbl_805422EC;
            self->unk_0x060.right = lbl_805422EC;
            self->unk_0x060.bottom = lbl_805422EC;
            self->unk_0x070.left = lbl_805422EC;
            self->unk_0x070.top = lbl_805422EC;
            self->unk_0x070.right = lbl_805422EC;
            self->unk_0x070.bottom = lbl_805422EC;
            self->unk_0x254 = self->unk_0x258 = self->unk_0x25C = lbl_805422EC;
            break;
        case 1:
            self->mPos.z = lbl_80542348;
            self->unk_0x230 = 2;
            if (lbl_8053AAF8->unk_0x7F == 1) {
                self->unk_0x261 = 1;
            }
            break;
        case 2:
            self->unk_0x230 = 3;
            if (lbl_8053AAF8->unk_0x7F == 1) {
                self->unk_0x261 = 1;
            }
            break;
        case 3:
            fn_8034335C(self, self->mLayer, &self->mPos);
            self->unk_0x230 = 7;
            self->unk_0x234 = 3;
            break;
    }

    self->unk_0x264 = 0;
    self->unk_0x268 = 0;
}
