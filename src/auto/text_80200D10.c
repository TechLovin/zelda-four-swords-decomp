// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80200D10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x27C]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x280 */ Vec3 unk_0x280[4];
} UnkActor_80200D10;

extern u8 lbl_804A2FB0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80200D10* fn_80200D10(UnkActor_80200D10* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A2FB0;
    fn_80066FFC(self->unk_0x280, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}
