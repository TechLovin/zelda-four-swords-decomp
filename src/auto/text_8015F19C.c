// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8015F19C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x264 - 0x4];
    /* 0x264 */ void* unk_0x264[4];
} UnkStruct_8015F19C;

extern u8 lbl_804A0330[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_8015F19C* fn_8015F19C(UnkStruct_8015F19C* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A0330;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x264[i]);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
