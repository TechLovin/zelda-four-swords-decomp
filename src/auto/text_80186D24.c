// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ UnkVec3 mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x118 - 0xB4];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x230 - 0x11C];
    /* 0x230 */ s32 unk_0x230;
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
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ u16 unk_0x270;
    /* 0x272 */ u16 mAngle;
    /* 0x274 */ u16 unk_0x274[10];
    /* 0x288 */ UnkVec3 unk_0x288;
    /* 0x294 */ UnkVec3 unk_0x294[10];
    /* 0x30C */ UnkVec3 unk_0x30C[10];
    /* 0x384 */ UnkVec3 unk_0x384;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053DF40; /* 1.0f */
extern const f32 lbl_8053DF44; /* 0.0f */
extern const f32 lbl_8053DF54;
extern const f32 lbl_8053DF60;
extern const f32 lbl_8053DFD0;
extern const f32 lbl_8053DFD4;
extern const f32 lbl_8053DFD8;

u16 fn_801F6874(s32 direction); /* direction to angle */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DF40;
}

void fn_80186D24(UnkActor* self) {
    s32 i;
    s32 offset;

    self->unk_0x060 = lbl_8053DFD0;
    self->unk_0x064 = lbl_8053DFD0;
    self->unk_0x068 = lbl_8053DF60;
    self->unk_0x06C = lbl_8053DF60;
    self->unk_0x080 = lbl_8053DFD0;
    self->unk_0x084 = lbl_8053DFD0;
    self->unk_0x088 = lbl_8053DF60;
    self->unk_0x08C = lbl_8053DF60;
    self->unk_0x070 = lbl_8053DFD4;
    self->unk_0x074 = lbl_8053DFD4;
    self->unk_0x078 = lbl_8053DF54;
    self->unk_0x07C = lbl_8053DF54;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->mDirection = lbl_8053DFD8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->mAngle = fn_801F6874(self->mDirection);
    offset = self->mDirection * 2;
    self->unk_0x264 = offset + self->unk_0x24C;
    self->unk_0x288.x = self->unk_0x288.y = self->unk_0x288.z = lbl_8053DF44;
    self->unk_0x384.x = self->mPos.x;
    self->unk_0x384.y = self->mPos.y;
    self->unk_0x384.z = self->mPos.z;
    self->unk_0x270 = 0xFFFF;
    for (i = 0; i < 10; i++) {
        self->unk_0x294[i].x = self->mPos.x;
        self->unk_0x294[i].y = self->mPos.y;
        self->unk_0x294[i].z = self->mPos.z;
        self->unk_0x30C[i].x = self->mPos.x;
        self->unk_0x30C[i].y = self->mPos.y;
        self->unk_0x30C[i].z = self->mPos.z;
        self->unk_0x274[i] = 0;
    }
    self->unk_0x26C = lbl_8053DF44;
    self->unk_0x268 = 3;
    self->unk_0x260 = -1;
    self->unk_0x118 = 4;
    self->unk_0x0B0 = 0x0A040004;
    self->unk_0x230 = 0;
}
