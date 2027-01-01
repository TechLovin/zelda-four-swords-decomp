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

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor_801AC3F0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x60 - 0x8];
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
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection; /* 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ s32 unk_0x0C0;
    /* 0x0C4 */ u8 unk_0x0C4[0x108 - 0xC4];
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
    /* 0x254 */ s32 mType;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C; /* last seen unk_0x108 */
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ Vec3f unk_0x264;
    /* 0x270 */ Vec3f unk_0x270;
    /* 0x27C */ void* unk_0x27C[2];
} UnkActor_801AC3F0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8053ABD8; /* number of these actors of type 2 or 3 */
extern void* lbl_8053AF80;
extern const f32 lbl_8053E744; /* 0.0f */
extern const f32 lbl_8053E754; /* 1.0f */
extern const f32 lbl_8053E758;
extern const f32 lbl_8053E75C;
extern const f32 lbl_8053E770;
extern const f32 lbl_8053E774;
extern const f32 lbl_8053E778;
extern const f32 lbl_8053E77C;
extern const f32 lbl_8053E794;
extern const f32 lbl_8053E7B0; /* -10.0f */
extern const f32 lbl_8053E7B8;
extern const f32 lbl_8053E7C0;
extern const f32 lbl_8053E7C4;
extern const f32 lbl_8053E7C8;

UnkScene* fn_802D6A9C(void);
void fn_80458F9C(void* self, u32 fadeCount);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E754;
}

void fn_801AC3F0(UnkActor_801AC3F0* self) {
    s32 layer;
    s32 firstSprite;

    self->unk_0x060 = lbl_8053E7B0;
    self->unk_0x064 = lbl_8053E7C0;
    self->unk_0x068 = lbl_8053E7C4;
    self->unk_0x06C = lbl_8053E794;
    self->unk_0x080 = lbl_8053E770;
    self->unk_0x084 = lbl_8053E7C0;
    self->unk_0x088 = lbl_8053E774;
    self->unk_0x08C = lbl_8053E794;
    self->unk_0x070 = lbl_8053E778;
    self->unk_0x074 = lbl_8053E778;
    self->unk_0x078 = lbl_8053E77C;
    self->unk_0x07C = lbl_8053E77C;
    self->mType = self->mParams & 0xF;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x27C[0] = NULL;
    self->unk_0x27C[1] = NULL;
    self->unk_0x0B8 = 1;
    self->mDirection = lbl_8053E7B8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->mDirection &= 3;
    layer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
        self->mDirection &= 1;
    }
    firstSprite = self->mDirection * 4;
    self->unk_0x250 = firstSprite + self->unk_0x244;
    self->unk_0x264.x = self->unk_0x264.y = self->unk_0x264.z = lbl_8053E744;
    self->unk_0x108 = 1007;
    self->unk_0x258 = 3;
    self->unk_0x260 = self->mDirection;
    self->unk_0x0B0 = 0xA040010;
    if (self->mType == 0 || self->mType == 2) {
        self->unk_0x258 = 2;
        self->unk_0x0BC = 2;
        self->unk_0x270.x = lbl_8053E754;
        self->unk_0x270.y = lbl_8053E754;
        self->unk_0x270.z = lbl_8053E754;
        layer = self->mLayer;
        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
            self->unk_0x080 = lbl_8053E7C8;
            self->unk_0x084 = lbl_8053E7C0;
            self->unk_0x088 = lbl_8053E7B8;
            self->unk_0x08C = lbl_8053E794;
        }
        self->mState = 1;
        if (self->mType == 2 && lbl_8053ABD8 == 0) {
            fn_80458F9C(lbl_8053AF80, 60);
            lbl_8053ABD8++;
            self->mState = 0;
        }
    } else {
        self->unk_0x0BC = 3;
        self->unk_0x108 = 1010;
        self->unk_0x260 = self->mDirection & 1;
        self->mDirection = 2;
        self->unk_0x0B0 = 0xA040004;
        self->unk_0x270.x = lbl_8053E758;
        self->unk_0x270.y = lbl_8053E75C;
        self->unk_0x270.z = lbl_8053E75C;
        self->unk_0x0C0 = 3;
        self->mDirection &= 1;
        self->unk_0x250 = 19;
        self->mState = 8;
        if (self->mType == 3 && lbl_8053ABD8 == 0) {
            fn_80458F9C(lbl_8053AF80, 60);
            lbl_8053ABD8++;
            self->mState = 7;
        }
    }
    self->unk_0x25C = self->unk_0x108;
}
