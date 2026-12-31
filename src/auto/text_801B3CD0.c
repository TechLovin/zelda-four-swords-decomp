// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801B3CD0 {
    /* 0x00 */ void* vtable;
} UnkClass_801B3CD0;

extern u8 lbl_804A3698[];
extern u8 lbl_8053ABE8;
extern u8 lbl_8053ABF0;

void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* ptr);

UnkClass_801B3CD0* fn_801B3CD0(UnkClass_801B3CD0* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804A3698;
        lbl_8053ABE8 = 0;
        lbl_8053ABF0 = 0;
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
