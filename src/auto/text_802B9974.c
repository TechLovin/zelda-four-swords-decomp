// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

class UnkActor {
public:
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; // mParams bits 0-3
    /* 0x238 */ s32 unk_0x238; // mParams bits 4-19
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D; // mParams bit 20
};

struct UnkScene {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
};

extern "C" {
extern const f32 lbl_80540AF0;
extern const f32 lbl_80540B10;
extern const f32 lbl_80540B40;

void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802B9974(UnkActor* self) {
    self->unk_0x60 = lbl_80540B40;
    self->unk_0x64 = lbl_80540B40;
    self->unk_0x68 = lbl_80540B10;
    self->unk_0x6C = lbl_80540B10;
    self->unk_0x234 = self->mParams & 0xF;
    self->unk_0x238 = (self->mParams >> 4) & 0xFFFF;
    self->unk_0x24D = (self->mParams >> 20) & 1;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = lbl_80540AF0;
    self->unk_0x248 = lbl_80540AF0;
    self->unk_0x24C = 0;
    self->unk_0x230 = 0;

    if (self->unkVirtual_0x34()) {
        if (self->unk_0x234 > 0 && fn_802D6A9C()->unk_0x4 == 2 && fn_802D6A9C()->unk_0x8 == 1) {
            s32 id = 0x388;

            if (self->unk_0x234 != 5) {
                id = 0x389;
            }
            fn_801F9484(fn_801F856C(), 'JIJI', self->mLayer, &self->mPos, (id - 0x12B) | 0x110000, -1, -1);
        }
        self->unk_0x11C = 0;
    }
}
#pragma cplusplus reset
