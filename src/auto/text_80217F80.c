// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80217F80 {
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ void* unk_0x0C;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* unk_0x14;
} UnkStruct_80217F80;

void dtor_80084580(void* ptr); /* operator delete */
void fn_801EE434(void* arg0);

UnkStruct_80217F80* dtor_80217F80(UnkStruct_80217F80* self, s16 shouldDelete) {
    if (self != NULL) {
        fn_801EE434(self->unk_0x00);
        fn_801EE434(self->unk_0x04);
        self->unk_0x00 = NULL;
        self->unk_0x04 = NULL;
        fn_801EE434(self->unk_0x08);
        fn_801EE434(self->unk_0x0C);
        self->unk_0x08 = NULL;
        self->unk_0x0C = NULL;
        fn_801EE434(self->unk_0x10);
        fn_801EE434(self->unk_0x14);
        self->unk_0x10 = NULL;
        self->unk_0x14 = NULL;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
