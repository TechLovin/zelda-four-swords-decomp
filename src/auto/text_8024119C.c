/* Functions from 0x8024119C to 0x80241258, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_8024119C {
    /* 0x0000 */ u8 unk_0x0[0x3C4];
    /* 0x03C4 */ u16 unk_0x3C4; // animation
    /* 0x03C6 */ u8 unk_0x3C6[0x11E4 - 0x3C6];
    /* 0x11E4 */ s32 unk_0x11E4;
    /* 0x11E8 */ u8 unk_0x11E8[0x1240 - 0x11E8];
    /* 0x1240 */ s32 unk_0x1240; // state
    /* 0x1244 */ s32 unk_0x1244;
} UnkActor_8024119C;

BOOL fn_8024119C(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 0xC && self->unk_0x11E4 != 0xC;
}

BOOL fn_802411C4(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 0xC;
}

BOOL fn_802411D8(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 0xA;
}

BOOL fn_802411EC(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 1;
}

BOOL fn_80241200(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 1 || (self->unk_0x3C4 >= 0x1BF && self->unk_0x3C4 < 0x1C6);
}

BOOL fn_80241230(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 0xB || self->unk_0x1244 == 0xB;
}

