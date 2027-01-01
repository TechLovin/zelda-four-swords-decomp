// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkVec2 {
    f32 x;
    f32 y;
} UnkVec2;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24C - 0x18];
    /* 0x24C */ s32 unk_0x24C; // timer
    /* 0x250 */ s32 unk_0x250; // duration of the state
    /* 0x254 */ u8 unk_0x254[0x32C - 0x254];
    /* 0x32C */ UnkVec2 target;
    /* 0x334 */ f32 targetZ;
    /* 0x338 */ s32 unk_0x338; // target index, -1 if none
    /* 0x33C */ s16 unk_0x33C; // angle
    /* 0x33E */ u8 unk_0x33E[0x524 - 0x33E];
    /* 0x524 */ u32 unk_0x524;
    /* 0x528 */ u8 unk_0x528[0x5B0 - 0x528];
    /* 0x5B0 */ f32 unk_0x5B0; // attack range
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EDF4; /* 64.0f */
extern const f32 lbl_8053EEB8; /* 1.0f */
extern const f32 lbl_8053EEBC; /* 0.6f */
extern const f32 lbl_8053EEC0; /* 0.7f */

void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
u8 fn_801CAED4(UnkActor* self, s32 arg1);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s16 fn_801D02E0(UnkActor* self, const UnkVec2* target); /* angle to the position */
u8 fn_801D0B44(UnkActor* self, s32 idx);
f32 fn_801D0DA0(UnkActor* self, s32 idx, const Vec3f* pos); /* squared distance to the target */
u8 fn_801D12CC(UnkActor* self);

static inline f32 square(f32 x) {
    return x * x;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EEB8;
}

