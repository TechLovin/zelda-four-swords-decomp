// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect {
    u8 unk_0x00[0x24];
    s32 unk_0x24;
    u8 unk_0x28[0xF4 - 0x28];
    u32 unk_0xF4;
} UnkEffect;

typedef struct UnkStruct_80196CF4 {
    u8 unk_0x00[0x98];
    Vec3f unk_0x98;
    u8 unk_0xA4[0xB0 - 0xA4];
    Vec2f unk_0xB0;
} UnkStruct_80196CF4;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x54 - 0x48];
    /* 0x054 */ Vec3f unk_0x054;
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x114 - 0xB4];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x196 - 0x11C];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x230 - 0x197];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ union {
        s32 mTimers[10];
        s32 unk_0x234;
    };
    /* 0x25C */ union {
        s32 mWork[10];
        struct {
            s32 unk_0x25C[3];
            s32 unk_0x268;
        };
    };
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ u8 unk_0x2A4;
    /* 0x2A5 */ u8 unk_0x2A5;
    /* 0x2A6 */ u8 unk_0x2A6;
    /* 0x2A8 */ f32 unk_0x2A8;
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ f32 unk_0x2B0;
    /* 0x2B4 */ s16 unk_0x2B4;
    /* 0x2B6 */ s16 unk_0x2B6;
    /* 0x2B8 */ Vec3f unk_0x2B8;
    /* 0x2C4 */ u8 unk_0x2C4[0x2D0 - 0x2C4];
    /* 0x2D0 */ Vec3f unk_0x2D0;
    /* 0x2DC */ Vec3f unk_0x2DC;
    /* 0x2E8 */ Vec3f unk_0x2E8;
    /* 0x2F4 */ f32 unk_0x2F4;
    /* 0x2F8 */ s32 unk_0x2F8;
    /* 0x2FC */ s32 unk_0x2FC;
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ s16 unk_0x304;
    /* 0x308 */ s32 unk_0x308[4];
    /* 0x318 */ s32 unk_0x318[4];
    /* 0x328 */ UnkEffect* unk_0x328[5];
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0xB4];
    u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* Animation tables: a base frame per animation, then for each of two parts the
   frame and duration lists per animation (0xFF ends a list). */
typedef struct UnkAnimTables {
    /* 0x000 */ s16 mBaseFrame[16];
    /* 0x020 */ u8 unk_0x020[0x100];
    /* 0x120 */ u8* mFrames0[16];
    /* 0x160 */ u8* mDurations0[16];
    /* 0x1A0 */ u8 unk_0x1A0[0x100];
    /* 0x2A0 */ u8* mFrames1[16];
    /* 0x2E0 */ u8* mDurations1[16];
} UnkAnimTables;

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_80539FEC[], lbl_80539FF4[], lbl_80539FFC[], lbl_8053A000[], lbl_8053A004[], lbl_8053A00C[];
extern u8 lbl_8053A010[], lbl_8053A014[], lbl_8053A01C[], lbl_8053A024[], lbl_8053A02C[], lbl_8053A030[];
extern u8 lbl_8053A038[], lbl_8053A040[], lbl_8053A044[], lbl_8053A04C[], lbl_8053A054[], lbl_8053A05C[];
extern u8 lbl_8053A064[], lbl_8053A06C[], lbl_8053A074[], lbl_8053A07C[], lbl_8053A080[], lbl_8053A088[];
extern u8 lbl_8053A090[], lbl_8053A094[], lbl_8053A09C[], lbl_8053A0A4[], lbl_8053A0AC[], lbl_8053A0B0[];
extern u8 lbl_8053A0B8[], lbl_8053A0C0[], lbl_8053A0C4[], lbl_8053A0CC[], lbl_8053A0D4[], lbl_8053A0DC[];

/* Base frame of each animation. */
static s16 lbl_804A1FF8[16] = { 48, 0, 5, 5, 5, 12, 16, 16, 16, 30, 30, 30, 41, 53, 53, 53 };

