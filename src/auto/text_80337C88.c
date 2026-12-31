// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80337C88 {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x180];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x4];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 pad_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 pad_0x24C[0x4];
    /* 0x250 */ s32 unk_0x250;
} UnkActor_80337C88;

// Sprite indices of an enemy type.
typedef struct UnkSpriteTables_80471BB8 {
    /* 0x0 */ s32 (*unk_0x0)[4];
    /* 0x4 */ s32 (*unk_0x4)[4];
    /* 0x8 */ s32 (*unk_0x8)[4];
    /* 0xC */ s32 (*unk_0xC)[4];
} UnkSpriteTables_80471BB8;

typedef struct UnkSpriteFile_80471CB8 {
    /* 0x0 */ s32 fileType; /* 2: enemy_both2_sob.bin, otherwise enemy_gc_sob.bin */
    /* 0x4 */ s32 baseIndex;
} UnkSpriteFile_80471CB8;

extern s32 lbl_804ABB40[][4];
extern s32 lbl_804ABB50[][4];
extern s32 lbl_804ABB60[][4];
extern s32 lbl_804ABBA0[][4];
extern s32 lbl_804ABBE0[][4];
extern s32 lbl_804ABBF0[][4];
extern s32 lbl_804ABC00[][4];
extern s32 lbl_804ABC40[][4];
extern s32 lbl_804ABC80[][4];
extern s32 lbl_804ABC90[][4];
extern s32 lbl_804ABCA0[][4];
extern s32 lbl_804ABCE0[][4];
extern s32 lbl_804ABD20[][4];
extern s32 lbl_804ABD30[][4];
extern s32 lbl_804ABD40[][4];
extern s32 lbl_804ABD80[][4];
extern s32 lbl_804ABDC0[][4];
extern s32 lbl_804ABDD0[][4];
extern s32 lbl_804ABE10[][4];
extern s32 lbl_804ABE20[][4];
extern s32 lbl_804ABE30[][4];
extern s32 lbl_804ABE70[][4];
extern s32 lbl_804ABEB0[][4];
extern s32 lbl_804ABEC0[][4];
extern s32 lbl_804ABED0[][4];
extern s32 lbl_804ABF10[][4];
extern s32 lbl_804ABF50[][4];
extern s32 lbl_804ABF60[][4];
extern s32 lbl_804ABF70[][4];
extern s32 lbl_804ABF80[][4];
extern s32 lbl_804ABF90[][4];
extern s32 lbl_804ABFD0[][4];

// Both tables are indexed by enemy type (unk_0x250).
const UnkSpriteTables_80471BB8 lbl_80471BB8[16] = {
    { lbl_804ABB40, lbl_804ABB50, lbl_804ABB60, lbl_804ABBA0 },
    { lbl_804ABBE0, lbl_804ABBF0, lbl_804ABC00, lbl_804ABC40 },
    { lbl_804ABC80, lbl_804ABC90, lbl_804ABCA0, lbl_804ABCE0 },
    { lbl_804ABDC0, lbl_804ABDC0, lbl_804ABDD0, lbl_804ABDD0 },
    { lbl_804ABD20, lbl_804ABD30, lbl_804ABD40, lbl_804ABD80 },
    { lbl_804ABF70, lbl_804ABF80, lbl_804ABF90, lbl_804ABFD0 },
    { lbl_804ABF70, lbl_804ABF80, lbl_804ABF90, lbl_804ABFD0 },
    { lbl_804ABE10, lbl_804ABE20, lbl_804ABE30, lbl_804ABE70 },
    { lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABF10 },
    { lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABF10 },
    { lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABE70 },
    { lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABE70 },
    { lbl_804ABEB0, lbl_804ABEC0, lbl_804ABED0, lbl_804ABE70 },
    { lbl_804ABEB0, lbl_804ABE20, lbl_804ABED0, lbl_804ABE70 },
    { lbl_804ABF70, lbl_804ABF80, lbl_804ABF90, lbl_804ABFD0 },
    { lbl_804ABF50, lbl_804ABF60, lbl_804ABED0, lbl_804ABF10 },
};
const UnkSpriteFile_80471CB8 lbl_80471CB8[16] = {
    { 2, 0x3A4 },
    { 2, 0x394 },
    { 2, 0x3B4 },
    { 2, 0x388 },
    { 0, 0x432 },
    { 0, 0x478 },
    { 0, 0x47C },
    { 0, 0x4A6 },
    { 0, 0x480 },
    { 0, 0x48C },
    { 0, 0x498 },
    { 0, 0x4B8 },
    { 0, 0x4C6 },
    { 0, 0x4D4 },
    { 0, 0x4B4 },
    { 0, 0x524 },
};
const char lbl_80471D38[] = "enemy_both2_sob.bin";
const char lbl_80471D4C[] = "enemy_gc_sob.bin";

extern const f32 lbl_8054205C;

void fn_801F06F0(UnkActor_80337C88* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

void fn_80337C88(UnkActor_80337C88* self) {
    const char* fileName;
    s32 index;
    s32 arg6;
    s32 type;

    if (self->unk_0x230 == 2) {
        return;
    }

    type = self->unk_0x250;
    fileName = lbl_80471D4C;
    arg6 = 0;
    if (lbl_80471CB8[type].fileType == 2) {
        fileName = lbl_80471D38;
    }

    if (self->unk_0x230 == 0 || self->unk_0x230 == 3 || self->unk_0x230 == 4 || self->unk_0x230 == 1) {
        index = lbl_80471CB8[type].baseIndex + lbl_80471BB8[type].unk_0x8[self->unk_0x248][self->unk_0x238];
    } else {
        index = lbl_80471CB8[type].baseIndex + lbl_80471BB8[type].unk_0xC[self->unk_0x248][self->unk_0x238];
    }

    if (type == 2) {
        arg6 = 3;
    }

    fn_801F06F0(self, fileName, index, lbl_8054205C, lbl_8054205C, NULL, arg6);
    switch (self->unk_0x250) {
        case 0:
        case 1:
        case 2:
        case 3:
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, index, 0, 2, -1, 0, 0, 0);
            break;
    }
}
