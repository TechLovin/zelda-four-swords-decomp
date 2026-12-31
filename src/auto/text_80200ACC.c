// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_80200ACC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x258]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x25C */ Vec3 unk_0x25C[6];
    /* 0x2A4 */ u8 unk_0x2A4[0x24];
    /* 0x2C8 */ Vec3 unk_0x2C8[4];
    /* 0x2F8 */ Vec3 unk_0x2F8[4];
    /* 0x328 */ u8 unk_0x328[0x90];
    /* 0x3B8 */ Vec3 unk_0x3B8[4];
} UnkActor_80200ACC;

extern void* lbl_8049E770[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80200ACC* fn_80200ACC(UnkActor_80200ACC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049E770;
    fn_80066FFC(self->unk_0x25C, fn_8003B2CC, NULL, sizeof(Vec3), 6);
    fn_80066FFC(self->unk_0x2C8, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x2F8, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x3B8, fn_8003B2CC, NULL, sizeof(Vec3), 4);
    return self;
}
