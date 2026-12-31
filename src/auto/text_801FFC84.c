// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801FFCDC {
    /* 0x00 */ u8 unk_0x00[0x14];
} UnkStruct_801FFCDC; /* built by fn_801FFCDC */

typedef struct UnkActor_801FFC84 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x264]; /* base class, built by fn_801F5AE0 */
    /* 0x268 */ UnkStruct_801FFCDC unk_0x268[4];
} UnkActor_801FFC84;

extern u8 lbl_804ACD70[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_801FFCDC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_801FFC84* fn_801FFC84(UnkActor_801FFC84* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804ACD70;
    fn_80066FFC(self->unk_0x268, fn_801FFCDC, NULL, sizeof(UnkStruct_801FFCDC), 4);
    return self;
}
