// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80201EBC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x234]; /* base class, built by fn_801F5AE0 */
    /* 0x238 */ Vec3 unk_0x238[4];
} UnkActor_80201EBC;

extern u8 lbl_804A7A68[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80201EBC* fn_80201EBC(UnkActor_80201EBC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A7A68;
    fn_80066FFC(self->unk_0x238, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}
