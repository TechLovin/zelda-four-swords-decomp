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

typedef struct {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x48[0x54 - 0x48];
    /* 0x054 */ Vec3f unk_0x54;
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ u8 unk_0x70[0x80 - 0x70];
    /* 0x080 */ Vec2f unk_0x80;
    /* 0x088 */ Vec2f unk_0x88;
    /* 0x090 */ u32 unk_0x90; /* type; bit 0 selects the second set of sizes */
    /* 0x094 */ u8 unk_0x94[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u16 unk_0x254;
    /* 0x258 */ Vec3f unk_0x258;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

extern const f32 lbl_8053D330; /* 0.0f */
extern const f32 lbl_8053D334; /* 1.0f */
extern const f32 lbl_8053D33C;
extern const f32 lbl_8053D348;
extern const f32 lbl_8053D34C;
extern const f32 lbl_8053D354;
extern const f32 lbl_8053D35C;
extern const f32 lbl_8053D360;
extern const f32 lbl_8053D364;
extern const f32 lbl_8053D368;
extern const f32 lbl_8053D36C;
extern const f32 lbl_8053D370;

void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D334;
}

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline void setVec2f(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_8015512C(UnkActor* self) {
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x90 &= 7;

    if (!(self->unk_0x90 & 1)) {
        setVec2f(&self->unk_0x60, lbl_8053D35C, lbl_8053D35C);
        setVec2f(&self->unk_0x68, lbl_8053D33C, lbl_8053D33C);
        setVec2f(&self->unk_0x80, lbl_8053D360, lbl_8053D360);
        setVec2f(&self->unk_0x88, lbl_8053D354, lbl_8053D354);
        self->unk_0x108 = 4;
    } else {
        setVec3f(&self->unk_0x54, lbl_8053D364, lbl_8053D364, lbl_8053D364);
        setVec2f(&self->unk_0x60, lbl_8053D360, lbl_8053D360);
        setVec2f(&self->unk_0x68, lbl_8053D354, lbl_8053D354);
        setVec2f(&self->unk_0x80, lbl_8053D368, lbl_8053D368);
        setVec2f(&self->unk_0x88, lbl_8053D36C, lbl_8053D36C);
        self->unk_0x108 = 8;
    }

    setVec3f(&self->unk_0x258, lbl_8053D330, lbl_8053D330, lbl_8053D330);
    setVec3f(&self->unk_0x3C, lbl_8053D330, lbl_8053D330, lbl_8053D330);
    self->unk_0x254 = 0xFFFF;

    if (self->unk_0x90 == 4 || self->unk_0x90 == 5) {
        s32 direction;
        u16 angle = lbl_8053D348 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);

        fn_801EEC98(self, self->unk_0x198, &angle, &direction, NULL, NULL, 0, 0);
        if (direction >= 0) {
            angle += 0x8000;
        }
        self->unk_0x258.x = lbl_8053D34C * lbl_8052EBC0[angle >> 5].sin;
        self->unk_0x258.y = lbl_8053D34C * lbl_8052EBC0[angle >> 5].cos;
        self->unk_0x3C.z = lbl_8053D33C;
        self->unk_0x238 = 0;
        self->unk_0x90 &= 1;
        self->unk_0xB0 = 0;
        self->unk_0x250 = 2;
        self->unk_0x230 = 1;
    } else {
        self->unk_0x238 = (s32)(lbl_8053D370 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 20;
        self->unk_0x250 = 0;
        self->unk_0xB0 = 0x11101;
        self->unk_0x230 = 0;
    }
}
