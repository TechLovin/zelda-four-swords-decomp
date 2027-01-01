// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

typedef struct UnkStruct_8053AAF8_04_0C {
    /* 0x00000 */ u8 unk_0x00000[0x131F0];
    /* 0x131F0 */ u8 unk_0x131F0; /* time limit is running */
} UnkStruct_8053AAF8_04_0C; /* the rest isn't known yet */

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkStruct_8053AAF8_04_0C* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x7E - 0x8];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x94 - 0x80];
    /* 0x94 */ u8 unk_0x94;
    /* 0x95 */ u8 unk_0x95;
    /* 0x96 */ u8 unk_0x96;
} UnkStruct_8053AAF8;

typedef struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ f32 mViewMtx[3][4];
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

/* Scene returned by fn_802D6A9C */
typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xC4];
    /* 0xC4 */ s32 mTimeLimit; /* in frames, name inferred */
} UnkScene;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0;
extern void* lbl_8053AF80;
extern const f32 lbl_8054111C; /* 0.0f */

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_8037F1E4(s32 arg0);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 messageIndex, s32 player, s32 arg3);
void fn_8043EDE8(UnkClass_8053AED0* self, s32 arg1);
void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline f32 getViewX(const UnkCamera* camera) {
    f32 x = -camera->mViewMtx[0][3];
    return x;
}

static inline f32 getViewY(const UnkCamera* camera) {
    f32 y = -camera->mViewMtx[1][3];
    return y;
}

static inline void getViewPos(Vec3f* pos) {
    UnkCamera* camera = lbl_8053AB10->unk_0x24;

    pos->x = getViewX(camera);
    pos->y = getViewY(camera);
    pos->z = lbl_8054111C;
}

void fn_802D3A18(UnkScene* self) {
    u8 paused = lbl_8053AAF8->unk_0x94;

    if (lbl_8053AAF8->unk_0x96 != 0) {
        paused = TRUE;
    }
    if (lbl_8053AAF8->unk_0x7E == 0 && fn_8037F1E4(0)) {
        paused = TRUE;
    }

    if (lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x131F0 == 1 && self->mTimeLimit != 0 && !paused) {
        self->mTimeLimit--;
        if (self->mTimeLimit == 1800) {
            if (lbl_8053AAF8->unk_0x7F != 0) {
                fn_8043D67C(lbl_8053AED0, 0x146, 0, 0);
            } else {
                fn_8043D67C(lbl_8053AED0, 0x195, 0, 0);
            }
            fn_80458880(lbl_8053AF80, 0x30, -1);
        } else if (self->mTimeLimit == 660) {
            if (lbl_8053AAF8->unk_0x7F != 0) {
                fn_8043D67C(lbl_8053AED0, 0x147, 0, 0);
            } else {
                fn_8043D67C(lbl_8053AED0, 0x196, 0, 0);
            }
            fn_80458880(lbl_8053AF80, 0x30, -1);
        } else if (self->mTimeLimit == 300) {
            fn_8043EDE8(lbl_8053AED0, self->mTimeLimit / 60);
            fn_80458880(lbl_8053AF80, 0x31, -1);
        } else if (self->mTimeLimit == 240) {
            fn_8043EDE8(lbl_8053AED0, self->mTimeLimit / 60);
            fn_80458880(lbl_8053AF80, 0x32, -1);
        } else if (self->mTimeLimit == 180) {
            fn_8043EDE8(lbl_8053AED0, self->mTimeLimit / 60);
            fn_80458880(lbl_8053AF80, 0x33, -1);
        } else if (self->mTimeLimit == 120) {
            fn_8043EDE8(lbl_8053AED0, self->mTimeLimit / 60);
            fn_80458880(lbl_8053AF80, 0x34, -1);
        } else if (self->mTimeLimit == 60) {
            fn_8043EDE8(lbl_8053AED0, self->mTimeLimit / 60);
            fn_80458880(lbl_8053AF80, 0x35, -1);
        } else if (self->mTimeLimit == 0) {
            Vec3f pos;

            getViewPos(&pos);
            pos.z = lbl_8054111C;
            if (lbl_8053AAF8->unk_0x7F != 0) {
                fn_801F9484(fn_801F856C(), 'TUTM', 0, &pos, 0, -1, -1);
                self->mTimeLimit = 36000;
            } else {
                fn_801F9484(fn_801F856C(), 'TUGF', 0, &pos, 0, -1, -1);
            }
        }
    }
}
