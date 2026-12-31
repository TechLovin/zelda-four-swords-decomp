// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define PORT_NONE (-999) /* what fn_8030AAF4 returns for an invalid player */

/* object at lbl_8053AD30 (see text_8030AAF4.c); the arrays hold one entry per port */
typedef struct UnkStruct_8030ABFC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 unk_0x4[4];
    /* 0x14 */ u32 unk_0x14[4];
    /* 0x24 */ u32 unk_0x24[4];
    /* 0x34 */ u32 unk_0x34[4];
} UnkStruct_8030ABFC;

extern void* lbl_8053AAF8;

s32 fn_80138A30(void* arg0);

/* same as fn_8030AAF4 */
static inline s32 getPlayerPort(s32 player) {
    if (player == 0) {
        return 0;
    }
    if (player == 1) {
        return 1;
    }
    if (player == 2) {
        return 2;
    }
    if (player == 3) {
        return 3;
    }
    return PORT_NONE;
}

/* same as fn_80309D48 */
static inline u32 getPortButtons(UnkStruct_8030ABFC* self, s32 port, u32 mask) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0x34[port] & mask;
}

u32 fn_80309A9C(UnkStruct_8030ABFC* self, u32 mask, s32 playerCount) {
    s32 count = playerCount == -1 ? fn_80138A30(lbl_8053AAF8) : playerCount;
    s32 i;

    for (i = 0; i < count; i++) {
        u32 buttons = getPortButtons(self, getPlayerPort(i), mask);
        if (buttons != 0) {
            return buttons;
        }
    }
    return 0;
}
