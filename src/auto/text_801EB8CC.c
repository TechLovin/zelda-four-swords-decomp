// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject {
    u8 unk_0x0[0x34];
    void* unk_0x34[7];
    void* unk_0x50;
} UnkObject;

void fn_801EE434(void* arg0);
void dtor_80084580(void* ptr); /* operator delete */

UnkObject* dtor_801EB8CC(UnkObject* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        for (i = 0; i < 7; i++) {
            fn_801EE434(self->unk_0x34[i]);
        }
        fn_801EE434(self->unk_0x50);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
