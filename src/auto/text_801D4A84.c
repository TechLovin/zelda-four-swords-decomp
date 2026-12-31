// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80217CD8 {
    /* 0x00 */ void* mEmitter1;
    /* 0x04 */ void* mEmitter2;
    /* 0x08 */ u8 unk_0x08[0x10];
    /* 0x18 */ void* mActor;
} UnkStruct_80217CD8; // size 0x1C

typedef struct UnkActor_801D4A84 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x108 - 0x8];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ u8 unk_0x24C[0x448 - 0x24C];
    /* 0x448 */ UnkStruct_80217CD8 unk_0x448;
} UnkActor_801D4A84;

u8 fn_801CD2F8(s32 index);
void fn_801D5D84(UnkActor_801D4A84* self, s32 state);
void fn_801E4D74(UnkActor_801D4A84* self);
void fn_80217CD8(UnkStruct_80217CD8* self);

static inline BOOL isFlag(const UnkActor_801D4A84* self, u32 flag) {
    return (self->unk_0x230 & flag) != 0;
}

static inline void offFlag(UnkActor_801D4A84* self, u32 flag) {
    self->unk_0x230 &= ~flag;
}

void fn_801D4A84(UnkActor_801D4A84* self) {
    if (self->unk_0x248 == 5) {
        fn_801E4D74(self);
    }

    if (self->unk_0x230 & 0x8000) {
        self->unk_0x230 &= ~0x8000;
        if (fn_801CD2F8(self->mLayer)) {
            fn_801D5D84(self, 21);
        } else {
            fn_801D5D84(self, 23);
        }
    } else if (self->unk_0x248 == 11) {
        if (fn_801CD2F8(self->mLayer)) {
            fn_801D5D84(self, 15);
        } else {
            fn_80217CD8(&self->unk_0x448);
            fn_801D5D84(self, 12);
        }
    } else if (fn_801CD2F8(self->mLayer)) {
        switch (self->unk_0x248) {
            case 15:
            case 16:
            case 18:
            case 19:
            case 20:
                fn_801D5D84(self, 10);
                break;
            case 17:
                break;
        }
    } else if (self->unk_0x108 > 0 && self->unk_0x248 != 23) {
        fn_80217CD8(&self->unk_0x448);
    }
}
