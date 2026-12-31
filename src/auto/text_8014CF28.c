// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Constructed by fn_80203D1C */
typedef struct UnkStruct_8014CF28 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x290 - 0x4];
    /* 0x290 */ void* unk_0x290[3];
} UnkStruct_8014CF28;

extern u8 lbl_8049F784[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_8014CF28* fn_8014CF28(UnkStruct_8014CF28* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_8049F784;
        for (i = 0; i < 3; i++) {
            fn_801EE434(self->unk_0x290[i]);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
