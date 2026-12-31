// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8012D848 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, destroyed by dtor_801F593C */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ void* unk_0x23C;
} UnkClass_8012D848;

extern void* lbl_8049E7F0[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkClass_8012D848* fn_8012D7D4(UnkClass_8012D848* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049E7F0;
        fn_801EE434(self->unk_0x23C);
        self->unk_0x23C = NULL;
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
