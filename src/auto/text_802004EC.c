// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80200544 {
    /* 0x00 */ u8 unk_0x00[0x14];
} UnkStruct_80200544; /* built by fn_80200544 */

typedef struct UnkActor_802004EC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x278]; /* base class, built by fn_801F5AE0 */
    /* 0x27C */ UnkStruct_80200544 unk_0x27C[4];
} UnkActor_802004EC;

extern u8 lbl_804AA350[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_80200544(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_802004EC* fn_802004EC(UnkActor_802004EC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AA350;
    fn_80066FFC(self->unk_0x27C, fn_80200544, NULL, sizeof(UnkStruct_80200544), 4);
    return self;
}
