// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x198];
    /* 0x198 */ s32 unk_0x198;
} UnkActor;

extern const f32 lbl_8053F748;

void* fn_801F856C(void);
s32 fn_801F7F58(void* manager, UnkActor* actor, u32* types, s32 id, f32 range);

s32 fn_801F26CC(UnkActor* self, u32* types) {
    return fn_801F7F58(fn_801F856C(), self, types, self->unk_0x198, lbl_8053F748);
}
