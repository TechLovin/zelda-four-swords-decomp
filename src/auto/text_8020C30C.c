// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor_8020C30C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x228];
    /* 0x230 */ u32 unk_0x230;
} UnkActor_8020C30C;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
void fn_801CE32C(UnkActor_8020C30C* self);
void fn_801CE5D4(UnkActor_8020C30C* self);

void fn_8020C30C(UnkActor_8020C30C* self) {
    if ((self->unk_0x230 & 7) == 0) {
        fn_801CE32C(self);
    } else {
        s32 layer = self->mLayer;

        if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
            fn_801CE5D4(self);
        }
    }
}
