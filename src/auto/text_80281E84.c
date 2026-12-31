/* Functions from 0x80281E84 to 0x80281E98, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80281E84 {
    /* 0x000 */ u8 unk_0x0[0xC84];
    /* 0xC84 */ f32 unk_0xC84;
    /* 0xC88 */ f32 unk_0xC88;
    /* 0xC8C */ f32 unk_0xC8C;
} UnkStruct_80281E84;

extern const f32 lbl_8054036C; /* 1.0f */

void fn_80281E84(UnkStruct_80281E84* self) {
    self->unk_0xC84 = lbl_8054036C;
    self->unk_0xC88 = lbl_8054036C;
    self->unk_0xC8C = lbl_8054036C;
}
