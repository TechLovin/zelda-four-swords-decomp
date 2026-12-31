// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 unk_0x236;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x274 - 0x250];
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053C1A8; /* 1.0f */
extern const f32 lbl_8053C1C4; /* -10.0f */
extern const f32 lbl_8053C1C8;
extern const f32 lbl_8053C1CC;

s32 fn_80138A30(UnkStruct_8053AAF8* self);
void fn_80102D34(UnkActor* self);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053C1A8;
}

static inline void setState(UnkActor* self, s32 state) {
    self->unk_0x230 = state;
    self->unk_0x244 = 0;
}

void fn_80102D34(UnkActor* self) {
    self->unk_0x060 = lbl_8053C1C4;
    self->unk_0x064 = lbl_8053C1C4;
    self->unk_0x068 = lbl_8053C1C8;
    self->unk_0x06C = lbl_8053C1C8;
    self->unk_0x235 = 1;
    self->unk_0x238 = 0;
    self->unk_0x234 = 0;
    self->unk_0x23C = -1;
    self->unk_0x236 = fn_80138A30(lbl_8053AAF8);
    self->unk_0x24C = (s32)(lbl_8053C1CC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 0x10;
    if (self->unk_0x24C == 0x14) {
        self->unk_0x24C = 0x13;
    }
    self->unk_0x274 = 0;
    self->unk_0x278 = 0;
    self->unk_0x27C = 0;
    self->unk_0x280 = 0;

    if (self->unkVirtual_0x34()) {
        setState(self, 7);
    } else {
        setState(self, 0);
    }
}
