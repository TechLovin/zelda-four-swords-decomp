// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804C7E70 {
    /* 0x00 */ u8 unk_0x0[0x50];
    /* 0x50 */ s32 unk_0x50; /* -1 when unset */
} UnkStruct_804C7E70;

typedef struct UnkActor_801C53F8 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; /* flags */
} UnkActor_801C53F8;

UnkStruct_804C7E70* fn_801C0D70(void); /* returns the lbl_804C7E70 singleton */
void fn_801C12B8(UnkStruct_804C7E70* self);

static inline u8 UnkStruct_804C7E70_IsSet(UnkStruct_804C7E70* self) {
    return self->unk_0x50 >= 0 ? TRUE : FALSE;
}

void fn_801C53F8(UnkActor_801C53F8* self) {
    if (!UnkStruct_804C7E70_IsSet(fn_801C0D70()) && (self->unk_0x230 & 0x2000)) {
        fn_801C12B8(fn_801C0D70());
    }
}
