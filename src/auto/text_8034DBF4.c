/* Functions from 0x8034DBF4 to 0x8034DDCC, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkEntryA_8034DBF4 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ Vec3f unk_0x04;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkEntryA_8034DBF4; /* size = 0x18 */

typedef struct UnkEntryB_8034DBF4 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x04 */ Vec3f unk_0x04;
    /* 0x10 */ s32 unk_0x10;
} UnkEntryB_8034DBF4; /* size = 0x14 */

typedef struct UnkActor_8034DBF4 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ Vec2f unk_0x060;
    /* 0x068 */ Vec2f unk_0x068;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Vec2f unk_0x080;
    /* 0x088 */ Vec2f unk_0x088;
    /* 0x090 */ u32 unk_0x090; /* flags */
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x1A4 - 0xBC];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ s32 unk_0x244[4];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[4];
    /* 0x260 */ UnkEntryA_8034DBF4 unk_0x260[8];
    /* 0x320 */ UnkEntryB_8034DBF4 unk_0x320[4];
    /* 0x370 */ s32 unk_0x370;
    /* 0x374 */ s32 unk_0x374;
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ s32 unk_0x37C;
    /* 0x380 */ u8 unk_0x380;
    /* 0x381 */ u8 unk_0x381;
    /* 0x382 */ u8 unk_0x382;
    /* 0x383 */ u8 unk_0x383;
    /* 0x384 */ u8 unk_0x384;
    /* 0x385 */ u8 unk_0x385;
    /* 0x388 */ s32 unk_0x388;
} UnkActor_8034DBF4;

extern const f32 lbl_80542570;
extern const f32 lbl_8054257C;
extern const f32 lbl_80542580;
extern const f32 lbl_80542594;
extern const f32 lbl_80542598;

