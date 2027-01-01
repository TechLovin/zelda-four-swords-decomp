// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_803683AC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x260 - 0x13C];
    /* 0x260 */ s32 mFrameTimer;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ u8 unk_0x268[0x2A8 - 0x268];
    /* 0x2A8 */ Vec3f mPartPos[6];
    /* 0x2F0 */ u8 unk_0x2F0[0x2F8 - 0x2F0];
    /* 0x2F8 */ s32 mPartState[6];
} UnkActor_803683AC;

typedef union UnkColor {
    s32 value;
    struct {
        u8 r, g, b, a;
    } rgba;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor mColor;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s8 unk_0x1C;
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
} UnkDrawParams;

/* The original file's .rodata, addressed from its start. */
typedef struct UnkRodata_80474C38 {
    /* 0x000 */ u8 unk_0x000[0x1B4];
    /* 0x1B4 */ s32 unk_0x1B4[6]; /* sprites of parts in state 0 */
    /* 0x1CC */ s32 unk_0x1CC[6]; /* first animation frames of the other parts */
    /* 0x1E4 */ u8 unk_0x1E4[0x210 - 0x1E4];
    /* 0x210 */ char unk_0x210[0x224 - 0x210]; /* "enemy_gc_sob.bin" */
    /* 0x224 */ char unk_0x224[0x14];          /* "enemy_both2_sob.bin" */
} UnkRodata_80474C38;

extern const UnkRodata_80474C38 lbl_80474C38;

/* the actor's constant tables (0x80474C38-0x80474E70), shared with the functions after this one */
const s32 lbl_80474C48[8] = { 0x199, 0x1E7, 0x17F, 0x201, 0x1CD, 0x1B3, 0x21B, 0x21B };
const s32 lbl_80474C68[9] = { 0x837, 0x838, 0x839, 0x83B, 0x83C, 0x83D, 0x83E, 0x83F, 0x849 };
const s32 sAnimStartFrames[3] = { 0, 201, 401 };
const s32 sAnimEndFrames[3] = { 200, 400, 600 };
const s16 lbl_80474CA4[6] = { -0x1555, 0x1555, 0x4000, 0x6AAB, -0x6AAB, 0 };
const s32 lbl_80474CB0[5] = { 30, 55, 10, 45, 60 };
const s32 sModelIndices[7] = { 1, 4, 0, 5, 3, 2, 6 };
const s16 lbl_80474CE0[5] = { 0x105, 0x106, 0x107, 0x108, 0x109 };
const s32 lbl_80474CEC[5] = { 2, 0, 0, 0, 0 };
const s16 lbl_80474D00[8] = { 0x2AB, 0x2AC, 0x2AD, 0x2C4, 0x2C5, 0x2C7, 0x2C6, 0 };
const s16 lbl_80474D10[8] = { 0x2C8, 0x2CD, 0x2CA, 0x2C9, 0x2CC, 0x2CB, 0x2CE, 0 };
const s16 lbl_80474D20[8] = { 0x30B, 0x310, 0x30D, 0x30C, 0x30F, 0x30E, 0x311, 0 };
const s16 lbl_80474D30[8] = { 0x2AF, 0x2BE, 0x2B5, 0x2B2, 0x2BB, 0x2B8, 0x2C1, 0 };
const s16 lbl_80474D40[8] = { 0x2B0, 0x2BF, 0x2B6, 0x2B3, 0x2BC, 0x2B9, 0x2C2, 0 };
const s16 lbl_80474D50[8] = { 0x2B1, 0x2C0, 0x2B7, 0x2B4, 0x2BD, 0x2BA, 0x2C3, 0 };
const s16 lbl_80474D60[6] = { 0x53A, 0x53B, 0x53C, 0x53D, 0x53E, 0x53F };
const s16 lbl_80474D6C[6] = { 0x335, 0x32F, 0x331, 0x337, 0x32D, 0 };
const s16 lbl_80474D78[6] = { 0x336, 0x330, 0x332, 0x338, 0x32E, 0 };
const u8 lbl_80474D84[5][3] = {
    { 0xFF, 0x41, 0x37 }, { 0x1E, 0xA0, 0xBE }, { 0x4B, 0xFF, 0x2D }, { 0xC8, 0xA0, 0x28 }, { 0x2D, 0x78, 0xFF },
};
const s32 lbl_80474D94[6] = { 150, 100, 70, 120, 85, 60 };
const s32 lbl_80474DAC[6] = { 85, 120, 70, 100, 150, 60 };
const s32 lbl_80474DC4[5] = { 0x1CD, 0x201, 0x17F, 0x1E7, 0x199 };
const s32 lbl_80474DD8[5] = { 0x1E2, 0x1EE, 0x1D0, 0x1E8, 0x1D6 };
const s32 sIdleSprites[6] = { 0x1CD, 0x201, 0x17F, 0x1E7, 0x199, 0x1B3 };      /* parts in state 0 */
const s32 sAnimatedSprites[6] = { 0x1E2, 0x1EE, 0x1D0, 0x1E8, 0x1D6, 0x1DC }; /* first frames, other states */
const s16 lbl_80474E1C[12] = { 0x28, 0x22, 0x24, 0x2A, 0x20, 0x26, 0x29, 0x23, 0x25, 0x2B, 0x21, 0x27 };
const u8 lbl_80474E34[6][3] = {
    { 0xFF, 0x41, 0x37 }, { 0x1E, 0xA0, 0xBE }, { 0x4B, 0xFF, 0x2D },
    { 0xC8, 0xA0, 0x28 }, { 0x2D, 0x78, 0xFF }, { 0xDC, 0x1E, 0xDC },
};
const char lbl_80474E48[] = "enemy_gc_sob.bin";
const char lbl_80474E5C[] = "enemy_both2_sob.bin";

