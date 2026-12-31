// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkObject_8027BC90 {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkObject_8027BC90;

typedef struct UnkPlayer_8027BC90 {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x8];
    /* 0x0010 */ f32 unk_0x10;
    /* 0x0014 */ u8 unk_0x14[0x3EF];
    /* 0x0403 */ u8 unk_0x403;
    /* 0x0404 */ u8 unk_0x404[0x8];
    /* 0x040C */ s32 unk_0x40C;
    /* 0x0410 */ u8 unk_0x410[0x89D];
    /* 0x0CAD */ u8 unk_0xCAD;
    /* 0x0CAE */ u8 unk_0xCAE;
    /* 0x0CAF */ u8 unk_0xCAF;
    /* 0x0CB0 */ u8 unk_0xCB0[0x594];
    /* 0x1244 */ s32 mState;
    /* 0x1248 */ u8 unk_0x1248[0x2C];
    /* 0x1274 */ JPABaseEmitter* unk_0x1274;
    /* 0x1278 */ u8 unk_0x1278[0x14];
    /* 0x128C */ JPABaseEmitter* unk_0x128C;
    /* 0x1290 */ u8 unk_0x1290[0x20];
    /* 0x12B0 */ JPABaseEmitter* unk_0x12B0;
    /* 0x12B4 */ JPABaseEmitter* unk_0x12B4;
    /* 0x12B8 */ JPABaseEmitter* unk_0x12B8;
    /* 0x12BC */ u8 unk_0x12BC[0x4];
    /* 0x12C0 */ s32 unk_0x12C0;
} UnkPlayer_8027BC90;

extern const f32 lbl_8054028C; /* 0.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_8022E438(s32 index, s32 otherIndex);
void fn_802356B8(s32 index);

static inline void JPABaseEmitter_quitImmortalEmitter(JPABaseEmitter* emitter) {
    emitter->mFlags &= ~0x40;
}

static inline void JPABaseEmitter_becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mFlags |= 1;
    emitter->mMaxFrame = 1;
}

void fn_8027BC90(UnkPlayer_8027BC90* self) {
    UnkObject_8027BC90* obj;
    s32 id;
    s32 i;

    if (self->unk_0x1274 != NULL) {
        JPABaseEmitter_quitImmortalEmitter(self->unk_0x1274);
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x1274);
        self->unk_0x1274 = NULL;
    }
    if (self->unk_0x128C != NULL) {
        JPABaseEmitter_quitImmortalEmitter(self->unk_0x128C);
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x128C);
        self->unk_0x128C = NULL;
    }
    if (self->unk_0x12B0 != NULL) {
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x12B0);
        self->unk_0x12B0 = NULL;
    }
    if (self->unk_0x12B4 != NULL) {
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x12B4);
        self->unk_0x12B4 = NULL;
    }
    if (self->unk_0x12B8 != NULL) {
        JPABaseEmitter_becomeInvalidEmitter(self->unk_0x12B8);
        self->unk_0x12B8 = NULL;
    }
    id = self->unk_0x12C0;
    if (id >= 0) {
        obj = fn_801F666C(fn_801F856C(), id);
        if (obj != NULL) {
            obj->unk_0x11C = 0;
        }
        self->unk_0x12C0 = -1;
    }
    if (self->mState != 0xF) {
        self->unk_0x10 = lbl_8054028C;
    }
    if (self->unk_0xCAE == 1) {
        for (i = 0; i < 4; i++) {
            if (i != self->mIndex && fn_8022E438(self->mIndex, i)) {
                fn_802356B8(i);
            }
        }
    }
    if (self->unk_0xCAE == 1 || self->unk_0xCAF == 1 || (self->mState != 0x38 && self->mState != 0x37)) {
        self->unk_0xCAD = 0;
        self->unk_0x403 = 0;
    }
    self->unk_0xCAE = 0;
    self->unk_0xCAF = 0;
    self->unk_0x40C = 0;
}
