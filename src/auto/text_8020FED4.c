// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
} UnkRect;

typedef struct Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_80210A30(UnkActor* self, UnkRect* rect);
u8 fn_8030C058(void* self, const UnkRect* rect);

void fn_8020FED4(UnkActor* self) {
    UnkRect rect;

    fn_80210A30(self, &rect);
    rect.left += self->mPos.x;
    rect.top += self->mPos.y;
    rect.right += self->mPos.x;
    rect.bottom += self->mPos.y;
    fn_8030C058(lbl_8053AB10->unk_0x24, &rect);
}
