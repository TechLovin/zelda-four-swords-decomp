/* Functions from 0x803099FC to 0x80309A9C, found by decomp-toolkit. */
#include "common.h"

#define PORT_NONE (-999) /* what fn_8030AAF4 returns for an invalid player */

/* object at lbl_8053AD30 (see text_8030AAF4.c); the arrays hold one entry per port */
typedef struct UnkStruct_8030ABFC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[0x80];
    /* 0x84 */ u32 unk_0x84[4];
    /* 0x94 */ u32 unk_0x94[4];
    /* 0xA4 */ u32 unk_0xA4[4];
    /* 0xB4 */ u32 unk_0xB4[4];
    /* 0xC4 */ u8 unk_0xC4[0x22];
    /* 0xE6 */ u8 unk_0xE6[4];
} UnkStruct_8030ABFC;

void fn_803099FC(void) {

}

BOOL fn_80309A00(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return FALSE;
    }
    return self->unk_0xB4[port] >= 1;
}

u8 fn_80309A38(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0xE6[port];
}

u32 fn_80309A54(UnkStruct_8030ABFC* self, s32 port, u32 mask) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0x94[port] & mask;
}

u32 fn_80309A78(UnkStruct_8030ABFC* self, s32 port, u32 mask) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0x84[port] & mask;
}

