// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on
typedef f32 Mtx[3][4];

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
};

struct UnkActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xC4 - 0x96];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0xC8 - 0xC5];
    /* 0x0C8 */ s32 unk_0x0C8; // player index
    /* 0x0CC */ u8 unk_0x0CC[0x198 - 0xCC];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 mScale;
    /* 0x238 */ f32 mRotationY;
    /* 0x23C */ s32 unk_0x23C; // player index
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 unk_0x248; // blinks with a period of 30
    /* 0x24C */ u8 unk_0x24C[0x264 - 0x24C];
    /* 0x264 */ s32 mType;
    /* 0x268 */ u8 unk_0x268[0x278 - 0x268];
    /* 0x278 */ s32 mTimer; // blinks at 180 and below
    /* 0x27C */ u8 unk_0x27C[0x28C - 0x27C];
    /* 0x28C */ u8 mAlpha;
    /* 0x28D */ u8 unk_0x28D[0x29C - 0x28D];
    /* 0x29C */ s32 unk_0x29C; // player index
    /* 0x2A0 */ u8 unk_0x2A0[0x2A8 - 0x2A0];
    /* 0x2A8 */ s32 unk_0x2A8; // 1: drawn turned and scaled
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u8 unk_0x2AE[0x2B0 - 0x2AE];
    /* 0x2B0 */ s32 unk_0x2B0;
};

union UnkColor {
    s32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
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
extern const char lbl_8047182C[]; // "enemy_both2_sob.bin"
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541AE0; // 0.0f
extern const f32 lbl_80541AEC; // 1.0f

void fn_80046898(Mtx mtx); // PSMTXIdentity
f64 fn_8006FCD4(f64 x);    // cos
f64 fn_8007023C(f64 x);    // sin
s32 fn_80138A30(UnkStruct_8053AAF8* self); // number of players
void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_8022F340(s32 index);
s32 fn_80237810(s32 index);
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
void* fn_802D6A9C(void); // scene
s32 fn_802D7948(void* scene);
u8 fn_802DE814(void);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
}

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

/* sets the 3x3 part to a rotation around x, y, then z, scaled */
static inline void Mtx_setRotationScale(Mtx mtx, f32 x, f32 y, f32 z, f32 scale) {
    f32 cosXcosZ, cosXsinZ, sinXsinY;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(x);
    sinY = sinf(y);
    sinZ = sinf(z);
    cosX = cosf(x);
    cosY = cosf(y);
    cosZ = cosf(z);
    cosXcosZ = cosX * cosZ;
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;

    mtx[0][0] = scale * (cosY * cosZ);
    mtx[1][0] = scale * (cosY * sinZ);
    mtx[2][0] = scale * -sinY;
    mtx[0][1] = scale * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scale * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scale * (sinX * cosY);
    mtx[0][2] = scale * (cosXcosZ * sinY + sinX * sinZ);
    mtx[1][2] = scale * (cosXsinZ * sinY - sinX * cosZ);
    mtx[2][2] = scale * (cosX * cosY);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.rgba = -1;
    self->unk_0x14.rgba = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.rgba = -1;
    self->mPaletteMap.unk_0x14.rgba = 0;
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
#pragma cplusplus reset
