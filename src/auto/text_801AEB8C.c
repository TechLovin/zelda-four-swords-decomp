// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* the actor initialised by fn_801AF05C */
typedef struct UnkActor801AEB8C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x70 - 0x48];
    /* 0x070 */ UnkBox unk_0x070;
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mState; /* 0: reset, 1: looking for a player / moving, 2: stopping, 3: stopped */
    /* 0x234 */ s32 mTimers[3];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 mPlayer; /* the player it has seen, -1: none */
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* 0: moves along x, otherwise along y */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; /* state of fn_801AF7D0 */
    /* 0x25C */ u8 unk_0x25C;
    /* 0x260 */ Vec3f mTargetVelocity;
    /* 0x26C */ Vec3f unk_0x26C;
    /* 0x278 */ Vec3f unk_0x278; /* target of unk_0x26C */
} UnkActor801AEB8C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_801AF1EC(UnkActor801AEB8C* self);
void fn_801AF678(UnkActor801AEB8C* self);
void fn_801AF7D0(UnkActor801AEB8C* self, s32 state);
void fn_801F0E34(UnkActor801AEB8C* self, u32 soundId, s32 arg2);
u8 fn_801F23BC(UnkActor801AEB8C* self, s32 layer, const Vec3f* pos, const Vec3f* prevPos, const UnkBox* box,
               Vec3f* outPos, Vec3f* outNormal, s32 arg7);
u8 fn_801F2618(UnkActor801AEB8C* self, Vec3f* normal, s32 arg2);
s32 fn_801F3D94(UnkActor801AEB8C* self, s32 arg1);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
u8 fn_8022DCD8(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80235580(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

static inline f32 fabsf(f32 x) {
    return __fabs(x);
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}
