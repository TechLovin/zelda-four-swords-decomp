// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80164118 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x264];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x7C];
    /* 0x2E8 */ void* unk_0x2E8;
} UnkStruct_80164118;

extern u8 lbl_804A0440[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_8022ADCC(void);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

UnkStruct_80164118* fn_80164118(UnkStruct_80164118* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A0440;
        fn_801EE434(self->unk_0x2E8);
        if (self->unk_0x268 == 2) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
