/* Functions from 0x80249068 to 0x802490A8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x11F0];
    /* 0x11F0 */ s32 unk_0x11F0;
    /* 0x11F4 */ u8 unk_0x11F4[0x121F - 0x11F4];
    /* 0x121F */ u8 unk_0x121F;
} UnkActor;

u8 fn_80249068(UnkActor* self) {
    return self->unk_0x121F;
}

void fn_80249070(UnkActor* self) {
    if (self->unk_0x121F == 1) {
        self->unk_0x121F = 0;
        if (self->unk_0x11F0 < 5) {
            self->unk_0x11F0 = 5;
        }
    }
}

void fn_8024909C(UnkActor* self) {
    self->unk_0x121F = 1;
}

