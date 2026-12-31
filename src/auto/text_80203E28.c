// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80203E28 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2BC]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x2C0 */ Vec3 unk_0x2C0[10];
    /* 0x338 */ u8 unk_0x338[0xA0];
    /* 0x3D8 */ Vec3 unk_0x3D8[80];
} UnkActor_80203E28;

extern u8 lbl_8049F6C8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80203E28* fn_80203E28(UnkActor_80203E28* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049F6C8;
    fn_80066FFC(self->unk_0x2C0, fn_8003B2CC, NULL, sizeof(Vec3), 10);
    fn_80066FFC(self->unk_0x3D8, fn_8003B2CC, NULL, sizeof(Vec3), 80);
    return self;
}
