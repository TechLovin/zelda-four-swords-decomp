// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* same actor as in text_801746DC.c and text_80175024.c; its child ('SLR4') has the same layout */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams; /* spawn parameters, later only the kind (bits 0-7) */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ s32 unk_0x0C0;
    /* 0x0C4 */ u8 unk_0x0C4[0x108 - 0xC4];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x190 - 0x118];
    /* 0x190 */ s32 unk_0x190;
    /* 0x194 */ u8 unk_0x194[0x196 - 0x194];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x198 - 0x197];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x1A8 - 0x19C];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x230 - 0x1A9];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x236 */ s16 unk_0x236;
    /* 0x238 */ s32 mChildId; /* actor id, -1 if none */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mFrameTimer;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 mFrameIndex;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 mFrame;
    /* 0x284 */ s32 mMaxHealth;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C; /* bits 24-31 of the spawn parameters, -1 if 0 */
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 mState;
    /* 0x2A0 */ s32 mPrevState;
    /* 0x2A4 */ u8 mAnimDone;
    /* 0x2A5 */ u8 unk_0x2A5;
    /* 0x2A8 */ Vec3f unk_0x2A8;
    /* 0x2B4 */ Vec3f mHomePos;
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8;
    /* 0x2CC */ s32 unk_0x2CC;
} UnkActor;

extern s32 lbl_804A0AF8[6]; /* health per kind */
extern u8 lbl_80539F78[3];  /* per pair of kinds */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80; /* sound object */
extern const f32 lbl_8053DAB8; /* 0.0f */
extern const f32 lbl_8053DAC0; /* 1.0f */
extern const f32 lbl_8053DACC;
extern const f32 lbl_8053DAD0;
extern const f32 lbl_8053DB00;
extern const f32 lbl_8053DB04;
extern const f32 lbl_8053DB20;
extern const f32 lbl_8053DB24;
extern const f32 lbl_8053DB28;
extern const f32 lbl_8053DB2C;
extern const f32 lbl_8053DB30;
extern const f32 lbl_8053DB34;
extern const f32 lbl_8053DB38;
extern const f32 lbl_8053DB3C;
extern const f32 lbl_8053DB40;
extern const f32 lbl_8053DB44;

