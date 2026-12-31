/* Functions from 0x8030AC4C to 0x8030AC60, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8030ABFC {
    void* vtable;
} UnkStruct_8030ABFC;

extern u8 lbl_804AA8C8[0x10];            /* vtable */
extern UnkStruct_8030ABFC* lbl_8053AD30; /* global instance */

UnkStruct_8030ABFC* fn_8030AC4C(UnkStruct_8030ABFC* self) {
    self->vtable = lbl_804AA8C8;
    lbl_8053AD30 = self;
    return self;
}
