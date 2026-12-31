// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    u8 unk_0x0[0x94];
    u16 unk_0x94;
    u8 unk_0x96[0x2A8 - 0x96];
    s32 unk_0x2A8;
} UnkStruct_80209FBC;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_802075D8(void* self, u16 arg1);
void fn_801F4F28(void* self);

void fn_80209FBC(UnkStruct_80209FBC* self) {
    void* obj = fn_801F666C(fn_801F856C(), self->unk_0x2A8);

    if (obj != NULL) {
        fn_802075D8(obj, self->unk_0x94);
    }
    fn_801F4F28(self);
}
