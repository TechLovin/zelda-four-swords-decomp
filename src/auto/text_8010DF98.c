// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_8010DF98 {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x90[0x108 - 0x90];
    /* 0x108 */ s32 unk_0x108;
} UnkStruct_8010DF98;

extern const f32 lbl_8053C510;
extern const f32 lbl_8053C514;
extern const f32 lbl_8053C518;

void fn_801F5938(void);
void* fn_8011921C(void);
void fn_8011888C(void* list, UnkStruct_8010DF98* object);

#pragma exceptions on
void fn_8010DF98(UnkStruct_8010DF98* self) {
    fn_801F5938();
    fn_8011888C(fn_8011921C(), self);
    self->unk_0x60 = lbl_8053C510;
    self->unk_0x64 = lbl_8053C510;
    self->unk_0x68 = lbl_8053C514;
    self->unk_0x6C = lbl_8053C514;
    self->unk_0x80 = lbl_8053C518;
    self->unk_0x84 = lbl_8053C518;
    self->unk_0x88 = lbl_8053C518;
    self->unk_0x8C = lbl_8053C518;
    self->unk_0x108 = 0;
}
