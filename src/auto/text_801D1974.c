// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct UnkClass_801D1974 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ Vec2f unk_0x2AC[16];
    /* 0x32C */ f32 unk_0x32C;
    /* 0x330 */ f32 unk_0x330;
    /* 0x334 */ f32 unk_0x334;
    /* 0x338 */ s32 unk_0x338;
    /* 0x33C */ s16 unk_0x33C;
} UnkClass_801D1974;

extern void* lbl_804A46F4[]; /* vtable */
extern const f32 lbl_8053F028;

void* fn_801D0F40(void* self); /* base class constructor */
void fn_801546E4(void); /* empty Vec2f constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkClass_801D1974* fn_801D1974(UnkClass_801D1974* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A46F4;
    self->unk_0x2A8 = 0;
    fn_80066FFC(self->unk_0x2AC, fn_801546E4, NULL, sizeof(Vec2f), 16);
    self->unk_0x32C = lbl_8053F028;
    self->unk_0x330 = lbl_8053F028;
    self->unk_0x334 = lbl_8053F028;
    self->unk_0x338 = -1;
    self->unk_0x33C = 0;
    return self;
}
