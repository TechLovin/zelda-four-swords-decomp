// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xE8];
    /* 0x0E8 */ s32 unk_0x0E8;
    /* 0x0EC */ u8 unk_0x0EC[0x190 - 0xEC];
    /* 0x190 */ s32 unk_0x190;
} UnkActor;

extern const u32 lbl_80469F38[16];

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void playTableSound(UnkActor* self, s32 index) {
    if (index > 0) {
        fn_801F0E34(self, lbl_80469F38[index - 1], 0);
    }
}

void fn_801F4694(UnkActor* self) {
    s32 index = self->unk_0x190;

    if (index > 0) {
        fn_801F0E34(self, lbl_80469F38[index - 1], 0);
    }
    if (self->unk_0x0E8 == 0) {
        fn_801F0E34(self, 0x40002, 0);
    }
}
