// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPart_8035B8C8 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238; // requested state
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
} UnkPart_8035B8C8;

typedef struct UnkStruct_8035B8C8 {
    /* 0x000 */ u8 unk_0x0[0x240];
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x254 - 0x244];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258; // speed of unk_0x240
    /* 0x25C */ f32 unk_0x25C; // speed of unk_0x254
    /* 0x260 */ s32 unk_0x260; // timer
    /* 0x264 */ u8 unk_0x264[0x278 - 0x264];
    /* 0x278 */ s32 mPartIds[7];
} UnkStruct_8035B8C8;

extern const f32 lbl_805428E0; // 1730.0f
extern const f32 lbl_805428E4; // 165.0f

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */

static inline void setPartState(UnkStruct_8035B8C8* self, s32 index, s32 state) {
    if (index == 0) {
        UnkPart_8035B8C8* part = fn_801F666C(fn_801F856C(), self->mPartIds[index]);
        if (part != NULL) {
            part->unk_0x238 = state;
        }
    } else {
        UnkPart_8035B8C8* part = fn_801F666C(fn_801F856C(), self->mPartIds[index]);
        if (part != NULL) {
            part->unk_0x238 = state;
        }
    }
}

static inline void setPartParams(UnkStruct_8035B8C8* self, s32 index, s32 arg2, s32 arg3, s32 arg4) {
    UnkPart_8035B8C8* part = fn_801F666C(fn_801F856C(), self->mPartIds[index]);
    if (part != NULL) {
        part->unk_0x244 = arg2;
        part->unk_0x248 = arg3;
        part->unk_0x24C = arg4;
    }
}

void fn_8035B8C8(UnkStruct_8035B8C8* self) {
    if (self->unk_0x240 > lbl_805428E0) {
        self->unk_0x240 -= self->unk_0x258;
    } else {
        self->unk_0x240 = lbl_805428E0;
    }
    if (self->unk_0x254 < lbl_805428E4) {
        self->unk_0x254 += self->unk_0x25C;
    } else {
        self->unk_0x254 = lbl_805428E4;
    }

    if (self->unk_0x260 == 240) {
        s32 i;
        setPartState(self, 0, 1);
        setPartParams(self, 0, 0, 0, 0);
        for (i = 1; i <= 6; i++) {
            setPartState(self, i, 1);
            setPartParams(self, i, 0, 8, 0);
        }
    } else if (self->unk_0x260 == 1) {
        s32 i;
        setPartState(self, 0, 3);
        for (i = 1; i <= 6; i++) {
            setPartState(self, i, 3);
        }
    } else {
        UnkPart_8035B8C8* part = fn_801F666C(fn_801F856C(), self->mPartIds[5]);
        if (part != NULL && part->unk_0x230 == 2 && part->unk_0x234 == 0) {
            s32 i;
            for (i = 1; i <= 6; i++) {
                setPartState(self, i, 1);
            }
        }
    }
}
