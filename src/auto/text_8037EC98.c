// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022F340(s32 index);
u8 fn_802300EC(s32 index);
u8 fn_802308E0(s32 index);
s32 fn_80230AD4(s32 index);
u8 fn_8023F264(s32 index);

#pragma cplusplus on
static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}

static inline s32 remapIndex(s32 index) {
    if (isRemapped()) {
        s32 remapped = fn_8022F340(index);
        if (remapped >= 0 && remapped < 4) {
            return remapped;
        }
    }
    return index;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_8037EC98(s32 index, u16 flags) {
    s32 players[4];
    s32 activeCount;
    s32 readyCount;
    s32 i;

    index = remapIndex(index);
    if ((flags & 4) || (flags & 2)) {
        return 1;
    }
    if (lbl_8053AAF8->unk_0x7E == 1) {
        return fn_802308E0(index);
    }

    activeCount = 0;
    readyCount = 0;
    for (i = 0; i < 4; i++) {
        players[i] = -1;
        if (fn_8023F264(i) == 1) {
            players[i] = i;
            activeCount++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (players[i] >= 0 && fn_802300EC(players[i]) == 1) {
            readyCount++;
        }
    }
    if (activeCount != readyCount) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (players[i] >= 0) {
            fn_80230AD4(players[i]);
        }
    }
    return 1;
}
#pragma cplusplus reset
