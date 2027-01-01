// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) { copy(other); }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    void zero();

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum.add(b);
    return sum;
}

struct JPABaseEmitter {
    void setGlobalEnvColor(u8 r, u8 g, u8 b) {
        mGlobalEnvR = r;
        mGlobalEnvG = g;
        mGlobalEnvB = b;
    }

    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ u8 mGlobalEnvR;
    /* 0xBD */ u8 mGlobalEnvG;
    /* 0xBE */ u8 mGlobalEnvB;
    /* 0xBF */ u8 mGlobalEnvA;
};

/* same object as in text_80361DAC.c and text_80361A78.c */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 mParams; // bits 0-2: unk_0x270, bits 3-7: unk_0x250, 0x100: second part
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238; // first frame of the animation
    /* 0x23C */ s32 unk_0x23C; // animation frame
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s8 unk_0x24C;
    /* 0x24D */ s8 mPriority;
    /* 0x24E */ u8 unk_0x24E[0x250 - 0x24E];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s16 unk_0x254;
    /* 0x256 */ u8 unk_0x256[0x258 - 0x256];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 mDirection;
    /* 0x278 */ u8 unk_0x278[0x280 - 0x278];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ const void* unk_0x284;
    /* 0x288 */ Vec3f unk_0x288;
    /* 0x294 */ u8 unk_0x294;
    /* 0x295 */ u8 unk_0x295[0x298 - 0x295];
    /* 0x298 */ const void* unk_0x298;
    /* 0x29C */ UnkActor* mEndm; // the 'ENDM' actor
    /* 0x2A0 */ u8 unk_0x2A0[0x2B0 - 0x2A0];
    /* 0x2B0 */ u8 mIsVisible;
    /* 0x2B1 */ u8 unk_0x2B1[0x2B4 - 0x2B1];
    /* 0x2B4 */ JPABaseEmitter* mEmitter1;
    /* 0x2B8 */ JPABaseEmitter* mEmitter2;
};

struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

// .rodata of the original file, which is still split over several units.
struct UnkRodata_80472848 {
    /* 0x0000 */ u8 unk_0x0000[0x1790]; // sequences pointed to by lbl_804AD900
    /* 0x1790 */ u8 unk_0x1790[0x17C0 - 0x1790];
    /* 0x17C0 */ s32 unk_0x17C0[6]; // first animation frame by unk_0x270 - 1
    /* 0x17D8 */ u8 unk_0x17D8[0x1A48 - 0x17D8];
    /* 0x1A48 */ u8 unk_0x1A48[22]; // by unk_0x250: has a second part
    /* 0x1A5E */ u8 unk_0x1A5E[0x1A98 - 0x1A5E];
    /* 0x1A98 */ u8 unk_0x1A98[6][3]; // emitter color by unk_0x270 - 1
};

// .data of the original file, see text_80362374.c.
struct UnkData_804AD900 {
    /* 0x000 */ const void* unk_0x000[22];
    /* 0x058 */ const void* unk_0x058[22];
    /* 0x0B0 */ const void* unk_0x0B0[22];
};

