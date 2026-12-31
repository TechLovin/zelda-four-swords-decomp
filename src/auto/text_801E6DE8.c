// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_804CA358 UnkStruct_804CA358;

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkStruct_801E6DE8 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec2f pos;
    /* 0x014 */ u8 unk_0x14[0x98 - 0x14];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x230 - 0x9C];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x2B0 - 0x24C];
    /* 0x2B0 */ s16 angle;
} UnkStruct_801E6DE8;

UnkStruct_804CA358* fn_801E9AFC(void);
void fn_801EA108(UnkStruct_804CA358* self, Vec2f* pos, s16 angle, f32 z);
f32 fn_80210AF8(s32 index); /* y offset */
f32 fn_80210B34(s32 index); /* x offset */

extern f32 lbl_8053AC38;
extern s8 lbl_8053AC3C;
extern const f32 lbl_8053F5C0;
