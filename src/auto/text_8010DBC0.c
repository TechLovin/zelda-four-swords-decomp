// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkAnim UnkAnim;

typedef struct UnkActor_8010DBC0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u8 mAnim[1]; /* UnkAnim, size unknown here */
} UnkActor_8010DBC0;

void fn_801D1C18(UnkAnim* anim);
void fn_801F5930(void);
void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);

void fn_8010DBC0(UnkActor_8010DBC0* self) {
    UnkRect rect;

    fn_801F5930();
    rect.left = self->unk_0x060.left;
    rect.top = self->unk_0x060.top;
    rect.right = self->unk_0x060.right;
    rect.bottom = self->unk_0x060.bottom;
    rect.left += self->mPosX;
    rect.top += self->mPosY;
    rect.right += self->mPosX;
    rect.bottom += self->mPosY;
    fn_80239914(&rect, self->unk_0x004, self->unk_0x198);
    fn_801D1C18((UnkAnim*)self->mAnim);
}
