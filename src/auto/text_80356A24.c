// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80356A24 {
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
} UnkActor_80356A24;

// Sprite indices of an enemy type.
typedef struct UnkSpriteTables_80472390 {
    /* 0x0 */ s32 (*unk_0x0)[4];
    /* 0x4 */ s32 (*unk_0x4)[4];
    /* 0x8 */ s32 (*unk_0x8)[4];
    /* 0xC */ s32 (*unk_0xC)[4];
} UnkSpriteTables_80472390;

typedef struct UnkSpriteFile_80472440 {
    /* 0x0 */ s32 isBothFile;
    /* 0x4 */ s32 baseIndex;
} UnkSpriteFile_80472440;

extern s32 lbl_804ABB40[][4];
extern s32 lbl_804ABB50[][4];
extern s32 lbl_804ACDC8[][4];
extern s32 lbl_804ACE08[][4];
extern s32 lbl_804ACE48[][4];
extern s32 lbl_804ACE88[][4];
extern s32 lbl_804ACE98[][4];
extern s32 lbl_804ACEA8[][4];
extern s32 lbl_804ACEB8[][4];
extern s32 lbl_804ACEC8[][4];
extern s32 lbl_804ACED8[][4];
extern s32 lbl_804ACEE8[][4];
extern s32 lbl_804ACF28[][4];
extern s32 lbl_804ACF68[][4];
extern s32 lbl_804ACF78[][4];
extern s32 lbl_804ACF88[][4];
extern s32 lbl_804ACFC8[][4];
extern s32 lbl_804AD008[][4];
extern s32 lbl_804AD018[][4];
extern s32 lbl_804AD028[][4];
extern s32 lbl_804AD068[][4];
extern s32 lbl_804AD0A8[][4];
extern s32 lbl_804AD0B8[][4];
extern s32 lbl_804AD0C8[][4];
extern s32 lbl_804AD108[][4];
extern s32 lbl_804AD148[][4];
extern s32 lbl_804AD188[][4];

// Both tables are indexed by enemy type (unk_0x250).
const UnkSpriteTables_80472390 lbl_80472390[11] = {
    { lbl_804ACE88, lbl_804ACE98, lbl_804ACDC8, lbl_804ACE48 },
    { lbl_804ABB40, lbl_804ABB50, lbl_804ACDC8, lbl_804ACE48 },
    { lbl_804ABB40, lbl_804ABB50, lbl_804ACDC8, lbl_804ACE48 },
    { lbl_804ACEB8, lbl_804ACEB8, lbl_804ACDC8, lbl_804ACE08 },
    { lbl_804ACEA8, lbl_804ACEB8, lbl_804ACDC8, lbl_804ACE08 },
    { lbl_804ACEC8, lbl_804ACED8, lbl_804ACEE8, lbl_804ACF28 },
    { lbl_804ABB40, lbl_804ABB50, lbl_804ACF88, lbl_804ACFC8 },
    { lbl_804ACF68, lbl_804ACF78, lbl_804ACF88, lbl_804ACFC8 },
    { lbl_804AD008, lbl_804AD018, lbl_804AD028, lbl_804AD068 },
    { lbl_804AD0A8, lbl_804AD0B8, lbl_804AD0C8, lbl_804AD108 },
    { lbl_804ACEA8, lbl_804ACEB8, lbl_804AD148, lbl_804AD188 },
};
const UnkSpriteFile_80472440 lbl_80472440[11] = {
    { 0, 0x516 },
    { 0, 0x4E2 },
    { 0, 0x4F0 },
    { 0, 0x4FE },
    { 0, 0x50A },
    { 1, 0x13A },
    { 0, 0x540 },
    { 0, 0x537 },
    { 0, 0x53B },
    { 1, 0x14C },
    { 0, 0x530 },
};
const char lbl_80472498[] = "enemy_both_sob.bin";
const char lbl_804724AC[] = "enemy_gc_sob.bin";

extern const f32 lbl_805427E4;

void fn_801F06F0(UnkActor_80356A24* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
void fn_80307AC8(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void fn_80356A24(UnkActor_80356A24* self) {
    const char* fileName;
    s32 index;

    if (self->unk_0x230 == 2) {
        return;
    }

    fileName = lbl_804724AC;
    if (lbl_80472440[self->unk_0x250].isBothFile == 1) {
        fileName = lbl_80472498;
    }

    if (self->unk_0x230 == 0 || self->unk_0x230 == 3 || self->unk_0x230 == 4 || self->unk_0x230 == 1) {
        index = lbl_80472440[self->unk_0x250].baseIndex + lbl_80472390[self->unk_0x250].unk_0x8[self->unk_0x248][self->unk_0x238];
    } else {
        index = lbl_80472440[self->unk_0x250].baseIndex + lbl_80472390[self->unk_0x250].unk_0xC[self->unk_0x248][self->unk_0x238];
    }

    fn_801F06F0(self, fileName, index, lbl_805427E4, lbl_805427E4, NULL, 0);
    if (self->unk_0x250 == 5) {
        fn_80307AC8(self->unk_0x198, self->mLayer, &self->mPos, index, 0, 0, -1);
    }
}