/* Frame and duration lists of the first part; 0xFF ends a list. */
static u8 lbl_804A2018[] = { 0, 1, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 0xFF };
static u8 lbl_804A2038[] = { 8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0xFF };
static u8 lbl_804A2058[] = { 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0xFF };
static u8 lbl_804A206C[] = { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0xFF };
static u8 lbl_804A2080[] = { 0, 1, 2, 3, 4, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 4, 11, 12, 13, 0xFF };
static u8 lbl_804A209C[] = { 8, 11, 7, 8, 4, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 9, 40, 0xFF };
static u8 lbl_804A20B8[] = { 5, 9, 10, 6, 4, 11, 12, 13, 0xFF };
static u8 lbl_804A20C4[] = { 6, 6, 6, 6, 8, 8, 9, 9, 0xFF };
static u8 lbl_804A20D0[] = { 0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 4, 5, 6, 4, 5, 6, 4, 5, 6, 4, 5, 6, 0xFF };
static u8 lbl_804A20E8[] = { 8, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0xFF };
static u8 lbl_804A2100[] = { 0, 1, 2, 3, 4, 3, 4, 3, 4, 5, 0xFF };
static u8 lbl_804A210C[] = { 6, 6, 7, 7, 7, 7, 7, 7, 7, 6, 0xFF };
static u8* lbl_804A2118[16] = {
    lbl_804A2018, lbl_80539FEC, lbl_80539FFC, lbl_8053A000, lbl_8053A004, lbl_804A2058, lbl_8053A01C, lbl_804A2080,
    lbl_804A20B8, lbl_8053A02C, lbl_8053A030, lbl_8053A038, lbl_804A20D0, lbl_8053A054, lbl_804A2100, lbl_8053A054,
};
static u8* lbl_804A2158[16] = {
    lbl_804A2038, lbl_80539FF4, lbl_8053A00C, lbl_8053A010, lbl_8053A014, lbl_804A206C, lbl_8053A024, lbl_804A209C,
    lbl_804A20C4, lbl_8053A040, lbl_8053A044, lbl_8053A04C, lbl_804A20E8, lbl_8053A05C, lbl_804A210C, lbl_8053A05C,
};

