// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ UnkVec3 mPos;
    /* 0x018 */ u8 unk_0x18[0x1AC - 0x18];
    /* 0x1AC */ UnkVec3 unk_0x1AC[1]; // target positions, count unknown
    /* 0x1B8 */ u8 unk_0x1B8[0x33C - 0x1B8];
    /* 0x33C */ s16 unk_0x33C; // angle
    /* 0x33E */ u8 unk_0x33E[0x590 - 0x33E];
    /* 0x590 */ s32 unk_0x590; // target index
} UnkActor;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
u8 fn_801CC9F8(UnkVec3* pos, s32 layer);
s32 fn_801D0280(UnkActor* self, s32 idx);

void fn_801C6784(UnkActor* self) {
    s32 layer = self->mLayer;

    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 && !fn_801CC9F8(&self->mPos, self->mLayer)) {
        const UnkVec3* target = &self->unk_0x1AC[self->unk_0x590];

        if (self->mPos.x < target->x) {
            self->unk_0x33C = 0x4000;
        } else {
            self->unk_0x33C = -0x4000;
        }
    } else {
        self->unk_0x33C = fn_801D0280(self, self->unk_0x590);
    }
}
