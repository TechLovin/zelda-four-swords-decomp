// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_8020231C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x290]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x294 */ Vec3 unk_0x294[4];
    /* 0x2C4 */ Vec3 unk_0x2C4[4];
} UnkActor_8020231C;

extern u8 lbl_804A1630[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_8020231C* fn_8020231C(UnkActor_8020231C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A1630;
    fn_80066FFC(self->unk_0x294, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x2C4, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}
