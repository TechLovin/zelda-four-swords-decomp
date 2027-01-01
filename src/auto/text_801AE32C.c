// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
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
    /* 0x098 */ s32 unk_0x098; /* direction */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x108 - 0xBC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234; /* type */
    /* 0x238 */ s32 unk_0x238; /* countdown to the next frame */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C; /* frame */
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; /* sprite index */
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260; /* actor id, or -1 */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ Vec3f unk_0x268;
    /* 0x274 */ Vec3f unk_0x274;
    /* 0x280 */ Vec3f unk_0x280;
    /* 0x28C */ s32 unk_0x28C; /* first sprite index of the animation */
    /* 0x290 */ s32 unk_0x290; /* animation */
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ u8 unk_0x298; /* animation finished */
    /* 0x29C */ void* unk_0x29C[2];
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8053ABE0; /* number of type 2 actors */
extern void* lbl_8053AF80;
extern const f32 lbl_8053E7D0; /* 1.0f */
extern const f32 lbl_8053E7D8;
extern const f32 lbl_8053E828;
extern const f32 lbl_8053E82C;
extern const f32 lbl_8053E830;

void fn_801AE5AC(UnkActor* self);
void fn_80458F9C(void* self, u32 fadeCount);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E7D0;
}

static inline void UnkActor_setAnimation(UnkActor* self, s32 animation) {
    if (self->unk_0x290 != animation) {
        self->unk_0x290 = animation;
        self->unk_0x298 = FALSE;
        self->unk_0x238 = 0;
        self->unk_0x24C = 0;
        switch (self->unk_0x290) {
        case 0:
            self->unk_0x28C = 0;
            break;
        case 1:
            self->unk_0x28C = 12;
            self->unk_0x258 = self->unk_0x28C;
            break;
        case 2:
            self->unk_0x28C = 24;
            break;
        case 3:
            self->unk_0x28C = 32;
            break;
        case 4:
            self->unk_0x28C = 36;
            break;
        }
    }
}

void fn_801AE32C(UnkActor* self) {
    self->unk_0x060 = lbl_8053E828;
    self->unk_0x064 = lbl_8053E828;
    self->unk_0x068 = lbl_8053E82C;
    self->unk_0x06C = lbl_8053E82C;
    self->unk_0x080 = lbl_8053E828;
    self->unk_0x084 = lbl_8053E828;
    self->unk_0x088 = lbl_8053E82C;
    self->unk_0x08C = lbl_8053E82C;
    self->unk_0x234 = self->mParams & 0xF;
    self->unk_0x294 = (self->mParams >> 4) & 0xF;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x29C[0] = NULL;
    self->unk_0x29C[1] = NULL;
    self->unk_0x274.x = lbl_8053E7D0;
    self->unk_0x274.y = lbl_8053E7D0;
    self->unk_0x274.z = lbl_8053E7D0;
    self->unk_0x280.x = lbl_8053E7D0;
    self->unk_0x280.y = lbl_8053E7D0;
    self->unk_0x280.z = lbl_8053E7D0;
    self->unk_0x264 = -1;
    self->unk_0x28C = 0;
    self->unk_0x290 = -1;
    self->unk_0x260 = -1;
    self->unk_0x298 = FALSE;
    self->unk_0x098 = lbl_8053E830 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x098 &= 3;
    UnkActor_setAnimation(self, 0);
    fn_801AE5AC(self);
    self->unk_0x268.x = self->unk_0x268.y = self->unk_0x268.z = lbl_8053E7D8;
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053E7D8;
    self->unk_0x108 = 10000;
    self->unk_0x25C = 3;
    if (self->unk_0x234 == 0 || self->unk_0x234 == 2) {
        self->unk_0x0B8 = 1;
        self->unk_0x0B0 = 0xA040004;
    }
    switch (self->unk_0x234) {
    case 0:
        self->unk_0x230 = 1;
        break;
    case 1:
        self->unk_0x230 = 12;
        break;
    case 2:
        if (lbl_8053ABE0 == 0) {
            fn_80458F9C(lbl_8053AF80, 60);
            self->unk_0x230 = 0;
            lbl_8053ABE0++;
        } else {
            self->unk_0x230 = 1;
        }
        break;
    }
}
