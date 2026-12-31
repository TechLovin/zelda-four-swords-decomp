// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on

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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x10 - 0x4];
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x014[0x3C - 0x14];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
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
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268; /* type, from the parameters */
    /* 0x26C */ u8 unk_0x26C[0x28C - 0x26C];
    /* 0x28C */ u8 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29C */ f32 unk_0x29C;
    /* 0x2A0 */ f32 unk_0x2A0;
    /* 0x2A4 */ f32 unk_0x2A4;
    /* 0x2A8 */ f32 unk_0x2A8;
};

extern "C" {
extern s32 lbl_804C6330[]; /* indexed by fn_8022F340(player) */
extern u8 lbl_8053ABB8[4];
extern const f32 lbl_8053E460; /* 1.0f */
extern const f32 lbl_8053E464; /* 0.0f */
extern const f32 lbl_8053E47C;
extern const f32 lbl_8053E4B4;
extern const f32 lbl_8053E4E0;
extern const f32 lbl_8053E4E4;
extern const f32 lbl_8053E4E8;

void fn_801A033C(UnkActor* self);
}

void fn_801A033C(UnkActor* self) {
    self->unk_0x60 = lbl_8053E4E0;
    self->unk_0x64 = lbl_8053E4E0;
    self->unk_0x68 = lbl_8053E4B4;
    self->unk_0x6C = lbl_8053E4B4;
    self->unk_0x80 = lbl_8053E4E0;
    self->unk_0x84 = lbl_8053E4E0;
    self->unk_0x88 = lbl_8053E4B4;
    self->unk_0x8C = lbl_8053E4B4;
    self->unk_0x70 = lbl_8053E4E4;
    self->unk_0x74 = lbl_8053E4E4;
    self->unk_0x78 = lbl_8053E47C;
    self->unk_0x7C = lbl_8053E47C;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->mDirection = 2;
    self->unk_0x264 = 0;
    self->unk_0x290 = lbl_8053E460;
    self->unk_0x294 = lbl_8053E464;
    self->unk_0x298 = lbl_8053E4E8;
    self->unk_0x28C = 0;
    self->unk_0x2A0 = self->unk_0x2A4 = self->unk_0x2A8 = lbl_8053E464;
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_8053E464;
    self->unk_0x29C = self->unk_0x10;
    self->unk_0x268 = self->mParams & 0xF;

    switch (self->unk_0x268) {
        case 0:
            for (s32 i = 0; i < 4; i++) {
                lbl_8053ABB8[i] = 0;
                lbl_804C6330[i] = 0;
            }
            self->unk_0xB0 = 0x0A040004;
            if (self->unkVirtual_0x34()) {
                self->mState = 6;
            } else {
                self->mState = 0;
            }
            break;
        case 1:
        case 2:
            self->mState = 9;
            break;
        case 3:
            self->unk_0x108 = 10000;
            self->unk_0xB0 = 15;
            self->mState = 14;
            break;
        case 4:
            self->mState = 11;
            break;
    }
}