/* The same for the second part. */
static u8 lbl_804A2198[] = { 0, 1, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 0xFF };
static u8 lbl_804A21B8[] = { 8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0xFF };
static u8 lbl_804A21D8[] = { 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0xFF };
static u8 lbl_804A21EC[] = { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0xFF };
static u8 lbl_804A2200[] = { 0, 1, 2, 3, 4, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 4, 11, 12, 13, 0xFF };
static u8 lbl_804A221C[] = { 8, 11, 7, 8, 4, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 9, 40, 0xFF };
static u8 lbl_804A2238[] = { 5, 9, 10, 6, 4, 11, 12, 13, 0xFF };
static u8 lbl_804A2244[] = { 6, 6, 6, 6, 8, 8, 9, 9, 0xFF };
static u8 lbl_804A2250[] = { 0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 4, 5, 6, 4, 5, 6, 4, 5, 6, 4, 5, 6, 0xFF };
static u8 lbl_804A2268[] = { 8, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0xFF };
static u8 lbl_804A2280[] = { 0, 1, 2, 3, 4, 3, 4, 3, 4, 5, 0xFF };
static u8 lbl_804A228C[] = { 6, 6, 7, 7, 7, 7, 7, 7, 7, 6, 0xFF };
static u8* lbl_804A2298[16] = {
    lbl_804A2198, lbl_8053A064, lbl_8053A074, lbl_8053A07C, lbl_8053A080, lbl_804A21D8, lbl_8053A09C, lbl_804A2200,
    lbl_804A2238, lbl_8053A0AC, lbl_8053A0B0, lbl_8053A0B8, lbl_804A2250, lbl_8053A0D4, lbl_804A2280, lbl_8053A0D4,
};
static u8* lbl_804A22D8[16] = {
    lbl_804A21B8, lbl_8053A06C, lbl_8053A088, lbl_8053A090, lbl_8053A094, lbl_804A21EC, lbl_8053A0A4, lbl_804A221C,
    lbl_804A2244, lbl_8053A0C0, lbl_8053A0C4, lbl_8053A0CC, lbl_804A2268, lbl_8053A0DC, lbl_804A228C, lbl_8053A0DC,
};
extern u8 lbl_804A25F0[];
static s32 lbl_804C1BC0[4];
static Vec3f lbl_804C1BD0[4];
static Vec3f lbl_804C1C00[4];
extern f32 lbl_80534C00[]; // atan table
extern f32 lbl_80539D38[]; // __float_nan
extern s32 lbl_80539FE8;
extern u8 lbl_8053AB90;
extern u8 lbl_8053AB91;
extern const f32 lbl_8053E278; // 0.0f
extern const f32 lbl_8053E284; // 0.5f
extern const f32 lbl_8053E298; // 1.0f
extern const f32 lbl_8053E2A0;
extern const f32 lbl_8053E2A8;
extern const f32 lbl_8053E2B0;
extern const f32 lbl_8053E2BC;
extern const f32 lbl_8053E2C0;
extern const f32 lbl_8053E320;
extern const f32 lbl_8053E324;
extern const f32 lbl_8053E328;
extern const f32 lbl_8053E32C;
extern const f64 lbl_8053E348; // 0.5
extern const f64 lbl_8053E350; // 3.0
extern const f64 lbl_8053E358; // 0.0
extern const f32 lbl_8053E360; // 32768.0f / 3.1415927f
extern const f32 lbl_8053E364; // 65536.0f
extern const f32 lbl_8053E368;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_8022DCD8(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80236228(s32 player);
s32 fn_80237774(s32 player);
s32 fn_8023DE58(s32 player);
u8 fn_8023F264(s32 player);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* ptr); /* operator delete */
void fn_801EE434(void* arg0);
void fn_80134DE4(void* arg0, void* arg1, void* arg2);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
UnkEffect* fn_8013CC50(s32 id, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
Vec3f* fn_8023E724(s32 player); /* the player's position */
s32 fn_8022F3DC(s32 player);    /* leader of a player, -1 if none */
void fn_8022CA6C(s32 player, s32 arg1, s32 arg2);
u8 fn_802317F0(s32 player, s32 arg1, Vec3f* pos, Vec3f* arg3, s32 arg4);

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline f32 getLength(f32 x, f32 y) {
    return sqrtf(x * x + y * y);
}

static inline s16 atan2s(f32 y, f32 x) {
    f32 angle = fn_80093340(lbl_80534C00, y, x);
    return angle * lbl_8053E360;
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E298;
}

static inline f32 getRandomF(void) {
    return UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
}

static inline s32 UnkActor_getUnk4(UnkActor* self) {
    return self->unk_0x004;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80196020(UnkActor* self, s32 player) {
    s32 i;

    if (player >= 0) {
        if (self->unk_0x268 < 0) {
            for (i = 0; i < 5; i++) {
                UnkEffect* effect = self->unk_0x328[i];
                if (effect != NULL) {
                    effect->unk_0xF4 |= 1;
                    effect->unk_0x24 = 1;
                    self->unk_0x328[i] = NULL;
                }
            }
            self->unk_0x328[0] = fn_8013CC50(self->unk_0x004, fn_8023E724(player), 0x2A6, 0, 0, 0, 0, 1, lbl_8053E298);
            self->unk_0x328[1] = fn_8013CC50(self->unk_0x004, fn_8023E724(player), 0x2A7, 0, 0, 0, 0, 1, lbl_8053E298);
        }
        if (fn_8022F3DC(player) >= 0) {
            player = fn_8022F3DC(player);
        }
        fn_8022CA6C(player, 5, 0);
        if (fn_802317F0(player, lbl_804C1BC0[player], fn_8023E724(player), &lbl_804C1BD0[player], 6)) {
            self->unk_0x2A8 = lbl_8053E298;
            self->unk_0x234 = 100;
            self->unk_0x230 = 0x22;
        } else {
            self->unk_0x230 = 0x21;
        }
    }
}

#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80196208(UnkActor* self, s32 mode) {
    s32 best = -1;
    s32 i;

    self->unk_0x2FC = -1;
    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && UnkActor_getUnk4(self) == fn_8023DE58(i) && !fn_80230188(i) && !fn_8022DCD8(i)) {
            if ((mode == 0 && fn_80237774(i) >= best) || (mode == 1 && fn_80236228(i) >= best)) {
                f32 dx;
                f32 dy;

                if ((mode == 0 && best == fn_80237774(i)) || (mode == 1 && best == fn_80236228(i))) {
                    if (getRandomF() < lbl_8053E284) {
                        continue;
                    }
                }
                if (mode == 0) {
                    best = fn_80237774(i);
                }
                if (mode == 1) {
                    best = fn_80236228(i);
                }
                dx = fn_8023E724(i)->x - self->mPos.x;
                dy = fn_8023E724(i)->y - self->mPos.y;
                self->unk_0x2F4 = getLength(dx, dy);
                self->unk_0x304 = atan2s(dx, dy);
                self->unk_0x2FC = i;
            }
        }
    }
}
#pragma pop

