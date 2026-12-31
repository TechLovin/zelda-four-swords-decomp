// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_802007A0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x284]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x288 */ Vec3 unk_0x288[4];
} UnkActor_802007A0;

extern u8 lbl_804A35AC[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_802007A0* fn_802007A0(UnkActor_802007A0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A35AC;
    fn_80066FFC(self->unk_0x288, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}
