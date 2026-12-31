// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct UnkClass_801E9850 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2B0 */ Vec2f unk_0x2B0[32];
    /* 0x3B0 */ u8 unk_0x3B0;
    /* 0x3B4 */ f32 unk_0x3B4;
    /* 0x3B8 */ s32 unk_0x3B8;
    /* 0x3BC */ s16 unk_0x3BC;
    /* 0x3C0 */ s32 unk_0x3C0;
} UnkClass_801E9850;

extern void* lbl_804A5568[]; /* vtable */
extern const f32 lbl_8053F5FC;

void* fn_801D0F40(void* self); /* base class constructor */
void fn_801546E4(void);        /* empty Vec2f constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkClass_801E9850* fn_801E9850(UnkClass_801E9850* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5568;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2AD = 0;
    fn_80066FFC(self->unk_0x2B0, fn_801546E4, NULL, sizeof(Vec2f), 32);
    self->unk_0x3B0 = 0;
    self->unk_0x3B4 = lbl_8053F5FC;
    self->unk_0x3B8 = -1;
    self->unk_0x3BC = 0;
    self->unk_0x3C0 = 0;
    return self;
}