void fn_801964AC(UnkActor* self) {
    if (self->unk_0x28C != self->unk_0x290) {
        self->unk_0x290 = self->unk_0x28C;
        self->unk_0x2A4 = 0;
        self->mTimers[0] = 0;
        self->mTimers[1] = 0;
        self->mWork[0] = 0;
        self->mWork[1] = 0;
    }

    if (self->mTimers[0] == 0) {
        self->unk_0x284 = lbl_804A2118[self->unk_0x28C][self->mWork[0]];
        self->unk_0x284 += lbl_804A1FF8[self->unk_0x28C];
        self->mTimers[0] = lbl_804A2158[self->unk_0x28C][self->mWork[0]];
        self->mWork[0]++;
        if (self->unk_0x28C == 8) {
            if (self->mWork[2] == 0) {
                if (self->mWork[0] > 2) {
                    self->mWork[0] = 0;
                }
            } else {
                self->unk_0x2A5 = 0;
            }
        }
        if (lbl_804A2118[self->unk_0x28C][self->mWork[0]] == 0xFF) {
            if ((u32)self->unk_0x28C <= 1 || self->unk_0x28C == 5 || self->unk_0x28C == 3 ||
                self->unk_0x28C == 10 || self->unk_0x28C == 12) {
                self->mWork[0] = 0;
                if (self->unk_0x28C == 10 && (self->mTimers[2] != 0 || self->unk_0x230 != 11)) {
                    fn_801F0E34(self, 0x50006, 0);
                }
            } else if (self->unk_0x28C == 6) {
                self->mWork[0] = 4;
            } else {
                self->mWork[0]--;
            }
            self->unk_0x2A4 = 1;
            if (self->unk_0x28C == 2) {
                self->unk_0x28C = 3;
                self->mWork[0] = 0;
            }
            if (self->unk_0x28C == 13 || self->unk_0x28C == 14) {
                self->unk_0x2A4 = 0;
                self->mWork[0] = 0;
                self->unk_0x28C = 9;
            }
            if (self->unk_0x28C == 9) {
                self->unk_0x28C = 10;
                fn_801F0E34(self, 0x50006, 0);
                self->mWork[0] = 0;
            }
        }
    }

    if (self->mTimers[1] == 0) {
        self->unk_0x288 = lbl_804A2298[self->unk_0x28C][self->mWork[1]];
        self->unk_0x288 += lbl_804A1FF8[self->unk_0x28C];
        self->mTimers[1] = lbl_804A22D8[self->unk_0x28C][self->mWork[1]];
        self->mWork[1]++;
        if (self->unk_0x28C == 8 && self->mWork[2] == 0 && self->mWork[1] > 2) {
            self->mWork[1] = 0;
        }
        if (lbl_804A2298[self->unk_0x28C][self->mWork[1]] == 0xFF) {
            if ((u32)self->unk_0x28C <= 1 || self->unk_0x28C == 5 || self->unk_0x28C == 3 ||
                self->unk_0x28C == 10 || self->unk_0x28C == 12) {
                self->mWork[1] = 0;
            } else if (self->unk_0x28C == 6) {
                self->mWork[1] = 4;
            } else {
                self->mWork[1]--;
            }
            if (self->unk_0x28C == 2) {
                self->unk_0x28C = 3;
                self->mWork[1] = 0;
            }
            if (self->unk_0x28C == 13 || self->unk_0x28C == 14) {
                self->mWork[1] = 0;
            }
            if (self->unk_0x28C == 9) {
                self->unk_0x28C = 10;
                self->mWork[1] = 0;
            }
        }
    }
}