extern "C" {
extern const UnkRodata_80472848 lbl_80472848;
extern UnkData_804AD900 lbl_804AD900;
// DIAGNOSTIC BEGIN, to be removed: placeholder tables to check the pooled bases
extern const u8 diagRodata0[0x1790] = { 0 };
extern const u8 diagRodata1790[0x30] = { 0 };
extern const s32 diagRodata17C0[6] = { 0 };
extern const u8 diagRodata17D8[0x270] = { 0 };
extern const u8 diagRodata1A48[22] = { 0 };
extern const u8 diagRodata1A60[0x38] = { 0 };
extern const u8 diagRodata1A98[6][3] = { 0 };
const void* diagData0[22] = { diagRodata0 };
const void* diagData58[22] = { diagRodata0 };
const void* diagDataB0[22] = { diagRodata0 };
// DIAGNOSTIC END
extern s8 lbl_8053AD48;        /* lbl_8050BEF8 is initialised */
extern Vec3f lbl_8050BEF8[4];  /* offsets of the 'EETC' actors */
extern const f32 lbl_80542A00; /* 0.0f */
extern const f32 lbl_80542A40; /* 1.0f */
extern const f32 lbl_80542A60; /* -18.0f */
extern const f32 lbl_80542A64;
extern const f32 lbl_80542A68;
extern const f32 lbl_80542A6C;
extern const f32 lbl_80542A70;
extern const f32 lbl_80542A74;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkActorManager* fn_801F856C(void);
s32 fn_801F9484(UnkActorManager* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80230498(s32 index, const Vec3f& pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80360914(UnkActor* self);
void fn_80361ECC(UnkActor* self);
}

inline void Vec3f::zero() {
    x = y = z = lbl_80542A00;
}

static inline void createEetc(UnkActor* self, const Vec3f& pos, s32 params) {
    fn_801F9484(fn_801F856C(), 'EETC', self->mLayer, &pos, params, -1, -1);
}

static inline s32 getCount(const UnkActorManager* self) { return self->mCount; }
static inline UnkActor* getActor(const UnkActorManager* self, s32 index) { return self->mActors[index]; }

/* stores the first 'ENDM' actor whose 0x11C is 1 */
static inline void findEndm(UnkActor* self) {
    s32 count = getCount(fn_801F856C());

    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mName == 'ENDM' && actor->unk_0x11C == 1) {
            self->mEndm = actor;
            break;
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80361ECC(UnkActor* self) {
    self->mVelocity.zero();
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = self->unk_0x248 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = self->unk_0x25C = lbl_80542A00;
    self->unk_0x260 = self->unk_0x264 = 0;
    self->unk_0x268 = lbl_80542A00;
    self->unk_0x26C = lbl_80542A00;
    self->unk_0x270 = self->mParams & 7;
    self->mDirection = 0;
    self->unk_0x250 = (self->mParams >> 3) & 0x1F;
    self->mIsVisible = TRUE;
    self->unk_0x280 = 0;
    self->unk_0x288.zero();
    self->unk_0x294 = 0;
    self->mEmitter1 = 0;
    self->mEmitter2 = 0;
    self->mEndm = 0;

    if (!(self->mParams & 0x100)) {
        if (lbl_80472848.unk_0x1A48[self->unk_0x250] == 1) {
            self->mIsVisible = FALSE;
            fn_801F9484(fn_801F856C(), 'EOWL', self->mLayer, &self->mPos, self->mParams | 0x100, -1, -1);
            self->unk_0x298 = lbl_804AD900.unk_0x0B0[self->unk_0x250];
            self->unk_0x284 = lbl_804AD900.unk_0x058[self->unk_0x250];
        } else {
            self->unk_0x298 = lbl_804AD900.unk_0x0B0[self->unk_0x250];
            self->unk_0x284 = lbl_804AD900.unk_0x058[self->unk_0x250];
        }
    } else {
        self->unk_0x298 = lbl_80472848.unk_0x1790;
        self->unk_0x284 = lbl_804AD900.unk_0x000[self->unk_0x250];
    }

    self->unk_0x24C = 1;
    self->mPriority = 1;
    if (self->unk_0x270 == 0) {
        fn_80360914(self);
    } else {
        self->unk_0x238 = lbl_80472848.unk_0x17C0[self->unk_0x270 - 1];
        fn_80360914(self);
        if (self->mParams & 0x100) {
            self->mEmitter1 = fn_8013CC50(self->mLayer, &self->mPos, 0x32C, self->unk_0x24C, self->mPriority, NULL, NULL, 1,
                                          lbl_80542A40);
            self->mEmitter2 = fn_8013CC50(self->mLayer, &self->mPos, 0x171, self->unk_0x24C, self->mPriority, NULL, NULL, 1,
                                          lbl_80542A40);
            if (self->mEmitter1 != NULL) {
                self->mEmitter1->setGlobalEnvColor(lbl_80472848.unk_0x1A98[self->unk_0x270 - 1][0],
                                                   lbl_80472848.unk_0x1A98[self->unk_0x270 - 1][1],
                                                   lbl_80472848.unk_0x1A98[self->unk_0x270 - 1][2]);
            }
        }
    }

    if (!(self->mParams & 0x100)) {
        if (self->unk_0x250 == 18) {
            fn_801F9484(fn_801F856C(), 'ELK2', self->mLayer, &self->mPos, 0, -1, -1);
            if (!lbl_8053AD48) {
                lbl_8050BEF8[0] = Vec3f(lbl_80542A60, lbl_80542A64, lbl_80542A00);
                lbl_8050BEF8[1] = Vec3f(lbl_80542A68, lbl_80542A64, lbl_80542A00);
                lbl_8050BEF8[2] = Vec3f(lbl_80542A6C, lbl_80542A70, lbl_80542A00);
                lbl_8050BEF8[3] = Vec3f(lbl_80542A74, lbl_80542A70, lbl_80542A00);
                lbl_8053AD48 = 1;
            }
            for (s32 i = 0; i < 4; i++) {
                Vec3f pos = self->mPos + lbl_8050BEF8[i];

                fn_801F9484(fn_801F856C(), 'EETC', self->mLayer, &pos, ((i + 0x26) << 5) | 4 | 0x80000000, -1, -1);
            }
        } else if (self->unk_0x250 == 19) {
            fn_801F9484(fn_801F856C(), 'EETC', self->mLayer, &self->mPos, 0x10, -1, -1);
            self->unk_0x230 = 1;
            fn_80230498(0, Vec3f(lbl_80542A00, lbl_80542A00, lbl_80542A00), self->unk_0x238 + self->unk_0x23C, 0xFF, -0x80,
                        -0x80, 1);
        }
        findEndm(self);
    }
}
#pragma cplusplus reset
