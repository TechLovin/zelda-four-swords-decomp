// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8012E6EC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x23C];
    /* 0x240 */ void* unk_0x240;
    /* 0x244 */ void* unk_0x244;
} UnkStruct_8012E6EC;

extern u8 lbl_8049E8A0[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_8012E6EC* fn_8012E6EC(UnkStruct_8012E6EC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049E8A0;
        if (self->unk_0x240 != NULL) {
            fn_801EE434(self->unk_0x240);
            self->unk_0x240 = NULL;
        }
        if (self->unk_0x244 != NULL) {
            fn_801EE434(self->unk_0x244);
            self->unk_0x244 = NULL;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
