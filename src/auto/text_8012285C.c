// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8012285C {
    u8 pad_0x0[0x344];
    s32 unk_0x344;
} UnkActor_8012285C;

s32 fn_8022EA0C(s32 index);

static inline BOOL isValidPlayerIndex(s32 index) {
    return index >= 0 && index < 4;
}

s32 fn_8012285C(UnkActor_8012285C* self) {
    s32 index = self->unk_0x344;
    s32 result;

    if (index < 0 || index >= 4) {
        result = -1;
    } else {
        result = fn_8022EA0C(index);
    }
    return result;
}
