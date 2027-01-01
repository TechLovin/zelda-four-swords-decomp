// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

typedef f32 Mtx[3][4];

struct Vec3f {
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// Base class of the actors, see text_801F5AE0.c
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ s32 unk_0x8;
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0xD8 - 0x18];
    /* 0x0D8 */ s32 unk_0xD8; // frames left of the shaking
    /* 0x0DC */ s32 unk_0xDC; // duration of the shaking
    /* 0x0E0 */ s32 unk_0xE0;
    /* 0x0E4 */ u8 unk_0xE4[0x198 - 0xE4];
    /* 0x198 */ s32 unk_0x198;
};

struct UnkColor {
    UnkColor() { set(0xFFFFFFFF); }
    UnkColor(const UnkColor& other) { set(*(const u32*)&other.r); }

    UnkColor& operator=(const UnkColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    void set(u32 rgba) { *(u32*)&r = rgba; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    UnkPaletteMap() {
        for (u8 i = 0; i < 16; i++) {
            mEntries[i] = i;
        }
    }

    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
}; // size 0x18

// Optional draw parameters of fn_801F06F0.
struct UnkDrawParams {
    UnkDrawParams() {
        mPaletteMap.unk_0x10.set(0xFFFFFFFF);
        mPaletteMap.unk_0x14.set(0);
        mMtx = 0;
        unk_0x1C = 0;
        unk_0x1D = 0;
        unk_0x1E = 0;
        unk_0x1F = 1;
        unk_0x20 = 1;
        unk_0x21 = 0;
        unk_0x22 = 0;
        unk_0x23 = 0;
        unk_0x24 = 0;
        unk_0x25 = 0;
        unk_0x26 = 1;
        unk_0x28 = 3;
        unk_0x2C = 1;
        unk_0x2D = 0;
        unk_0x2E = 0;
        unk_0x30 = -1;
        unk_0x34 = 0;
        unk_0x38 = 2;
    }

    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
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
}; // size 0x3C

extern "C" {
extern const f32 lbl_8053F74C; /* 0.5f */
extern const f32 lbl_8053F774; /* 1.0f */
extern const f32 lbl_8053F7A0; /* 2.0f */

void fn_800468F8(const Mtx a, const Mtx b, Mtx ab); /* PSMTXConcat */
void fn_80046D7C(Mtx m, f32 x, f32 y, f32 z);       /* PSMTXScale */
void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, const UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 layer, Vec3f* pos, s32 tile, u8 arg4, s32 priority, s32 player, s32 arg7, u8 arg8, u8 arg9);
void fn_80307AC8(s32 arg0, s32 layer, Vec3f* pos, s32 index, s32 arg4, s32 arg5, s32 arg6);
void fn_801F02BC(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6, s32 arg7, u8 arg8);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801F02BC(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6, s32 arg7, u8 arg8) {
    if (params != NULL && params->mPaletteMap.unk_0x10.a == 0) {
        return;
    }

    if (self->mLayer <= 8) {
        if (arg7 != 0) {
            Mtx mtx;

            switch (arg7) {
                case 2:
                    fn_80046D7C(mtx, lbl_8053F774, lbl_8053F774, lbl_8053F74C);
                    break;
                case 1:
                default:
                    fn_80046D7C(mtx, lbl_8053F7A0, lbl_8053F7A0, lbl_8053F7A0);
                    break;
            }

            if (params != NULL) {
                UnkDrawParams scaledParams(*params);

                if (params->mMtx != NULL) {
                    fn_800468F8(*params->mMtx, mtx, mtx);
                }
                scaledParams.mMtx = &mtx;
                fn_801F06F0(self, fileName, index, scaleX, scaleY, &scaledParams, arg6);
            } else {
                UnkDrawParams scaledParams;

                scaledParams.mMtx = &mtx;
                fn_801F06F0(self, fileName, index, scaleX, scaleY, &scaledParams, arg6);
            }
        } else {
            fn_801F06F0(self, fileName, index, scaleX, scaleY, params, arg6);
        }
    }

    if (self->mLayer >= 8) {
        Vec3f pos(self->mPos);
        bool isVisible = true;
        s32 flag = 0;

        if (self->unk_0xD8 > 0) {
            if (self->unk_0xD8 > self->unk_0xDC - 25 || self->unk_0xDC < 25) {
                if (self->unk_0xD8 & 2) {
                    isVisible = false;
                } else if (self->unk_0xD8 & 4) {
                    pos.x += lbl_8053F774;
                } else {
                    pos.x -= lbl_8053F774;
                }
            }
        } else if (self->unk_0xE0 > 0) {
            flag = 1;
        }

        if (isVisible) {
            if (fileName[10] == '2') {
                fn_803075AC(self->unk_0x198, self->mLayer, &pos, index, arg7 != 0, 2, -1, arg8, flag, 0);
            } else {
                fn_80307AC8(self->unk_0x198, self->mLayer, &pos, index, arg7, flag, -1);
            }
        }
    }
}
#pragma cplusplus reset
