// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801C2414 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9;
    /* 0x2AA */ s16 unk_0x2AA;
    /* 0x2AC */ s16 unk_0x2AC;
    /* 0x2B0 */ void* unk_0x2B0;    /* effect */
    /* 0x2B4 */ void* unk_0x2B4[3]; /* effects */
    /* 0x2C0 */ void* unk_0x2C0[5]; /* effects */
    /* 0x2D4 */ void* unk_0x2D4;
    /* 0x2D8 */ u8 unk_0x2D8[4][0x48]; /* built by fn_8021C5B0 */
    /* 0x3F8 */ u8 unk_0x3F8[0x40];    /* built by fn_8021FB44 */
} UnkClass_801C2414;

extern void* lbl_804A4310[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */
void* fn_8021C5B0(void* self);
void fn_8021FB44(void* self);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkClass_801C2414* fn_801C2414(UnkClass_801C2414* self) {
    s32 i;

    fn_801D0F40(self);
    self->vtable = lbl_804A4310;
    self->unk_0x2A8 = 0;
    self->unk_0x2A9 = 0;
    self->unk_0x2AA = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = NULL;
    self->unk_0x2D4 = NULL;
    fn_80066FFC(self->unk_0x2D8, fn_8021C5B0, NULL, sizeof(self->unk_0x2D8[0]), 4);
    fn_8021FB44(self->unk_0x3F8);
    for (i = 0; i < 3; i++) {
        self->unk_0x2B4[i] = NULL;
    }
    for (i = 0; i < 5; i++) {
        self->unk_0x2C0[i] = NULL;
    }
    return self;
}
