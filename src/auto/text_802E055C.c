// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802E055C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x88];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ u32 unk_0x230;
} UnkStruct_802E055C;

void* fn_802D6A9C(void);
void fn_802D77E4(void* self, s32 index, u16 value);

static inline u32 getParamType(UnkStruct_802E055C* self) {
    return self->unk_0x090 >> 27;
}

void fn_802E055C(UnkStruct_802E055C* self) {
    fn_802D77E4(fn_802D6A9C(), self->unk_0x004, self->unk_0x090);
    self->unk_0x230 = (u8)(self->unk_0x090 >> 27);
}
