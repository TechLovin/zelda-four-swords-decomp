// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} UnkColor; /* size = 0x4 */

/* same object as in text_8040336C.c */
typedef struct UnkStruct_80529DEC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* unk_0x004; /* 0x004-0x060: heaps, archives and other objects */
    /* 0x008 */ void* unk_0x008;
    /* 0x00C */ void* unk_0x00C;
    /* 0x010 */ void* unk_0x010;
    /* 0x014 */ void* unk_0x014;
    /* 0x018 */ void* unk_0x018;
    /* 0x01C */ void* unk_0x01C;
    /* 0x020 */ void* unk_0x020;
    /* 0x024 */ void* unk_0x024;
    /* 0x028 */ void* unk_0x028;
    /* 0x02C */ void* unk_0x02C;
    /* 0x030 */ void* unk_0x030;
    /* 0x034 */ void* unk_0x034;
    /* 0x038 */ void* unk_0x038;
    /* 0x03C */ void* unk_0x03C;
    /* 0x040 */ void* unk_0x040;
    /* 0x044 */ void* unk_0x044;
    /* 0x048 */ void* unk_0x048;
    /* 0x04C */ void* unk_0x04C;
    /* 0x050 */ void* unk_0x050;
    /* 0x054 */ void* unk_0x054;
    /* 0x058 */ void* unk_0x058;
    /* 0x05C */ void* unk_0x05C;
    /* 0x060 */ void* unk_0x060;
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ s32 unk_0x068[4];
    /* 0x078 */ s32 unk_0x078[4];
    /* 0x088 */ s32 unk_0x088[4];
    /* 0x098 */ s32 unk_0x098[4];
    /* 0x0A8 */ s32 unk_0x0A8[4];
    /* 0x0B8 */ s32 unk_0x0B8[4];
    /* 0x0C8 */ s32 unk_0x0C8[4];
    /* 0x0D8 */ s32 unk_0x0D8[4];
    /* 0x0E8 */ s32 unk_0x0E8[4];
    /* 0x0F8 */ s32 unk_0x0F8[4];
    /* 0x108 */ s32 unk_0x108[4];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ s32 unk_0x120;
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ s32 unk_0x12C;
    /* 0x130 */ s32 unk_0x130[4];
    /* 0x140 */ s32 unk_0x140[4];
    /* 0x150 */ s32 unk_0x150[4];
    /* 0x160 */ s32 unk_0x160[4];
    /* 0x170 */ s32 unk_0x170[4];
    /* 0x180 */ s32 unk_0x180[4];
    /* 0x190 */ s32 unk_0x190[4];
    /* 0x1A0 */ s32 unk_0x1A0;
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ s32 unk_0x1B0;
    /* 0x1B4 */ s32 unk_0x1B4[4];
    /* 0x1C4 */ Vec3f unk_0x1C4[4];
    /* 0x1F4 */ s16 unk_0x1F4[4];
    /* 0x1FC */ UnkColor unk_0x1FC[6];
    /* 0x214 */ u8 unk_0x214;
    /* 0x215 */ u8 unk_0x215;
    /* 0x216 */ u8 unk_0x216[0x20]; /* kept at 0x80700000 across a reset */
    /* 0x236 */ u8 unk_0x236;
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238;
    /* 0x239 */ u8 unk_0x239;
    /* 0x23A */ u8 unk_0x23A[4];
    /* 0x23E */ u8 unk_0x23E;
    /* 0x23F */ u8 unk_0x23F;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242;
    /* 0x243 */ u8 unk_0x243;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248;
    /* 0x249 */ u8 unk_0x249;
    /* 0x24A */ u8 unk_0x24A;
    /* 0x24B */ u8 unk_0x24B;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D;
    /* 0x24E */ u8 unk_0x24E;
    /* 0x24F */ u8 unk_0x24F;
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251;
    /* 0x252 */ u8 unk_0x252;
    /* 0x253 */ u8 unk_0x253;
    /* 0x254 */ u8 unk_0x254;
} UnkStruct_80529DEC; /* size = 0x258 */

extern u8 lbl_804B0FE0[]; /* vtable */
extern const f32 lbl_80543878; /* 0.0f */

