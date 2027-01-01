/* Functions from 0x80309D24 to 0x8030A43C, found by decomp-toolkit. */
#include "common.h"

#define PORT_NONE (-999) /* what fn_8030AAF4 returns for an invalid player */
#define SI_GBA 0x00040000

/* object at lbl_8053AD30 (see text_8030AAF4.c); the arrays hold one entry per port */
typedef struct UnkStruct_8030ABFC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 unk_0x4[4];
    /* 0x14 */ u32 unk_0x14[4];
    /* 0x24 */ u32 unk_0x24[4];
    /* 0x34 */ u32 unk_0x34[4];
    /* 0x44 */ s32 unk_0x44[4][4]; /* frames until a held direction repeats, per direction and port */
    /* 0x84 */ u32 unk_0x84[4];
    /* 0x94 */ u32 unk_0x94[4];
    /* 0xA4 */ u32 unk_0xA4[4];
    /* 0xB4 */ u32 unk_0xB4[4];
    /* 0xC4 */ u32 unk_0xC4[4]; /* SI device type */
    /* 0xD4 */ u8 unk_0xD4[4];
    /* 0xD8 */ u8 unk_0xD8[4];
    /* 0xDC */ u8 unk_0xDC[4];
    /* 0xE0 */ u8 unk_0xE0[4];
    /* 0xE4 */ u8 unk_0xE4;
    /* 0xE5 */ u8 unk_0xE5;
    /* 0xE6 */ u8 unk_0xE6[4];
} UnkStruct_8030ABFC;

/* one entry per port */
typedef struct UnkStruct_804DB798 {
    /* 0x00 */ u8 unk_0x0[0xDC];
    /* 0xDC */ u8 unk_0xDC;
    /* 0xDD */ u8 unk_0xDD[3];
} UnkStruct_804DB798; /* size 0xE0 */

extern UnkStruct_804DB798 lbl_804DB798[];
extern u8 lbl_8053ACE4[4];
extern const f32 lbl_80541670; /* 0.0f */
extern const f32 lbl_80541674; /* -1.0f */
extern const f32 lbl_80541678; /* 1.0f */
extern const f32 lbl_8054167C; /* 0.707107f, scales diagonals */
extern const f32 lbl_80541680; /* 0.5f */
extern const f32 lbl_80541684; /* 3.0f */
extern u8 lbl_8053AD34[4];
extern u8 lbl_8053AD38[4];

u32 fn_80309D24(UnkStruct_8030ABFC* self, s32 port, u32 mask) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0x4[port] & mask;
}

u32 fn_80309D48(UnkStruct_8030ABFC* self, s32 port, u32 mask) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0x34[port] & mask;
}

static inline f32 getAxisY(UnkStruct_8030ABFC* self, s32 port) {
    f32 value;

    if (port == PORT_NONE) {
        return lbl_80541670;
    }
    value = (fn_80309D24(self, port, 4) ? lbl_80541674 : lbl_80541670) +
            (fn_80309D24(self, port, 8) ? lbl_80541678 : lbl_80541670);
    if (fn_80309D24(self, port, 3)) {
        value *= lbl_8054167C;
    }
    return value;
}

static inline f32 getAxisX(UnkStruct_8030ABFC* self, s32 port) {
    f32 value;

    if (port == PORT_NONE) {
        return lbl_80541670;
    }
    value = (fn_80309D24(self, port, 1) ? lbl_80541674 : lbl_80541670) +
            (fn_80309D24(self, port, 2) ? lbl_80541678 : lbl_80541670);
    if (fn_80309D24(self, port, 0xC)) {
        value *= lbl_8054167C;
    }
    return value;
}

static inline f32 calcSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80541670) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_80541680 * guess * (lbl_80541684 - x * (guess * guess)));
}

u32 fn_80309D6C(UnkStruct_8030ABFC* self, s32 port, u32 mask) {
    if (port == PORT_NONE) {
        return 0;
    }
    return self->unk_0x24[port] & mask;
}

f32 fn_80309D90(UnkStruct_8030ABFC* self, s32 port) {
    f32 y = getAxisY(self, port);
    f32 x = getAxisX(self, port);

    return calcSqrt(x * x + y * y);
}

f32 fn_80309F20(UnkStruct_8030ABFC* self, s32 port) {
    return getAxisY(self, port);
}

f32 fn_80309FCC(UnkStruct_8030ABFC* self, s32 port) {
    return getAxisX(self, port);
}

void fn_8030A078(UnkStruct_8030ABFC* self) {
    s32 port;
    s32 i;

    for (port = 0; port < 4; port++) {
        self->unk_0x24[port] = self->unk_0x4[port] & (self->unk_0x4[port] ^ self->unk_0x14[port]);
        self->unk_0xA4[port] = self->unk_0x14[port] & (self->unk_0x4[port] ^ self->unk_0x14[port]);
        self->unk_0x34[port] = 0;
        for (i = 0; i < 4; i++) {
            if (self->unk_0x4[port] & (1 << i)) {
                if (self->unk_0x24[port] & (1 << i)) {
                    self->unk_0x34[port] |= 1 << i;
                    self->unk_0x44[i][port] = 20;
                } else {
                    self->unk_0x44[i][port]--;
                    if (self->unk_0x44[i][port] <= 0) {
                        self->unk_0x34[port] |= 1 << i;
                        self->unk_0x44[i][port] = 10;
                    }
                }
            } else {
                self->unk_0x44[i][port] = 0;
            }
        }
    }
}

/* a held direction repeats after 20 frames, then every 10 */
static inline void updateRepeat(UnkStruct_8030ABFC* self, s32 port, s32 direction, u32 mask) {
    if (self->unk_0x4[port] & mask) {
        if (self->unk_0x24[port] & mask) {
            self->unk_0x34[port] |= mask;
            self->unk_0x44[direction][port] = 20;
        } else {
            self->unk_0x44[direction][port]--;
            if (self->unk_0x44[direction][port] <= 0) {
                self->unk_0x34[port] |= mask;
                self->unk_0x44[direction][port] = 10;
            }
        }
    } else {
        self->unk_0x44[direction][port] = 0;
    }
}

u8 fn_8030A258(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return FALSE;
    }
    if (self->unk_0xC4[port] != SI_GBA) {
        return FALSE;
    }
    if (self->unk_0xD4[port] != 0) {
        return FALSE;
    }
    if (self->unk_0xD8[port] == 0) {
        return FALSE;
    }
    if (lbl_804DB798[port].unk_0xDC != 0) {
        return FALSE;
    }
    return lbl_8053ACE4[port];
}

BOOL fn_8030A2E4(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return FALSE;
    }
    return self->unk_0xDC[port] < 3;
}

u8 fn_8030A308(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return FALSE;
    }
    if (self->unk_0xC4[port] != SI_GBA) {
        return FALSE;
    }
    if (self->unk_0xD4[port] != 0) {
        return FALSE;
    }
    if (self->unk_0xD8[port] == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_8030A364(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return FALSE;
    }
    return self->unk_0xE0[port] < 3;
}

BOOL fn_8030A388(UnkStruct_8030ABFC* self, s32 port) {
    if (port == PORT_NONE) {
        return FALSE;
    }
    return lbl_8053AD38[port] != 0;
}

u8 fn_8030A3B0(UnkStruct_8030ABFC* self, s32 port) {
    u8 result;

    if (port == PORT_NONE) {
        return FALSE;
    }
    result = fn_8030A308(self, port);
    if (result) {
        return result;
    }
    return lbl_8053AD38[port] != 0;
}

