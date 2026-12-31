// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x170];
    /* 0x00170 */ u8 unk_0x170;
    /* 0x00171 */ u8 unk_0x171;
    /* 0x00172 */ u8 unk_0x172[0x131DF - 0x172];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkStruct_802C18BC {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x14 - 0x8];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 pad_0x018[0x3C - 0x18];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ u8 pad_0x040[0x280 - 0x40];
    /* 0x280 */ s32 mState;
    /* 0x284 */ u8 pad_0x284[0x288 - 0x284];
    /* 0x288 */ s32 mTimer;
} UnkStruct_802C18BC;

extern const f32 lbl_80540C70;
extern const f32 lbl_80540C74;
extern const f32 lbl_80540C78;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
s32 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}
