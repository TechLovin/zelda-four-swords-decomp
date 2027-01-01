// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on

typedef f32 Mtx[3][4];

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkActor_8032DF94 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ f32 mScale;
    /* 0x23C */ f32 mRotationY;
    /* 0x240 */ u8 unk_0x240[0x24C - 0x240];
    /* 0x24C */ s32 mFrame;
    /* 0x250 */ u8 unk_0x250[0x264 - 0x250];
    /* 0x264 */ s32 mType; // index into lbl_804AB810
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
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
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80471A50[]; /* "enemy_both2_sob.bin" */
extern s32 lbl_804AB810[8]; /* first sprite of each type */
extern const f32 lbl_80541E40; /* 0.0f */
extern const f32 lbl_80541E44; /* 1.0f */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_801F06F0(UnkActor_8032DF94* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_8032DF94(UnkActor_8032DF94* self);
}

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

static inline void Mtx_setTranslation(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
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

void fn_8032DF94(UnkActor_8032DF94* self) {
    UnkDrawParams params;

    UnkDrawParams_init(&params);
    params.unk_0x2D = 1;
    params.unk_0x1D = 1;

    if (self->mState == 5 || self->mState == 6) {
        Mtx mtx;
        s32 index;
        f32 rotationY;
        f32 scale;

        Mtx_setTranslation(mtx, lbl_80541E40, lbl_80541E40, lbl_80541E40);
        rotationY = self->mRotationY;
        scale = self->mScale;
        Mtx_setRotationScale(mtx, lbl_80541E40, rotationY, lbl_80541E40, scale);
        params.mMtx = &mtx;
        index = self->mFrame + lbl_804AB810[self->mType];
        if (self->mLayer < 8) {
            void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80471A50);
            fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_80541E44, lbl_80541E44, &params);
        }
    } else {
        if (self->mState != 2) {
            s32 priority = 2;

            if (self->mType >= 4) {
                priority = 0;
            }
            params.unk_0x1D = 1;
            if (self->mPos.z != lbl_80541E40) {
                params.unk_0x1C = 1;
            }
            fn_801F06F0(self, lbl_80471A50, self->mFrame + lbl_804AB810[self->mType], lbl_80541E44, lbl_80541E44, &params, priority);
        } else {
            s32 index;

            params.unk_0x2D = 1;
            index = self->mFrame + lbl_804AB810[self->mType];
            if (self->mLayer < 8) {
                void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80471A50);
                fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_80541E44, lbl_80541E44, &params);
            }
        }
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + lbl_804AB810[self->mType], 0, 2, -1, 0, 0, 0);
    }
}
