// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

/* See text_801DA7C0.c */
typedef struct UnkAnim_801DA7C0 {
    /* 0x00 */ s32 pattern;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 step;
    /* 0x10 */ s32 mode;
    /* 0x14 */ s32 flags;
} UnkAnim_801DA7C0;

typedef struct UnkClass_801DA504 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ UnkAnim_801DA7C0 mAnim;
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8;
    /* 0x2CC */ s32 unk_0x2CC;
    /* 0x2D0 */ f32 unk_0x2D0;
    /* 0x2D4 */ Vec2f unk_0x2D4[12];
    /* 0x334 */ u8 unk_0x334;
    /* 0x336 */ s16 unk_0x336;
    /* 0x338 */ s16 unk_0x338;
    /* 0x33A */ s16 unk_0x33A;
    /* 0x33C */ s16 unk_0x33C;
    /* 0x33E */ u8 unk_0x33E;
    /* 0x33F */ u8 unk_0x33F;
} UnkClass_801DA504;

extern void* lbl_804A4C58[]; /* vtable */
extern const f32 lbl_8053F1CC; /* 0.0f */

void* fn_801D0F40(void* self); /* base class constructor */
void fn_801DAA24(UnkAnim_801DA7C0* self);
void fn_801546E4(void); /* empty Vec2f constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkClass_801DA504* fn_801DA504(UnkClass_801DA504* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A4C58;
    fn_801DAA24(&self->mAnim);
    self->unk_0x2D0 = lbl_8053F1CC;
    fn_80066FFC(self->unk_0x2D4, fn_801546E4, NULL, sizeof(Vec2f), 12);
    self->unk_0x334 = 0;
    self->unk_0x336 = 0;
    self->unk_0x338 = 0;
    self->unk_0x33A = 0;
    self->unk_0x33C = 0;
    self->unk_0x33E = 0;
    self->unk_0x33F = 0;
    self->unk_0x2C0 = 0;
    self->unk_0x2C4 = 0;
    self->unk_0x2C8 = 0;
    self->unk_0x2CC = 0;
    return self;
}
