// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801676A8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x268];
    /* 0x26C */ void* unk_0x26C;
} UnkStruct_801676A8;

extern u8 lbl_804A0668[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_801676A8* fn_801676A8(UnkStruct_801676A8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A0668;
        fn_801EE434(self->unk_0x26C);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
