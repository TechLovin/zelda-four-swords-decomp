// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct SinCosEntry {
    f32 sin;
    f32 cos;
};

struct UnkColor {
    void set(u8 r_, u8 g_, u8 b_, u8 a_) {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }

    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct UnkActor_801BDEEC {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ s16 mAngle;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ union {
        s32 unk_0x14;
        struct {
            u8 r, g, b, a;
        } mColor;
    };
};

// Optional draw parameters of fn_801F06F0.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const char lbl_804693D8[];
extern s8 lbl_8053AC08;        /* lbl_8053AC0C is initialised */
extern UnkColor lbl_8053AC0C;
extern const f32 lbl_8053ECA0; /* 1.0f */
extern const f32 lbl_8053ECA4; /* -15.0f */
extern const f32 lbl_8053ECA8; /* 6.0f */
extern const f32 lbl_8053ECAC; /* 10.0f */
extern const f32 lbl_8053ECB0; /* 4.0f */

void fn_8013AC90(const Vec3f* pos, const UnkColor* color, s32 arg2, s32 arg3, Mtx* mtx, f32 scale);
void fn_801F06F0(UnkActor_801BDEEC* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_801BDEEC(UnkActor_801BDEEC* self);
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->mMtx = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_801BDEEC(UnkActor_801BDEEC* self) {
    UnkDrawParams params;

    UnkDrawParams_init(&params);
    if (self->mState == 2) {
        params.mPaletteMap.mColor.r = 0x80;
        params.mPaletteMap.mColor.g = 0x80;
        params.mPaletteMap.mColor.b = 0x80;
    }
    fn_801F06F0(self, lbl_804693D8, 0x13C, lbl_8053ECA0, lbl_8053ECA0, &params, -1);
    if (!(self->unk_0x230 & 0x2000)) {
        if (!lbl_8053AC08) {
            lbl_8053AC0C.set(255, 255, 255, 255);
            lbl_8053AC08 = 1;
        }
        Vec3f pos(lbl_8053ECAC * getSin(self->mAngle) + self->mPos.x,
                  lbl_8053ECA4 + (lbl_8053ECA8 * getCos(self->mAngle) + self->mPos.y), self->mPos.z);
        BOOL inFront = FALSE;

        if (pos.y >= lbl_8053ECA4 + self->mPos.y) {
            inFront = TRUE;
        }
        fn_8013AC90(&pos, &lbl_8053AC0C, 0, inFront, 0, lbl_8053ECB0);
    }
}
