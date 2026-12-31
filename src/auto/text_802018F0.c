// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor_802018F0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A0]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x2A4 */ Vec3 unk_0x2A4[7];
    /* 0x2F8 */ Vec3 unk_0x2F8[7];
    /* 0x34C */ Vec3 unk_0x34C[7];
} UnkActor_802018F0;

extern void* lbl_804AC600[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_802018F0* fn_802018F0(UnkActor_802018F0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AC600;
    fn_80066FFC(self->unk_0x2A4, fn_8003B2CC, NULL, sizeof(Vec3), 7);
    fn_80066FFC(self->unk_0x2F8, fn_8003B2CC, NULL, sizeof(Vec3), 7);
    fn_80066FFC(self->unk_0x34C, fn_8003B2CC, NULL, sizeof(Vec3), 7);
    return self;
}
