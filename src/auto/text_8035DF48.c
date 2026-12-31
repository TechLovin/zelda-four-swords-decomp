// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8035DF48 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x108];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x113];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C; /* id of another actor */
} UnkActor_8035DF48;

extern const f32 lbl_80542988; /* 1966.0f */
extern const f32 lbl_8054298C; /* 0.23f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_8035C15C(UnkActor_8035DF48* self, s32 sequence);
void fn_8035C1C4(UnkActor_8035DF48* self, s32 sequence, s32 arg2);

void fn_8035DF48(UnkActor_8035DF48* self) {
    if (self->unk_0x010 < lbl_80542988) {
        if (fn_8035C15C(self, 6) == TRUE) {
            fn_8035C1C4(self, 6, 0x9B);
        }
        self->unk_0x010 += lbl_8054298C;
    } else {
        UnkActor_8035DF48* target = fn_801F666C(fn_801F856C(), self->unk_0x23C);
        if (target != NULL) {
            target->unk_0x230 = 7;
            target->unk_0x234 = 0;
        }
        self->unk_0x11C = 0;
    }
}
