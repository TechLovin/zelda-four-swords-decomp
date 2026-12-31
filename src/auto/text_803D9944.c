// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_803D9944 {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x78];
    /* 0x090 */ s32 unk_0x090;
    /* 0x094 */ u8 pad_0x094[0x104];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0xAC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x10];
    /* 0x260 */ Vec3f mPlayerPos[4];
} UnkStruct_803D9944;

s32 fn_80237060(s32 index);
s32 fn_8023DE58(s32 player); /* the player's layer */
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline void UnkStruct_803D9944_drawForPlayer(UnkStruct_803D9944* self, s32 player, s32 frame) {
    s32 layer = fn_8023DE58(player);

    fn_803075AC(player - 0x22B, layer, &self->mPos, frame, 0, 2, -1, 1, 0, 1);
}

void fn_803D9944(UnkStruct_803D9944* self) {
    s32 frame;
    s32 layer;
    s32 base;
    s32 i;
    f32 x;
    f32 y;
    f32 z;

    if (self->unk_0x248 != 0) {
        return;
    }

    base = 0x34C;
    if (fn_80237060(0) >= 2) {
        base = 0x364;
    }

    if (self->unk_0x090 == 0) {
        x = self->mPos.x;
        y = self->mPos.y;
        z = self->mPos.z;
        for (i = 0; i < 4; i++) {
            if (fn_8023DE58(i) >= 8) {
                self->mPos.x = self->mPlayerPos[i].x;
                self->mPos.y = self->mPlayerPos[i].y;
                self->mPos.z = self->mPlayerPos[i].z;
                frame = base + self->unk_0x24C;
                layer = fn_8023DE58(i);
                fn_803075AC(i - 0x22B, layer, &self->mPos, frame, 0, 2, -1, 1, 0, 1);
            }
        }
        self->mPos.x = x;
        self->mPos.y = y;
        self->mPos.z = z;
    } else {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, base + self->unk_0x24C, 0, 2, -1, 1, 0, 1);
    }
}
