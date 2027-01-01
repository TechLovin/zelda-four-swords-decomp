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

typedef struct UnkStruct_8019C500 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x18];
    /* 0x060 */ f32 unk_0x060[4];
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x080[4];
    /* 0x090 */ s32 unk_0x090;
    /* 0x094 */ u16 unk_0x094;
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x4];
    /* 0x0A0 */ s32 unk_0x0A0; /* actor id */
    /* 0x0A4 */ u8 unk_0x0A4[0xC];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xE4];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ s32 unk_0x244[4];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C; /* actor id */
    /* 0x260 */ s32 unk_0x260; /* 'LIMT' actor id */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ Vec3f unk_0x274;
    /* 0x280 */ Vec3f unk_0x280;
    /* 0x28C */ Vec3f unk_0x28C;
    /* 0x298 */ Vec3f unk_0x298;
    /* 0x2A4 */ Vec3f unk_0x2A4[4];
    /* 0x2D4 */ Vec3f unk_0x2D4[4];
    /* 0x304 */ void* unk_0x304[13];
} UnkStruct_8019C500;

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

/* 'ARRW' actor */
typedef struct UnkArrow_8019C500 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x188];
    /* 0x1A0 */ u32 mTag;
    /* 0x1A4 */ u8 unk_0x1A4[0xC8];
    /* 0x26C */ s32 unk_0x26C;
} UnkArrow_8019C500;

/* 'LIMT' actor */
typedef struct UnkLimit_8019C500 {
    /* 0x000 */ u8 unk_0x000[0x24C];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkLimit_8019C500;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ u8 mGlobalPrmColor[3];
} JPABaseEmitter;

extern u8 lbl_804A28C4[6][3]; /* effect colors */
extern u8 lbl_804A2944[];     /* vtable */
extern s32 lbl_8053A100;
extern void* lbl_8053AAF8;
extern u8 lbl_8053AB98;
extern s32 lbl_8053AB9C;
extern s32 lbl_8053ABA0;
extern s32 lbl_8053ABA4;
extern u8 lbl_8053ABA8;
extern void* lbl_8053AF80;
extern const f32 lbl_8053E370; /* 1.0f */
extern const f32 lbl_8053E380; /* 255.0f */
extern const f32 lbl_8053E388; /* 0.0f */
extern const f32 lbl_8053E3E8; /* -28.0f */
extern const f32 lbl_8053E3EC; /* 32.0f */
extern const f32 lbl_8053E434; /* -8.0f */
extern const f32 lbl_8053E438; /* 8.0f */
extern const f32 lbl_8053E43C; /* 148.0f */

s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80458F9C(void* self, u32 fadeCount);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void UnkLimit_setParams(UnkLimit_8019C500* self, s32 arg1, f32 arg2, s32 arg3) {
    self->unk_0x250 = arg1;
    self->unk_0x254 = arg2;
    self->unk_0x24C = arg3;
}

static inline void JPABaseEmitter_setGlobalPrmColor(JPABaseEmitter* emitter, u8 r, u8 g, u8 b) {
    emitter->mGlobalPrmColor[0] = r;
    emitter->mGlobalPrmColor[1] = g;
    emitter->mGlobalPrmColor[2] = b;
}

void dtor_80084580(void* ptr);
void fn_800EC240(JPAEmitterManager* self, void* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_8013670C(void* self, s32 arg1);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
u8 fn_8013CB44(void* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801EE434(void* arg0);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_80230498(s32 index, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 index);
u8 fn_8023F264(s32 index);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

#define FN_8019CD9C_DEFINED
#pragma defer_codegen on
void fn_8019CD9C(s32 arg0) {
    fn_8013670C(lbl_8053AAF8, arg0);
}
#pragma defer_codegen reset

static inline s32 UnkStruct_8019C500_GetUnk4(UnkStruct_8019C500* self) {
    return self->unk_0x004;
}

void fn_8019C500(UnkStruct_8019C500* self, s32 arg1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && UnkStruct_8019C500_GetUnk4(self) == fn_8023DE58(i)) {
            Vec3f pos;

            pos.x = self->unk_0x2A4[i].x;
            pos.y = self->unk_0x2A4[i].y;
            pos.z = self->unk_0x2A4[i].z;
            if (arg1 == 0) {
                pos.y = lbl_8053E3EC + self->mPos.y;
            }
            fn_80230498(i, &pos, 0x3F, 0xFF, -0x80, -0x80, 1);
        }
    }
}

