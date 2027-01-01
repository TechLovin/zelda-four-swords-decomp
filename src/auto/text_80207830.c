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

/* Removes value from the first count entries, returns whether it was there */
static inline u8 removeValue(s32* values, s32 count, s32 value) {
    u8 found = FALSE;
    s32 i;

    for (i = 0; i < count; i++) {
        if (!found) {
            if (value == values[i]) {
                found = TRUE;
            }
        } else {
            values[i - 1] = values[i];
        }
    }
    return found;
}

static inline void setFlag(u8* flag) {
    *flag = TRUE;
}

static inline s32 getPlayerCount(void) {
    void* game = lbl_8053AAF8;

    return fn_80138A30(game);
}

/* Removes value from the first *count entries */
static inline void removeFromList(s32* values, s32* count, s32 value) {
    s32* entry = values;
    u8 found = FALSE;
    s32 i;

    if (*count > 0) {
        for (i = 0; i < *count; i++) {
            if (!found) {
                if (value == *entry) {
                    found = TRUE;
                }
            } else {
                entry[-1] = *entry;
            }
            entry++;
        }
        if (found) {
            (*count)--;
        }
    }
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

    void pickRandomBits();

    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9; /* bits picked at random */
    /* 0x2AA */ u8 unk_0x2AA; /* countdown, see fn_80207A60 */
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ UnkStruct_80207B2C unk_0x2B0[4];
};

static inline void setEntry(UnkActor_80207830* __restrict self, u16 index, s32 arg2, s32 arg3, const Vec3f* __restrict pos, s32 arg5) {
    f32 z;
    f32 y;
    f32 x;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    self->unk_0x2B0[index].unk_0x4 = TRUE;
    self->unk_0x2B0[index].unk_0x8 = arg2;
    self->unk_0x2B0[index].unk_0xC = arg3;
    self->unk_0x2B0[index].unk_0x10.x = x;
    self->unk_0x2B0[index].unk_0x10.y = y;
    self->unk_0x2B0[index].unk_0x10.z = z;
    self->unk_0x2B0[index].unk_0x1C = arg5;
}

/* Everyone is registered: picks one to three different bits by the number of players */
inline void UnkActor_80207830::pickRandomBits() {
    s32 values[4];
    s32 pickCount = 1;
    s32 remaining;
    s32 i;

    setFlag(&unk_0x2A8);
    switch (fn_80138A30(lbl_8053AAF8)) {
        case 3:
            pickCount = 2;
            break;
        case 4:
            pickCount = 3;
            break;
    }

    for (i = 0; i < 4; i++) {
        values[i] = i;
    }
    remaining = 4;
    for (i = 0; i < pickCount; i++) {
        s32 value = values[fn_801CD664(remaining)];

        unk_0x2A9 |= 1 << value;
        removeFromList(values, &remaining, value);
    }
    unkVirtual_0xA8();
}

static inline void registerPlayer(UnkActor_80207830* __restrict self, u16 index, s32 arg2, s32 arg3, const Vec3f* __restrict pos, s32 arg5) {
    if (self->unk_0x2B0[index].unk_0x4 == 0) {
        f32 z;
        f32 y;
        f32 x;
        u8 isLast;
        u8 isFirst;
        s32 i;

        x = pos->x;
        y = pos->y;
        z = pos->z;
        self->unk_0x2B0[index].unk_0x4 = TRUE;
        self->unk_0x2B0[index].unk_0x8 = arg2;
        self->unk_0x2B0[index].unk_0xC = arg3;
        self->unk_0x2B0[index].unk_0x10.x = x;
        self->unk_0x2B0[index].unk_0x10.y = y;
        self->unk_0x2B0[index].unk_0x10.z = z;
        self->unk_0x2B0[index].unk_0x1C = arg5;

        isFirst = TRUE;
        isLast = TRUE;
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
            self->pickRandomBits();
        }
    }
}

static inline void pickRandomBits(void* arg0) {
    UnkActor_80207830* self = (UnkActor_80207830*)arg0;
    s32 values[4];
    s32 pickCount = 1;
    s32 remaining;
    s32 i;

    self->unk_0x2A8 = TRUE;
    switch (fn_80138A30(lbl_8053AAF8)) {
        case 3:
            pickCount = 2;
            break;
        case 4:
            pickCount = 3;
            break;
    }

    for (i = 0; i < 4; i++) {
        values[i] = i;
    }
    remaining = 4;
    for (i = 0; i < pickCount; i++) {
        s32 value = values[fn_801CD664(remaining)];

        self->unk_0x2A9 |= 1 << value;
        if (remaining > 0 && removeValue(values, remaining, value)) {
            remaining--;
        }
    }
    self->unkVirtual_0xA8();
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80207830(UnkActor_80207830* __restrict self, u16 index, s32 arg2, s32 arg3, const Vec3f* __restrict pos, s32 arg5) {
    if (self->unk_0x2B0[index].unk_0x4 == 0) {
        f32 z;
        f32 y;
        f32 x;
        u8 isLast;
        u8 isFirst;
        s32 i;

        x = pos->x;
        y = pos->y;
        z = pos->z;
        self->unk_0x2B0[index].unk_0x4 = TRUE;
        self->unk_0x2B0[index].unk_0x8 = arg2;
        self->unk_0x2B0[index].unk_0xC = arg3;
        self->unk_0x2B0[index].unk_0x10.x = x;
        self->unk_0x2B0[index].unk_0x10.y = y;
        self->unk_0x2B0[index].unk_0x10.z = z;
        self->unk_0x2B0[index].unk_0x1C = arg5;

        isFirst = TRUE;
        isLast = TRUE;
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
            self->pickRandomBits();
        }
    }
}
#pragma cplusplus reset
