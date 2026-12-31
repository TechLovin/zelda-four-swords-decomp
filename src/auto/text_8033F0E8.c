// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual s32 unkVirtual_0x3C();

    /* 0x004 */ u8 pad_0x4[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 pad_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s16 unk_0x25C;
    /* 0x25E */ u8 unk_0x25E;
    /* 0x25F */ u8 unk_0x25F;
    /* 0x260 */ u8 unk_0x260;
    /* 0x261 */ u8 unk_0x261;
    /* 0x262 */ u8 unk_0x262;
};

extern const f32 lbl_80542210; // 0.0f
extern const f32 lbl_8054221C; // 1.0f
extern const f32 lbl_80542240; // -8.4f
extern const f32 lbl_80542244; // 8.4f
extern const f32 lbl_80542248; // -12.0f
extern const f32 lbl_8054224C; // 12.0f
extern const f32 lbl_80542250; // -18.0f
extern const f32 lbl_80542254; // 18.0f

extern "C" void fn_8033F0E8(UnkActor* self) {
    self->unk_0x25E = 0;
    self->unk_0x25F = 0;
    self->unk_0x260 = 0;
    self->unk_0x261 = 0;
    self->unk_0x244 = self->unk_0x90 & 0xF;
    self->unk_0x248 = (self->unk_0x90 >> 4) & 0xF;
    self->unk_0x250 = (self->unk_0x90 >> 8) & 0xF;
    self->unk_0x254 = self->unk_0x250;
    self->unk_0x258 = (self->unk_0x90 >> 12) & 0xFF;
    self->unk_0x24C = 0;
    self->unk_0x25C = 0;
    self->unk_0x262 = 0;
    self->unk_0x234 = self->unk_0x238 = self->unk_0x23C = lbl_80542210;
    self->unk_0x240 = lbl_8054221C;
    self->unk_0x230 = 0;

    if (self->unkVirtual_0x3C() > 0) {
        self->unk_0x230 = 2;
        self->unk_0x240 = lbl_80542210;
    }

    switch (self->unk_0x244) {
        case 0:
            self->unk_0x60 = lbl_80542240;
            self->unk_0x64 = lbl_80542240;
            self->unk_0x68 = lbl_80542244;
            self->unk_0x6C = lbl_80542244;
            break;
        case 1:
            self->unk_0x60 = lbl_80542248;
            self->unk_0x64 = lbl_80542248;
            self->unk_0x68 = lbl_8054224C;
            self->unk_0x6C = lbl_8054224C;
            break;
        case 2:
            self->unk_0x60 = lbl_80542250;
            self->unk_0x64 = lbl_80542250;
            self->unk_0x68 = lbl_80542254;
            self->unk_0x6C = lbl_80542254;
            break;
    }
}
