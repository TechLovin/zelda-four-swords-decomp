// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x218];
    /* 0x230 */ u32 unk_0x230; /* flags */
} UnkActor;

extern const f32 lbl_8053EFC4; // 0.0f

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);

static inline BOOL UnkActor_isGrounded(UnkActor* self, s32 layer) {
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
        return (self->unk_0x230 & 0x18) != 0;
    }
    return self->unk_0x14 <= lbl_8053EFC4 ? TRUE : FALSE;
}

BOOL fn_801D0DD4(UnkActor* self) {
    if (isUnk131DF(self->mLayer) != 0) {
        return (self->unk_0x230 & 0x18) != 0;
    }
    return self->unk_0x14 <= lbl_8053EFC4 ? TRUE : FALSE;
}
