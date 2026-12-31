// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_80323708 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2C0];
    /* 0x2C4 */ void* unk_0x2C4;
    /* 0x2C8 */ void* unk_0x2C8;
} UnkStruct_80323708;

#pragma exceptions on

extern u8 lbl_804AB308[]; /* vtable */
void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
UnkStruct_80323708* fn_80323708(UnkStruct_80323708* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AB308;
        fn_801EE434(self->unk_0x2C4);
        fn_801EE434(self->unk_0x2C8);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
