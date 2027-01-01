// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkParent {
    /* 0x000 */ u8 unk_0x0[0x23C];
    /* 0x23C */ s32 mTimer;
} UnkParent;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ Vec2f unk_0x70;
    /* 0x078 */ Vec2f unk_0x78;
    /* 0x080 */ u8 unk_0x80[0x90 - 0x80];
    /* 0x090 */ u32 mParams; /* low half: id of the parent actor */
    /* 0x094 */ u8 unk_0x94[0x234 - 0x94];
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 mType;
    /* 0x245 */ u8 mAnimTimer;
    /* 0x246 */ u8 mAnimFrame;
    /* 0x247 */ u8 unk_0x247[0x290 - 0x247];
    /* 0x290 */ UnkParent* mParent;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const f32 lbl_8053C140; /* 1.0f */
extern const f32 lbl_8053C148;
extern const f32 lbl_8053C14C;
extern const f32 lbl_8053C150;

u8 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053C140;
}

static inline void setVec2f(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}
