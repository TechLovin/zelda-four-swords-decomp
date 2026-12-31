// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_802008AC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x250]; /* base class, built by fn_801F5AE0 */
    /* 0x254 */ Vec3 unk_0x254[4];
} UnkActor_802008AC;

extern u8 lbl_804AC9A8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_802008AC* fn_802008AC(UnkActor_802008AC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AC9A8;
    fn_80066FFC(self->unk_0x254, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}
