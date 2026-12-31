// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkStruct_8053AAF8;

class UnkActor_80101F20 {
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

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ f32 posX;
    /* 0x010 */ f32 posY;
    /* 0x014 */ f32 posZ;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 params; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248;
    /* 0x24C */ f32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[4];
    /* 0x260 */ s16 unk_0x260[4];
    /* 0x268 */ s16 unk_0x268[4];
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053C190;
extern const f32 lbl_8053C194;
extern const f32 lbl_8053C198;
extern const f32 lbl_8053C19C;
extern const f32 lbl_8053C1A0;

void fn_80100A90(UnkActor_80101F20* self);
s32 fn_80138A30(UnkStruct_8053AAF8* self);
void fn_80101F20(UnkActor_80101F20* self);
}

void fn_80101F20(UnkActor_80101F20* self) {
    if (self->params & 0x10000) {
        fn_80100A90(self);
        return;
    }

    self->unk_0x060 = lbl_8053C194;
    self->unk_0x064 = lbl_8053C194;
    self->unk_0x068 = lbl_8053C198;
    self->unk_0x06C = lbl_8053C198;
    self->unk_0x247 = 1;
    self->unk_0x246 = 0;
    self->unk_0x245 = 0;
    self->unk_0x238 = -1;
    self->posX += lbl_8053C19C;
    self->posY += lbl_8053C1A0;
    self->unk_0x24C = self->posX;
    self->unk_0x250 = self->posY;
    self->unk_0x254 = self->posZ;
    self->unk_0x258 = lbl_8053C190;

    for (int i = 0; i < 4; i++) {
        self->unk_0x25C[i] = 0;
        self->unk_0x260[i] = 0;
        self->unk_0x268[i] = 0;
    }

    self->unk_0x244 = fn_80138A30(lbl_8053AAF8);
    self->unk_0x248 = (self->params >> 22) & 0x1F;

    if (self->unkVirtual_0x34()) {
        self->unk_0x230 = 9;
        self->unk_0x234 = 0;
    } else {
        self->unk_0x230 = 0;
        self->unk_0x234 = 0;
    }
}
