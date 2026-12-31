// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804C7E70 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ s32 unk_0xC;      /* number of ids */
    /* 0x10 */ s32 unk_0x10[16]; /* actor ids */
    /* 0x50 */ s32 unk_0x50;     /* -1 when unset */
} UnkStruct_804C7E70;

typedef struct UnkActor_801C12B8 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; /* flags */
} UnkActor_801C12B8;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);

/* Flags a randomly chosen actor of the list. */
void fn_801C12B8(UnkStruct_804C7E70* self) {
    s32 id = self->unk_0x10[fn_801CD664(self->unk_0xC)];
    UnkActor_801C12B8* actor = fn_801F666C(fn_801F856C(), id);

    if (actor != NULL) {
        actor->unk_0x230 |= 0x10000;
    }
}
