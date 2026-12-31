/* Functions from 0x8026F9E8 to 0x8026F9FC, found by decomp-toolkit. */
#include "common.h"

/* Same class as UnkStruct_8026F998 in text_8026F998.c, which has its destructor */
typedef struct UnkStruct_8026F998 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x4;
} UnkStruct_8026F998;

extern u8 lbl_804A71A8[0xC]; /* vtable */

UnkStruct_8026F998* fn_8026F9E8(UnkStruct_8026F998* self, s32 arg1) {
    self->vtable = lbl_804A71A8;
    self->unk_0x4 = arg1;
    return self;
}
