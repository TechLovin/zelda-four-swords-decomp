/* Functions from 0x8039A510 to 0x8039A638, found by decomp-toolkit. */
#include "common.h"

#define ENTRY_MAX 42
#define CHANNEL_MAX 15

typedef struct UnkStruct_8039A510 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ s32 unk_0x03C;
    /* 0x040 */ s32 unk_0x040;
    /* 0x044 */ u8 unk_0x044[0x8];
    /* 0x04C */ f32 unk_0x04C[ENTRY_MAX];
    /* 0x0F4 */ f32 unk_0x0F4[ENTRY_MAX];
    /* 0x19C */ f32 unk_0x19C[CHANNEL_MAX];
    /* 0x1D8 */ u8 unk_0x1D8[0x10];
    /* 0x1E8 */ u8 unk_0x1E8;
    /* 0x1E9 */ u8 unk_0x1E9[0x5];
    /* 0x1EE */ u8 unk_0x1EE[CHANNEL_MAX];
    /* 0x1FD */ u8 unk_0x1FD;
    /* 0x1FE */ u8 unk_0x1FE[3];
    /* 0x201 */ u8 unk_0x201; /* index into unk_0x04C, unk_0x0F4 and unk_0x22D */
    /* 0x202 */ s8 unk_0x202[ENTRY_MAX];
    /* 0x22C */ s8 unk_0x22C;
    /* 0x22D */ u8 unk_0x22D[ENTRY_MAX];
    /* 0x257 */ u8 unk_0x257[ENTRY_MAX];
    /* 0x281 */ u8 unk_0x281; /* index into unk_0x202 and unk_0x257 */
    /* 0x282 */ u8 unk_0x282;
} UnkStruct_8039A510;

extern const f32 lbl_805431DC; /* 0.0f */

void fn_8039A510(UnkStruct_8039A510* self) {
    self->unk_0x281++;
    self->unk_0x202[self->unk_0x281] = self->unk_0x22C;
    self->unk_0x257[self->unk_0x281] = 0;
}
