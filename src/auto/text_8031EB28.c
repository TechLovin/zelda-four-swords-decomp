// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
class Actor {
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

    /* 0x004 */ u8 unk_0x004[0x3C - 0x4];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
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
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s16 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
};
#pragma cplusplus reset

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541A20; /* 0.0f */
extern const f32 lbl_80541A24; /* 1.0f */
extern const f32 lbl_80541A38;
extern const f32 lbl_80541A3C;
extern const f32 lbl_80541A40;
extern const f32 lbl_80541A44;
extern const f32 lbl_80541A48;
extern const f32 lbl_80541A4C;
extern const f32 lbl_80541A50;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541A24;
}

#pragma cplusplus on
extern "C" {
void fn_801F3668(Actor* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8031EB28(Actor* self) {
    self->unk_0x258 = self->mParams & 0xF;
    self->unk_0x248 = (self->mParams >> 16) & 0xF;
    self->unk_0x268 = 0;
    self->unk_0x260 = (self->mParams >> 22) & 0x1F;
    self->unk_0x0B0 = 0x2300;
    self->mState = 0;
    self->unk_0x264 = 0;
    self->unk_0x108 = 10000;
    self->unk_0x244 = 0;
    self->unk_0x254 = -1;
    self->unk_0x098 = 0;
    self->unk_0x238 = lbl_80541A24;
    self->unk_0x23C = lbl_80541A20;
    self->unk_0x25C = 0;
    self->unk_0x24C = (s32)(lbl_80541A38 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 60;
    self->unk_0x250 = 0;
    if (self->unk_0x258 == 4 || self->unk_0x258 == 5) {
        self->unk_0x240 = lbl_80541A3C;
    } else {
        self->unk_0x240 = lbl_80541A24;
    }
    if (self->unkVirtual_0x34()) {
        fn_801F3668(self);
        return;
    }
    self->unk_0x234 = lbl_80541A40;
    self->mVelocity.x = lbl_80541A20;
    self->mVelocity.y = lbl_80541A20;
    self->mVelocity.z = lbl_80541A20;
    self->unk_0x080 = lbl_80541A44;
    self->unk_0x084 = lbl_80541A44;
    self->unk_0x088 = lbl_80541A48;
    self->unk_0x08C = lbl_80541A48;
    self->unk_0x060 = lbl_80541A4C;
    self->unk_0x064 = lbl_80541A4C;
    self->unk_0x068 = lbl_80541A50;
    self->unk_0x06C = lbl_80541A50;
    if (lbl_8053AAF8->unk_0x7F == 0) {
        fn_801F3668(self);
    }
}
#pragma cplusplus reset
