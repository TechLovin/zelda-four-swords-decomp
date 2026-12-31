// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x348];
    /* 0x348 */ f32 unk_0x348;
    /* 0x34C */ u8 unk_0x34C[0x3B4 - 0x34C];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x436 - 0x3B8];
    /* 0x436 */ u8 unk_0x436;
    /* 0x437 */ u8 unk_0x437[0x458 - 0x437];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0xBF4 - 0x459];
    /* 0xBF4 */ s32 unk_0xBF4;
} UnkActor;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

extern const f32 lbl_8054028C; /* 0.0f */

UnkScene* fn_802D6A9C(void);
void fn_8024F0E8(UnkActor* actor, s32 arg1);

void fn_8027CAA8(UnkActor* self) {
    s32 layer;

    self->unk_0x458 = 0;
    self->unk_0x436 = 1;
    layer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
        self->unk_0x348 = lbl_8054028C;
    }
    self->unk_0xBF4 = 8;
    fn_8024F0E8(self, 0x1000B);
}