void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkStruct_80529DEC* fn_8040384C(UnkStruct_80529DEC* self) {
    int i;

    self->vtable = lbl_804B0FE0;
    fn_80066FFC(self->unk_0x1C4, fn_8003B2CC, NULL, sizeof(Vec3f), 4);

    self->unk_0x004 = NULL;
    self->unk_0x008 = NULL;
    self->unk_0x00C = NULL;
    self->unk_0x010 = NULL;
    self->unk_0x014 = NULL;
    self->unk_0x018 = NULL;
    self->unk_0x01C = NULL;
    self->unk_0x020 = NULL;
    self->unk_0x024 = NULL;
    self->unk_0x028 = NULL;
    self->unk_0x02C = NULL;
    self->unk_0x030 = NULL;
    self->unk_0x034 = NULL;
    self->unk_0x038 = NULL;
    self->unk_0x03C = NULL;
    self->unk_0x040 = NULL;
    self->unk_0x044 = NULL;
    self->unk_0x048 = NULL;
    self->unk_0x04C = NULL;
    self->unk_0x050 = NULL;
    self->unk_0x054 = NULL;
    self->unk_0x058 = NULL;
    self->unk_0x05C = NULL;
    self->unk_0x060 = NULL;
    self->unk_0x1B0 = 0;
    self->unk_0x214 = 0;
    self->unk_0x215 = 0;

    for (i = 0; i < 32; i++) {
        self->unk_0x216[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        self->unk_0x068[i] = 0;
        self->unk_0x078[i] = 1;
        self->unk_0x088[i] = 2;
        self->unk_0x098[i] = 0;
        self->unk_0x0A8[i] = 1;
        self->unk_0x0B8[i] = 2;
        self->unk_0x0E8[i] = 0;
        self->unk_0x0D8[i] = 4;
        self->unk_0x0C8[i] = 4;
        self->unk_0x108[i] = 0x80;
        self->unk_0x0F8[i] = 0;
        self->unk_0x130[i] = 0;
        self->unk_0x140[i] = 0;
        self->unk_0x150[i] = 0;
        self->unk_0x160[i] = 0;
        self->unk_0x170[i] = 0;
        self->unk_0x180[i] = 0;
        self->unk_0x190[i] = 0;
        self->unk_0x1C4[i].x = lbl_80543878;
        self->unk_0x1C4[i].y = lbl_80543878;
        self->unk_0x1C4[i].z = lbl_80543878;
    }

    self->unk_0x064 = -1;
    self->unk_0x1A8 = -1;
    self->unk_0x236 = 0;
    self->unk_0x118 = 0;
    self->unk_0x11C = 0;
    self->unk_0x120 = 0;
    self->unk_0x124 = 0;
    self->unk_0x128 = 0;
    self->unk_0x12C = 0;
    self->unk_0x237 = 0;
    self->unk_0x238 = 0xFF;
    for (i = 0; i < 4; i++) {
        self->unk_0x23A[i] = 0;
    }
    self->unk_0x239 = 0;
    self->unk_0x1A0 = 0;
    self->unk_0x1A4 = -1;
    self->unk_0x1AC = 0;
    self->unk_0x253 = 0;
    self->unk_0x254 = 0;

    for (i = 0; i < 4; i++) {
        self->unk_0x1B4[i] = 0;
        self->unk_0x1F4[i] = 0;
    }

    for (i = 0; i < 6; i++) {
        self->unk_0x1FC[i].r = 0xFF;
        self->unk_0x1FC[i].g = 0xFF;
        self->unk_0x1FC[i].b = 0xFF;
        self->unk_0x1FC[i].a = 0xFF;
    }

    self->unk_0x241 = 1;
    self->unk_0x242 = 0;
    self->unk_0x243 = 0;
    self->unk_0x23E = 0;
    self->unk_0x23F = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x245 = 0;
    self->unk_0x246 = 1;
    self->unk_0x247 = 0;
    self->unk_0x249 = 0;
    self->unk_0x248 = 0xFF;
    self->unk_0x24A = 0;
    self->unk_0x24B = 0;
    self->unk_0x24C = 0;
    self->unk_0x24D = 0;
    self->unk_0x24E = 0;
    self->unk_0x24F = 0;
    self->unk_0x250 = 0;
    self->unk_0x251 = 0;
    self->unk_0x252 = 0;
    return self;
}
