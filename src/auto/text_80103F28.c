// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_80103F28 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x25C];
    /* 0x260 */ void* unk_0x260;
} UnkStruct_80103F28;

#pragma exceptions on

extern u8 lbl_8049CA40[]; /* vtable */
void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
UnkStruct_80103F28* fn_80103F28(UnkStruct_80103F28* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049CA40;
        if (self->unk_0x260 != NULL) {
            fn_801EE434(self->unk_0x260);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
