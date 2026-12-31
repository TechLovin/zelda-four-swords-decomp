// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x8[0xC];
    /* 0x14 */ f32 unk_0x14;
} UnkActor;

extern const f32 lbl_8053EC14; // 16.0f

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
u8 fn_801CE9F8(UnkActor* self);
u8 fn_801CEA60(UnkActor* self);

void fn_801BB844(UnkActor* self) {
    s32 layer = self->mLayer;

    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 0 && self->unk_0x14 > lbl_8053EC14) {
        fn_801CEA60(self);
    } else {
        fn_801CE9F8(self);
    }
}