UnkActor* fn_80196834(UnkActor* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A25F0;
        for (i = 0; i < 5; i++) {
            fn_801EE434(self->unk_0x328[i]);
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_801968C8(UnkActor* self) {
    s32 i;
    u32 j;

    for (j = 0; j < 10; j++) {
        self->mWork[j] = 0;
    }
    for (j = 0; j < 10; j++) {
        self->mTimers[j] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x318[i] = -1;
    }
    self->unk_0x094 = 0;
    self->unk_0x196 = 1;
    for (i = 0; i < 4; i++) {
        self->unk_0x308[i] = -1;
    }
    self->unk_0x284 = 0;
    self->unk_0x288 = 0;
    self->unk_0x2B4 = 0;
    self->unk_0x29C = 0;
    self->unk_0x28C = 0;
    self->unk_0x290 = 0;
    self->unk_0x2B8.x = self->unk_0x2B8.y = self->unk_0x2B8.z = lbl_8053E278;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053E278;
    self->unk_0x298 = 480;
    self->unk_0x2A0 = 0;
    self->unk_0x2A8 = lbl_8053E278;
    self->unk_0x294 = -1;
    self->unk_0x2F8 = -1;
    self->unk_0x2AC = lbl_8053E2B0;
    self->unk_0x2B0 = lbl_8053E2B0;
    self->unk_0x2A5 = 0;
    self->unk_0x2B6 = lbl_8053E364 * getRandomF();
    Vec3f_copy(&self->unk_0x2DC, &self->mPos);
    Vec3f_copy(&self->unk_0x2E8, &self->mPos);
    self->unk_0x054.x = lbl_8053E298;
    self->unk_0x054.y = lbl_8053E298;
    self->unk_0x054.z = lbl_8053E298;
    self->unk_0x2D0.x = lbl_8053E298;
    self->unk_0x2D0.y = lbl_8053E298;
    self->unk_0x2D0.z = lbl_8053E298;
    self->unk_0x2F4 = lbl_8053E278;
    self->unk_0x300 = 0;
    self->unk_0x2FC = -1;
    self->unk_0x304 = 0;
    for (i = 0; i < 5; i++) {
        self->unk_0x328[i] = NULL;
    }
    self->unk_0x2A4 = 0;
    self->unk_0x2A6 = 1;
    self->unk_0x118 = 2;

    if (self->unk_0x090 == 0) {
        self->unk_0x0B0 = 0x0A040004;
        lbl_8053AB91 = 0;
        lbl_80539FE8 = self->unk_0x004;
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                Vec3f_copy(&lbl_804C1C00[i], fn_8023E724(i));
            }
        }
        lbl_8053AB90 = 0;
        self->unk_0x060 = lbl_8053E2BC;
        self->unk_0x064 = lbl_8053E2BC;
        self->unk_0x068 = lbl_8053E2C0;
        self->unk_0x06C = lbl_8053E2C0;
        self->unk_0x080 = lbl_8053E2BC;
        self->unk_0x084 = lbl_8053E2BC;
        self->unk_0x088 = lbl_8053E2C0;
        self->unk_0x08C = lbl_8053E2A0;
        self->unk_0x230 = 0;
    }
    if (self->unk_0x090 == 10 || self->unk_0x090 == 11 || self->unk_0x090 == 12 || self->unk_0x090 == 13) {
        self->unk_0x060 = lbl_8053E320;
        self->unk_0x064 = lbl_8053E320;
        self->unk_0x068 = lbl_8053E324;
        self->unk_0x06C = lbl_8053E324;
        self->unk_0x080 = lbl_8053E320;
        self->unk_0x084 = lbl_8053E320;
        self->unk_0x088 = lbl_8053E324;
        self->unk_0x08C = lbl_8053E324;
        self->unk_0x230 = 0x1F;
    }
    if (self->unk_0x090 == 20 || self->unk_0x090 == 21 || self->unk_0x090 == 22 || self->unk_0x090 == 23) {
        self->unk_0x060 = lbl_8053E328;
        self->unk_0x064 = lbl_8053E328;
        self->unk_0x068 = lbl_8053E32C;
        self->unk_0x06C = lbl_8053E32C;
        self->unk_0x080 = lbl_8053E328;
        self->unk_0x084 = lbl_8053E328;
        self->unk_0x088 = lbl_8053E32C;
        self->unk_0x08C = lbl_8053E32C;
        self->unk_0x114 = 2;
        self->unk_0x230 = 0x23;
    }
    if (self->unk_0x090 == 1 || self->unk_0x090 == 2 || self->unk_0x090 == 3 || self->unk_0x090 == 4) {
        self->mWork[0] = self->unk_0x090 - 1;
        lbl_804C1BC0[self->mWork[0]] = self->unk_0x004;
        Vec3f_copy(&lbl_804C1BD0[self->mWork[0]], &self->mPos);
        lbl_804C1BD0[self->mWork[0]].y += lbl_8053E2C0;
        self->unk_0x230 = 0x28;
    }
    if (self->unk_0x090 == 31) {
        self->unk_0x0B0 = 0x05000000;
        self->unk_0x230 = 0x2C;
    }
    if (self->unk_0x090 == 30) {
        self->unk_0x0B0 = 0x0A040004;
        self->unk_0x114 = 4;
        self->unk_0x060 = lbl_8053E368;
        self->unk_0x064 = lbl_8053E368;
        self->unk_0x068 = lbl_8053E2A8;
        self->unk_0x06C = lbl_8053E2A8;
        self->unk_0x230 = 0x2A;
    }
}

void fn_80196CF4(UnkStruct_80196CF4* __restrict self, const Vec3f* __restrict pos) {
    self->unk_0x98.x = pos->x;
    self->unk_0x98.y = pos->y;
    self->unk_0x98.z = pos->z;
    self->unk_0xB0.x = pos->x;
    self->unk_0xB0.y = pos->y;
}

void fn_80196D18(UnkStruct_80196CF4* self, f32 x, f32 y) {
    self->unk_0xB0.x = x;
    self->unk_0xB0.y = y;
}

void fn_80196D24(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_80196D30(void* arg0, void* arg1) {
    fn_80134DE4(lbl_8053AAF8, arg0, arg1);
}

void fn_80196D60(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80196D70(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80196D8C(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    fn_802D79E8(fn_802D6A9C(), arg0, arg1, arg2, arg3);
}

