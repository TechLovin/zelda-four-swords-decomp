// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_805425CC;
extern const f32 lbl_805425D0;
extern const f32 lbl_805425D4;

#pragma cplusplus on
struct UnkVec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ u8 unk_0x24C[4];
    /* 0x250 */ u8 unk_0x250[4];
    /* 0x254 */ UnkVec unk_0x254[4];
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8034EAB4(UnkActor* self) {
    s32 i;

    self->unk_0x080 = lbl_805425D0;
    self->unk_0x084 = lbl_805425D0;
    self->unk_0x088 = lbl_805425D4;
    self->unk_0x08C = lbl_805425D4;
    self->unk_0x060 = lbl_805425D0;
    self->unk_0x064 = lbl_805425D0;
    self->unk_0x068 = lbl_805425D4;
    self->unk_0x06C = lbl_805425D4;
    self->unk_0x238 = 0;
    self->unk_0x23C = self->unk_0x238;
    self->unk_0x244 = 0;
    self->unk_0x240 = 0;
    self->unk_0x234 = self->unk_0x090 & 0xF;
    for (i = 0; i < 4; i++) {
        self->unk_0x24C[i] = 0;
        self->unk_0x250[i] = 0;
        self->unk_0x254[i].x = self->unk_0x254[i].y = self->unk_0x254[i].z = lbl_805425CC;
    }
    self->unk_0x230 = 0;
    if (self->unk_0x234 == 1 && self->unkVirtual_0x34() == 1) {
        self->unk_0x238 = 2;
        self->unk_0x230 = 4;
    }
}
#pragma cplusplus reset