void fn_8019C5B8(UnkStruct_8019C500* self) {
    s32 id;
    s32 i;
    s32 j;

    if (self->unk_0x090 == 1 && self->mState != 0x49 && fn_801F666C(fn_801F856C(), self->unk_0x25C) != NULL) {
        id = self->unk_0x0A0;
        if (id >= 0) {
            UnkArrow_8019C500* arrow = fn_801F666C(fn_801F856C(), id);

            if (arrow != NULL && arrow->mTag == 'ARRW') {
                self->mPos.x = arrow->mPos.x;
                self->mPos.y = arrow->mPos.y;
                self->mPos.z = arrow->mPos.z;
                if (arrow->unk_0x26C >= 1) {
                    self->unk_0x244[3] = -1;
                    return;
                }
                if (self->unk_0x244[3] == 0) {
                    self->unk_0x244[3] = lbl_8053A100;
                    self->unk_0x244[3]++;
                    for (i = 0; i < 3; i++) {
                        if (self->unk_0x304[i] != NULL) {
                            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

                            fn_800EC240(manager, self->unk_0x304[i]);
                            self->unk_0x304[i] = NULL;
                        }
                    }
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0xB5, 1, 5, NULL, NULL, 1, lbl_8053E370);
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0xB6, 1, 5, NULL, NULL, 1, lbl_8053E370);
                    if (self->unk_0x304[0] == NULL) {
                        self->unk_0x304[0] =
                            fn_8013CC50(self->unk_0x004, &self->mPos, 0x199, 1, 5, NULL, NULL, 1, lbl_8053E370);
                    }
                    if (self->unk_0x304[1] == NULL) {
                        self->unk_0x304[1] =
                            fn_8013CC50(self->unk_0x004, &self->mPos, 0x19A, 1, 5, NULL, NULL, 1, lbl_8053E370);
                    }
                }
                self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053E388;
                self->unk_0x274.x = self->unk_0x274.y = self->unk_0x274.z = lbl_8053E388;
                for (j = 0; j < 13; j++) {
                    fn_8013CB44(self->unk_0x304[j], &self->mPos, 1, 5, 1);
                }
            }
        }
    }
}

