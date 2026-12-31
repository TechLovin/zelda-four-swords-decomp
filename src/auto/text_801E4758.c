/* Functions from 0x801E4758 to 0x801E47F4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801E4758 {
    /* 0x00 */ u8 pad_0x00[0x60];
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ f32 unk_0x70;
    /* 0x74 */ f32 unk_0x74;
    /* 0x78 */ f32 unk_0x78;
    /* 0x7C */ f32 unk_0x7C;
    /* 0x80 */ f32 unk_0x80;
    /* 0x84 */ f32 unk_0x84;
    /* 0x88 */ f32 unk_0x88;
    /* 0x8C */ f32 unk_0x8C;
} UnkStruct_801E4758;

extern const f32 lbl_8053F0BC; // 1.7f
extern const f32 lbl_8053F510; // 16.0f
extern const f32 lbl_8053F554; // -16.0f
extern const f32 lbl_8053F558; // -26.0f
extern const f32 lbl_8053F55C; // 4.0f
extern const f32 lbl_8053F560; // 1.0f

void fn_801E4758(UnkStruct_801E4758* self) {
    self->unk_0x80 = lbl_8053F554 * lbl_8053F0BC;
    self->unk_0x84 = lbl_8053F558 * lbl_8053F0BC;
    self->unk_0x88 = lbl_8053F510 * lbl_8053F0BC;
    self->unk_0x8C = lbl_8053F55C * lbl_8053F0BC;
}