extern const f32 lbl_80542C58; /* 1.0f */
extern const f32 lbl_80542C68; /* 255.0f */

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F06F0(UnkActor_803683AC* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->mColor.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.mColor.value = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->unk_0x18 = 0;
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

void fn_803683AC(UnkActor_803683AC* self) {
    UnkDrawParams params;
    Vec3f pos;
    s32 i;

    UnkDrawParams_init(&params);
    Vec3f_copy(&pos, &self->mPos);

    if (self->mFrameTimer != 0) {
        self->mFrameTimer--;
    }
    if (self->mFrameTimer == 0) {
        self->mFrame++;
        if (self->mFrame >= 6) {
            self->mFrame = 0;
        }
        self->mFrameTimer = 1;
    }

    for (i = 0; i < 6; i++) {
        if (self->mPartState[i] == 0) {
            Vec3f_copy(&self->mPos, &self->mPartPos[i]);
            params.mPaletteMap.mColor.rgba.a = 255;
            fn_801F06F0(self, lbl_80474C38.unk_0x210, lbl_80474C38.unk_0x1B4[i] + 8, lbl_80542C58, lbl_80542C58, &params, 7);
        } else if (self->mPartState[i] != 1 && self->mPartState[i] != 4) {
            Vec3f_copy(&self->mPos, &self->mPartPos[i]);
            params.mPaletteMap.mColor.rgba.a = 255;
            fn_801F06F0(self, lbl_80474C38.unk_0x224, self->mFrame + lbl_80474C38.unk_0x1CC[i], lbl_80542C58, lbl_80542C58, &params, -1);
            // The second sprite fades out with the part's height.
            if (self->mPartPos[i].z < lbl_80542C68) {
                params.mPaletteMap.mColor.rgba.a = 255 - (s32)self->mPartPos[i].z;
            } else {
                params.mPaletteMap.mColor.rgba.a = 0;
            }
            if (self->unk_0x138 == NULL) {
                fn_801EF830(self->mLayer, &self->mPos, &params, 0x407, lbl_80474C38.unk_0x224, self->mFrame + lbl_80474C38.unk_0x1CC[i], 0);
            }
        }
    }
    Vec3f_copy(&self->mPos, &pos);
}
