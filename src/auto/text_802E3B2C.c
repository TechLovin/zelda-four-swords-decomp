// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma use_lmw_stmw on
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;
typedef struct JPABaseEmitter JPABaseEmitter;

/* position of the four parts for each type */
const f32 lbl_8046EA10[6][4] = {
    { 0.0f, 64.0f, 0.0f, 64.0f }, { 0.0f, -48.0f, 48.0f, 0.0f },   { 0.0f, 32.0f, 64.0f, 96.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },   { 0.0f, 48.0f, 112.0f, 160.0f }, { 0.0f, 160.0f, 0.0f, 160.0f },
};
const f32 lbl_8046EA70[6][4] = {
    { 0.0f, 0.0f, 64.0f, 64.0f },  { 0.0f, 48.0f, 48.0f, 96.0f }, { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 32.0f, 64.0f, 96.0f }, { 0.0f, 48.0f, 48.0f, 0.0f },  { 0.0f, 0.0f, 96.0f, 96.0f },
};
/* position of the effect from its part */
const f32 lbl_8046EAD0[6][4] = {
    { 32.0f, 0.0f, 0.0f, -32.0f }, { -24.0f, 24.0f, -24.0f, 24.0f }, { 16.0f, 16.0f, 16.0f, -16.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },    { 24.0f, 32.0f, 24.0f, 0.0f },    { 0.0f, 0.0f, 0.0f, 0.0f },
};
const f32 lbl_8046EB30[6][4] = {
    { 0.0f, 32.0f, -32.0f, 0.0f }, { 24.0f, 24.0f, -24.0f, -24.0f }, { 0.0f, 0.0f, 0.0f, 0.0f },
    { 16.0f, 16.0f, 16.0f, 0.0f }, { 24.0f, 0.0f, -24.0f, 0.0f },    { 0.0f, 0.0f, 0.0f, 0.0f },
};
/* effect id, 0 if none */
const u16 lbl_8046EB90[6][4] = {
    { 0x10D, 0x10F, 0x10F, 0x10D }, { 0x10C, 0x10B, 0x10B, 0x10C }, { 0x10E, 0x10E, 0x10E, 0 },
    { 0x110, 0x110, 0x110, 0 },     { 0x10B, 0x10D, 0x10C, 0 },     { 0x106, 0x107, 0x108, 0x109 },
};

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mType;
    /* 0x23C */ s32 mPlayerNum;
    /* 0x240 */ s32 mSwitch;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ Vec3f unk_0x24C;
    /* 0x258 */ Vec3f mPartPos[4];
    /* 0x288 */ s32 unk_0x288[4];
    /* 0x298 */ s32 unk_0x298[4];
    /* 0x2A8 */ s32 unk_0x2A8[4];
    /* 0x2B8 */ u16 mEffectId[4];
    /* 0x2C0 */ u8 unk_0x2C0[0x2C8 - 0x2C0];
    /* 0x2C8 */ JPABaseEmitter* unk_0x2C8[4];
    /* 0x2D8 */ JPABaseEmitter* unk_0x2D8[4];
    /* 0x2E8 */ JPABaseEmitter* unk_0x2E8;
    /* 0x2EC */ JPABaseEmitter* unk_0x2EC;
    /* 0x2F0 */ u8 unk_0x2F0[0x2F4 - 0x2F0];
    /* 0x2F4 */ u8 unk_0x2F4;
} UnkActor; // size unknown here

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;
extern const f32 lbl_805411C8; /* 1.0f */
extern const f32 lbl_805411CC;
extern const f32 lbl_805411D0;
extern const f32 lbl_805411DC;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_80457E54(void* self, s32 arg1);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_802E3B2C(UnkActor* self) {
    s32 i;

    self->mType = self->mParams & 0x1F;
    self->mSwitch = (self->mParams >> 22) & 0x1F;
    self->unk_0x244 = (self->mParams >> 7) & 1;
    self->mPlayerNum = fn_80138A30(lbl_8053AAF8);
    for (i = 0; i < 4; i++) {
        self->unk_0x2C8[i] = NULL;
        self->unk_0x2D8[i] = NULL;
    }
    self->unk_0x2E8 = NULL;
    self->unk_0x2EC = NULL;
    self->unk_0x2F4 = 0xFF;

    if (!fn_802D800C(fn_802D6A9C(), self->mSwitch)) {
        for (i = 0; i < 4; i++) {
            self->mPartPos[i].x = self->mPos.x + lbl_8046EA10[self->mType][i];
            self->mPartPos[i].y = self->mPos.y + lbl_8046EA70[self->mType][i];
            self->mPartPos[i].z = lbl_805411DC;
            self->unk_0x298[i] = 0;
            self->unk_0x2A8[i] = 0;
            self->unk_0x288[i] = 1;
            self->unk_0x2C8[i] =
                fn_8013CC50(self->mLayer, &self->mPartPos[i], 0x10A, 0, 0, NULL, NULL, 1, lbl_805411C8);
        }
        if (self->mType != 5) {
            for (i = 0; i < 4; i++) {
                self->mEffectId[i] = lbl_8046EB90[self->mType][i];
                if (lbl_8046EB90[self->mType][i] != 0) {
                    Vec3f pos;
                    Vec3f_set(&pos, self->mPartPos[i].x + lbl_8046EAD0[self->mType][i],
                              self->mPartPos[i].y + lbl_8046EB30[self->mType][i], self->mPartPos[i].z);
                    self->unk_0x2D8[i] = fn_8013CC50(self->mLayer, &pos, lbl_8046EB90[self->mType][i], 1, 1, NULL,
                                                     NULL, 1, lbl_805411C8);
                }
            }
        }
        self->unk_0x230 = 0;
        self->unk_0x234 = 0;
        self->unk_0x24C.x = self->mPos.x;
        self->unk_0x24C.y = self->mPos.y;
        self->unk_0x24C.z = self->mPos.z;
    } else {
        self->unk_0x24C.x = self->mPos.x;
        self->unk_0x24C.y = self->mPos.y;
        self->unk_0x24C.z = self->mPos.z;
        self->unk_0x230 = 5;
    }

    if (self->mType == 5) {
        Vec3f pos1;
        Vec3f pos2;

        Vec3f_set(&pos1, lbl_805411D0 + self->mPos.x, lbl_805411CC + self->mPos.y, self->mPos.z);
        self->unk_0x2E8 = fn_8013CC50(self->mLayer, &pos1, 0xC6, 0, 0, NULL, NULL, 1, lbl_805411C8);
        Vec3f_set(&pos2, lbl_805411D0 + self->mPos.x, lbl_805411CC + self->mPos.y, self->mPos.z);
        self->unk_0x2EC = fn_8013CC50(self->mLayer, &pos2, 0xC7, 0, 0, NULL, NULL, 1, lbl_805411C8);
    }
    self->unk_0x248 = 0;
    if (self->mType != 5) {
        fn_80457E54(lbl_8053AF80, 1);
    }
}