UnkStruct_8019C500* fn_8019C7EC(UnkStruct_8019C500* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A2944;
        for (i = 0; i < 13; i++) {
            fn_801EE434(self->unk_0x304[i]);
        }
        if (self->unk_0x090 == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            lbl_8053AB98 = 0;
            lbl_8053ABA8 = 0;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8019C8A4(UnkStruct_8019C500* self) {
    int i;

    lbl_8053ABA8 = 0;
    self->unk_0x060[0] = lbl_8053E434;
    self->unk_0x060[1] = lbl_8053E434;
    self->unk_0x060[2] = lbl_8053E438;
    self->unk_0x060[3] = lbl_8053E438;
    self->unk_0x080[0] = lbl_8053E434;
    self->unk_0x080[1] = lbl_8053E434;
    self->unk_0x080[2] = lbl_8053E438;
    self->unk_0x080[3] = lbl_8053E438;
    for (i = 0; i < 4; i++) {
        self->unk_0x244[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x234[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x2A4[i].x = self->unk_0x2A4[i].y = self->unk_0x2A4[i].z = lbl_8053E388;
        self->unk_0x2D4[i].x = self->unk_0x2D4[i].y = self->unk_0x2D4[i].z = lbl_8053E388;
    }
    self->unk_0x25C = -1;
    self->unk_0x264 = -1;
    self->unk_0x274.x = self->unk_0x274.y = self->unk_0x274.z = lbl_8053E388;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053E388;
    self->unk_0x094 = (self->unk_0x090 >> 4) & 0xF;
    self->unk_0x090 &= 3;
    self->unk_0x26C = lbl_8053E388;
    self->unk_0x270 = lbl_8053E388;
    self->unk_0x268 = 0;
    Vec3f_copy(&self->unk_0x280, &self->mPos);
    Vec3f_copy(&self->unk_0x28C, &self->mPos);
    Vec3f_copy(&self->unk_0x298, &self->mPos);
    for (i = 0; i < 13; i++) {
        self->unk_0x304[i] = NULL;
    }
    lbl_8053AB9C = 0;
    self->unk_0x0B0 = 0xA040004;
    self->unk_0x254 = 0;
    self->unk_0x258 = 5;

    switch (self->unk_0x090) {
        case 0: {
            s32 id;

            self->unk_0x098 = 2;
            lbl_8053AB98 = 0;
            self->unk_0x254 = 0x24;
            lbl_8053ABA0 = 0;
            lbl_8053ABA4 = 0;
            fn_802D7440(fn_802D6A9C(), 0);
            fn_80458F9C(lbl_8053AF80, 60);
            self->unk_0x260 = fn_801F9484(fn_801F856C(), 'LIMT', self->unk_0x004, &self->mPos, 0, -1, -1);
            id = self->unk_0x260;
            if (id >= 0) {
                UnkLimit_8019C500* limit = fn_801F666C(fn_801F856C(), id);

                if (limit != NULL) {
                    UnkLimit_setParams(limit, self->unk_0x198, lbl_8053E3E8, self->unk_0x258);
                }
            }
            if (self->unk_0x304[0] == NULL) {
                self->unk_0x304[0] =
                    fn_8013CC50(self->unk_0x004, &self->unk_0x280, 0x1CA, 0, 0, NULL, NULL, 1, lbl_8053E370);
            }
            if (self->unk_0x304[1] == NULL) {
                self->unk_0x304[1] =
                    fn_8013CC50(self->unk_0x004, &self->unk_0x280, 0x1CB, 0, 0, NULL, NULL, 1, lbl_8053E370);
            }
            self->mPos.y += lbl_8053E43C;
            self->mPos.x = self->unk_0x280.x;
            self->mState = 0;
            break;
        }
        case 1:
            self->unk_0x0B0 = 0xA000000;
            if (self->unk_0x304[0] == NULL) {
                self->unk_0x304[0] =
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0x533, 1, 5, NULL, NULL, 1, lbl_8053E370);
            }
            if (self->unk_0x304[1] == NULL) {
                self->unk_0x304[1] =
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0x534, 1, 5, NULL, NULL, 1, lbl_8053E370);
            }
            if (self->unk_0x304[2] == NULL) {
                self->unk_0x304[2] =
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0x535, 1, 5, NULL, NULL, 1, lbl_8053E370);
            }
            self->mState = 0x46;
            break;
        case 2:
            self->unk_0x270 = lbl_8053E380;
            if (self->unk_0x304[0] == NULL) {
                self->unk_0x304[0] =
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0x32C, 0, 4, NULL, NULL, 1, lbl_8053E370);
                JPABaseEmitter_setGlobalPrmColor(self->unk_0x304[0], lbl_804A28C4[self->unk_0x094][0],
                                                 lbl_804A28C4[self->unk_0x094][1], lbl_804A28C4[self->unk_0x094][2]);
            }
            if (self->unk_0x304[1] == NULL) {
                self->unk_0x304[1] =
                    fn_8013CC50(self->unk_0x004, &self->mPos, 0x184, 0, 4, NULL, NULL, 1, lbl_8053E370);
                JPABaseEmitter_setGlobalPrmColor(self->unk_0x304[1], lbl_804A28C4[self->unk_0x094][0],
                                                 lbl_804A28C4[self->unk_0x094][1], lbl_804A28C4[self->unk_0x094][2]);
            }
            self->mState = 0x4A;
            break;
        case 3:
            self->unk_0x26C = self->mPos.z;
            self->unk_0x234[0] = 9;
            self->mState = 0x4F;
            break;
    }
}

#ifndef FN_8019CD9C_DEFINED
void fn_8019CD9C(s32 arg0) {
    fn_8013670C(lbl_8053AAF8, arg0);
}
#endif
