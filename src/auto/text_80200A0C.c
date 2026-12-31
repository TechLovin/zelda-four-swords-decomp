// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80200A84 {
    /* 0x00 */ u8 unk_0x0[0x18];
} UnkStruct_80200A84;

typedef struct UnkStruct_80200A80 {
    /* 0x00 */ u8 unk_0x0[0x14];
} UnkStruct_80200A80;

typedef struct UnkActor_80200A0C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x25C]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x260 */ UnkStruct_80200A84 unk_0x260[8];
    /* 0x320 */ UnkStruct_80200A80 unk_0x320[4];
} UnkActor_80200A0C;

extern u8 lbl_804AC950[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_80200A80(void); /* UnkStruct_80200A80 constructor */
void fn_80200A84(void); /* UnkStruct_80200A84 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80200A0C* fn_80200A0C(UnkActor_80200A0C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AC950;
    fn_80066FFC(self->unk_0x260, fn_80200A84, NULL, sizeof(UnkStruct_80200A84), 8);
    fn_80066FFC(self->unk_0x320, fn_80200A80, NULL, sizeof(UnkStruct_80200A80), 4);
    return self;
}
