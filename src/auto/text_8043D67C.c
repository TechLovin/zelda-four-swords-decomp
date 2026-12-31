// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8043D67C {
    u8 pad_0x00[0xDE];
    u8 unk_0xDE;
    u8 pad_0xDF[0xE8 - 0xDF];
    u32 unk_0xE8;
    u8 pad_0xEC[0xFC - 0xEC];
    s32 unk_0xFC;
    s32 unk_0x100;
    u8 pad_0x104[0x10A - 0x104];
    u8 unk_0x10A;
} UnkStruct_8043D67C;

void* fn_802D6A9C(void);
u8 fn_802D46D8(void* scene, s32 player, u32 index, u8 set);
char* fn_80383E2C(s32 index, char* code);
void fn_80458880(void* self, u32 arg1, s8 arg2);

extern void* lbl_8053AF80;

static inline BOOL isFlagSet(UnkStruct_8043D67C* self, u8 mask) {
    BOOL isSet = (self->unk_0xDE & mask) != 0;
    return isSet;
}

static inline void setFlag(UnkStruct_8043D67C* self, u8 mask) {
    self->unk_0xDE |= mask;
}

BOOL fn_8043D67C(UnkStruct_8043D67C* self, u32 messageIndex, s32 player, s32 arg3) {
    char code;

    if (self->unk_0x10A != 0) {
        return FALSE;
    }

    if (messageIndex == 0x199) {
        if (fn_802D46D8(fn_802D6A9C(), 0, messageIndex, 0) == 1) {
            return FALSE;
        }
        fn_802D46D8(fn_802D6A9C(), 0, messageIndex, 1);
    } else if (messageIndex == 0x1B5) {
        if (isFlagSet(self, 1 << player)) {
            return FALSE;
        }
        setFlag(self, 1 << player);
    }

    fn_80383E2C(messageIndex, &code);
    switch (code) {
    case 42:
        if (fn_802D46D8(fn_802D6A9C(), 0, messageIndex, 0) == 1) {
            return FALSE;
        }
        fn_802D46D8(fn_802D6A9C(), 0, messageIndex, 1);
        break;
    }

    self->unk_0x10A = 1;
    self->unk_0xFC = player + 1;
    self->unk_0xE8 = messageIndex;
    self->unk_0x100 = arg3;

    switch (messageIndex) {
    case 0x18F:
    case 0x190:
    case 0x195:
    case 0x196:
    case 0x197:
    case 0x198:
    case 0x1A8:
        fn_80458880(lbl_8053AF80, 0x40, -1);
        break;
    case 0x23F:
        break;
    default:
        fn_80458880(lbl_8053AF80, 0x39, -1);
        break;
    }

    return TRUE;
}
