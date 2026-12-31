// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_801BFC4C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x278];
    /* 0x2A8 */ s32 mPlayer;
    /* 0x2AC */ u8 unk_0x2AC[0xC];
    /* 0x2B8 */ Vec2f unk_0x2B8;
    /* 0x2C0 */ Vec2f unk_0x2C0;
} UnkStruct_801BFC4C;

Vec3f* fn_8023E724(s32 player); /* the player's position */

void fn_801BFC4C(UnkStruct_801BFC4C* self) {
    self->unk_0x2B8.x = self->mPos.x;
    self->unk_0x2B8.y = self->mPos.y;
    if (self->mPlayer >= 0) {
        Vec3f* pos = fn_8023E724(self->mPlayer);

        self->unk_0x2C0.x = pos->x;
        self->unk_0x2C0.y = pos->y;
    } else {
        self->unk_0x2C0.x = self->unk_0x024.x;
        self->unk_0x2C0.y = self->unk_0x024.y;
    }
}
