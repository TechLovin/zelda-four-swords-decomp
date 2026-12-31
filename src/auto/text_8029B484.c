// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkClass_8029B484 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2F8]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x2FC */ void* unk_0x2FC[2][2];
    /* 0x30C */ u8 unk_0x30C[4];
    /* 0x310 */ void* unk_0x310[4];
} UnkClass_8029B484;

extern void* lbl_804A7AE0[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

UnkClass_8029B484* fn_8029B484(UnkClass_8029B484* self, s16 shouldDelete) {
    s32 i;
    s32 j;
    s32 k;

    if (self != NULL) {
        self->vtable = lbl_804A7AE0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                fn_801EE434(self->unk_0x2FC[i][j]);
            }
        }
        for (k = 0; k < 4; k++) {
            fn_801EE434(self->unk_0x310[k]);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
