// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8030ABFC {
    void* vtable;
} UnkStruct_8030ABFC;

extern u8 lbl_804AA8C8[0x10];             /* vtable */
extern UnkStruct_8030ABFC* lbl_8053AD30; /* global instance */

void dtor_80084580(void* ptr);

UnkStruct_8030ABFC* fn_8030ABFC(UnkStruct_8030ABFC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AA8C8;
        lbl_8053AD30 = NULL;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
