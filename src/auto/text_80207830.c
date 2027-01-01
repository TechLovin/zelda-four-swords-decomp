// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

// One per player, built by fn_80207B2C.
typedef struct UnkStruct_80207B2C {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ u8 unk_0x4; // set once the player is registered
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ Vec3f unk_0x10;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
} UnkStruct_80207B2C; /* size 0x24 */

extern void* lbl_8053AAF8;
extern const u8 lbl_8053F8C8[4]; // countdown by number of players: 2, 30, 30, 30

s32 fn_80138A30(void* arg0); /* number of players */
s32 fn_801CD664(s32 max);    /* random integer in [0, max) */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkActor_80207830 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();

    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9; /* bits picked at random */
    /* 0x2AA */ u8 unk_0x2AA; /* countdown, see fn_80207A60 */
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ UnkStruct_80207B2C unk_0x2B0[4];
};

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80207830(UnkActor_80207830* self, u16 index, s32 arg2, s32 arg3, Vec3f* pos, s32 arg5) {
    UnkStruct_80207B2C* entry = &self->unk_0x2B0[index];

    if (entry->unk_0x4 == 0) {
        u8 isFirst = TRUE;
        u8 isLast = TRUE;
        s32 i;

        entry->unk_0x4 = TRUE;
        entry->unk_0x8 = arg2;
        entry->unk_0xC = arg3;
        Vec3f_set(&entry->unk_0x10, pos->x, pos->y, pos->z);
        entry->unk_0x1C = arg5;

        for (i = 0; i < 4; i++) {
            if (i != index) {
                if (self->unk_0x2B0[i].unk_0x4 != 0) {
                    isFirst = FALSE;
                } else {
                    isLast = FALSE;
                }
            }
        }

        if (isFirst) {
            self->unk_0x2AA = lbl_8053F8C8[fn_80138A30(lbl_8053AAF8) - 1];
        } else if (isLast && self->unk_0x2AA != 0) {
            s32 values[4];
            s32 pickCount = 1;
            s32 remaining;
            s32 j;

            self->unk_0x2A8 = TRUE;
            switch (fn_80138A30(lbl_8053AAF8)) {
                case 3:
                    pickCount = 2;
                    break;
                case 4:
                    pickCount = 3;
                    break;
            }

            for (j = 0; j < 4; j++) {
                values[j] = j;
            }
            remaining = 4;
            for (j = 0; j < pickCount; j++) {
                s32 value = values[fn_801CD664(remaining)];

                self->unk_0x2A9 |= 1 << value;
                if (remaining > 0) {
                    u8 found = FALSE;
                    s32 k;

                    for (k = 0; k < remaining; k++) {
                        if (!found) {
                            if (value == values[k]) {
                                found = TRUE;
                            }
                        } else {
                            values[k - 1] = values[k];
                        }
                    }
                    if (found) {
                        remaining--;
                    }
                }
            }
            self->unkVirtual_0xA8();
        }
    }
}
#pragma cplusplus reset
