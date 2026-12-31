// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct UnkActor_802019BC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2D8]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x2DC */ Vec2f unk_0x2DC[4];
} UnkActor_802019BC;

extern u8 lbl_804A7AE0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void fn_801546E4(void); /* empty Vec2f constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_802019BC* fn_802019BC(UnkActor_802019BC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A7AE0;
    fn_80066FFC(self->unk_0x2DC, fn_801546E4, NULL, sizeof(Vec2f), 4);
    return self;
}
