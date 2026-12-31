/* Functions from 0x802848F0 to 0x80284978, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x10];
    /* 0x0010 */ f32 unk_0x10;
    /* 0x0014 */ u8 unk_0x14[0x3FD - 0x14];
    /* 0x03FD */ u8 unk_0x3FD;
    /* 0x03FE */ u8 unk_0x3FE;
    /* 0x03FF */ u8 unk_0x3FF[0x43F - 0x3FF];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440[0x458 - 0x440];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xCE8 - 0x459];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xDA4 - 0xCE9];
    /* 0x0DA4 */ s32 unk_0xDA4;
    /* 0x0DA8 */ u8 unk_0xDA8[0x1248 - 0xDA8];
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_80540360;
void fn_802848F0(UnkActor* self) {
    self->unk_0x124D = 1;
    self->unk_0xCE8 = 0;
    self->unk_0x458 = 0;
    if (self->unk_0x43F == 0) {
        self->unk_0x10 = lbl_80540360;
    }
    if (self->unk_0x1248 == 0x4A) {
        self->unk_0x3FD = 1;
    } else if (self->unk_0x1248 == 0x4B) {
        self->unk_0x3FD = 2;
    } else if (self->unk_0x1248 == 0xB) {
        self->unk_0x3FD = 3;
    } else {
        self->unk_0x3FD = 0;
    }
    self->unk_0x3FE = 0;
}

void fn_8028496C(UnkActor* self) {
    self->unk_0xDA4 = -1;
}
