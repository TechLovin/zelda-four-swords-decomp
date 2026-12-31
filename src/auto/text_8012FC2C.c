// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_8012FC2C {
    /* 0x000 */ u8 pad_0x000[0x1A0];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 pad_0x1A4[0x8C];
    /* 0x230 */ u32 unk_0x230; /* direction bits, tested against the signs of fn_8012FC2C's arg1 */
} UnkActor_8012FC2C;

#pragma exceptions on
void* fn_801F856C(void); /* actor manager */
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F666C(void* manager, s32 id);

s32 fn_8012FC2C(UnkActor_8012FC2C* self, s32* arg1) {
    UnkActor_8012FC2C* actor;
    u32 flags;
    s32 id = fn_801F7A08(fn_801F856C(), 'OPGL');

    if (id < 0) {
        return 1;
    }
    actor = fn_801F666C(fn_801F856C(), id);
    if (actor == NULL) {
        return 1;
    }
    if (actor->mType != 'OPGL') {
        return 1;
    }
    flags = self->unk_0x230;
    if ((flags & 1) && arg1[0] <= 0) {
        return 1;
    }
    if (((flags >> 1) & 1) && arg1[0] >= 0) {
        return 1;
    }
    if (((flags >> 2) & 1) && arg1[1] <= 0) {
        return 1;
    }
    if (((flags >> 3) & 1) && arg1[1] >= 0) {
        return 1;
    }
    return 0;
}