void fn_801746DC(UnkActor* self);
void* fn_801F856C(void); /* actor manager */
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_802DE814(void);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DAC0;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_80174B44(UnkActor* self) {
    s32 kind;

    UnkBox_set(&self->unk_0x060, lbl_8053DB20, lbl_8053DB24, lbl_8053DB28, lbl_8053DB2C);
    UnkBox_set(&self->unk_0x080, lbl_8053DAD0, lbl_8053DAD0, lbl_8053DACC, lbl_8053DACC);
    self->mFrameIndex = 0;
    self->unk_0x268 = 0;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->unk_0x274 = 0;
    self->unk_0x278 = 0;
    self->unk_0x27C = 0;
    self->mFrameTimer = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x2C0 = -1;
    self->unk_0x2C4 = -1;
    self->unk_0x2C8 = -1;
    self->unk_0x2CC = -1;
    self->unk_0x278 = 3;
    self->unk_0x298 = ((self->mParams >> 8) & 0xF) * 20;
    self->unk_0x294 = ((self->mParams >> 12) & 0xF) * 20;
    self->unk_0x2A5 = 0;
    self->mState = 0;
    self->mPrevState = 0;
    self->unk_0x23C = (self->mParams >> 16) & 0xFF;
    if (self->unk_0x23C != 0) {
        self->unk_0x196 = 1;
        self->unk_0x190 = 0;
    }
    self->mAnimDone = 0;
    self->mDirection = (s32)(lbl_8053DB30 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) & 3;
    self->mHomePos.x = self->mPos.x;
    self->mHomePos.y = self->mPos.y;
    self->mHomePos.z = self->mPos.z;
    self->mMaxHealth = 10000;
    self->mChildId = -1;

    kind = (u8)self->mParams;
    if (kind != 7 && kind != 8 && kind != 6) {
        s32 parentLayer;
        s32 layer;
        s32 type;
        s32 id;

        if (kind != 2 && kind != 3 && self->unk_0x23C == 0 && lbl_8053AAF8->unk_0x7F == 1) {
            fn_80458FF0(lbl_8053AF80, 0x01000021, 0, 0);
        }
        self->mHealth = lbl_804A0AF8[self->mParams & 0xFF] * 2;
        if (fn_802DE814() == 1) {
            self->mHealth = lbl_804A0AF8[self->mParams & 0xFF];
        }

        parentLayer = self->mLayer;
        type = 7;
        layer = parentLayer;
        if (parentLayer >= 8) {
            type = 8;
            layer = 0;
        }
        self->mChildId = fn_801F9484(fn_801F856C(), 'SLR4', layer, &self->mPos, type, -1, -1);
        id = self->mChildId;
        if (id >= 0) {
            UnkActor* child = fn_801F666C(fn_801F856C(), id);

            if (child != NULL) {
                child->unk_0x114 = self->unk_0x114;
                child->mChildId = self->unk_0x198;
                child->unk_0x23C = self->unk_0x23C;
            }
        }
    }

    kind = (u8)self->mParams;
    if (kind != 7 && kind != 8 && kind != 6 && self->mLayer >= 8) {
        self->mHealth = 50;
        if (self->unk_0x23C == 1) {
            UnkBox_set(&self->unk_0x060, lbl_8053DB00, lbl_8053DB00, lbl_8053DB04, lbl_8053DB04);
        } else {
            self->mHealth = 25;
            UnkBox_set(&self->unk_0x060, lbl_8053DB34, lbl_8053DB34, lbl_8053DB38, lbl_8053DB38);
            UnkBox_set(&self->unk_0x080, lbl_8053DB34, lbl_8053DB34, lbl_8053DB38, lbl_8053DB38);
        }
    }
    self->mMaxHealth = self->mHealth;

    kind = (u8)self->mParams;
    if (kind != 6 && self->mLayer >= 8 && self->unk_0x23C == 1) {
        self->mHealth = 10000;
    }
    self->mFrame = 0;
    self->unk_0x288 = 0;
    self->unk_0x28C = self->mParams >> 24;
    if (self->unk_0x28C == 0) {
        self->unk_0x28C = -1;
    }
    self->mParams &= 0xFF;
    self->unk_0x234 = lbl_80539F78[self->mParams >> 1];
    self->unk_0x2A8.x = self->unk_0x2A8.y = self->unk_0x2A8.z = lbl_8053DAB8;
    self->unk_0x290 = 0;
    self->unk_0x244 = 10;
    self->unk_0x236 = 0;
    self->unk_0x0B0 = 0x0A042209;
    self->unk_0x0B8 = 1;
    if (self->mParams == 2 || self->mParams == 3) {
        self->mDirection = 3;
    }
    self->unk_0x230 = 0;
    fn_801746DC(self);
    self->unk_0x0C0 = 3;
    self->unk_0x0BC = 3;
    if (self->mParams == 4 || self->mParams == 5 || self->mParams == 6) {
        self->unk_0x230 = 2;
    }

    kind = (u8)self->mParams;
    if (kind == 7 || kind == 8) {
        self->unk_0x1A8 = 0;
        self->unk_0x0B0 = 0x0A040004;
        self->mHealth = 10000;
        self->unk_0x0B8 = 0;
        UnkBox_set(&self->unk_0x060, lbl_8053DB3C, lbl_8053DB3C, lbl_8053DB40, lbl_8053DB40);
        UnkBox_set(&self->unk_0x080, lbl_8053DAC0, lbl_8053DAC0, lbl_8053DB44, lbl_8053DB44);
        self->unk_0x230 = 10;
    }
}
