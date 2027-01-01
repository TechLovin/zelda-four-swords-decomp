// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkStruct_8021ABC0 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ u8 unk_0xC;
    /* 0xD */ u8 unk_0xD;
} UnkStruct_8021ABC0;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x230 - 0x30];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x258 - 0x250];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B0 - 0x2A8];
    /* 0x2B0 */ s32 unk_0x2B0; // flag to set
    /* 0x2B4 */ u8 unk_0x2B4[0x2BC - 0x2B4];
    /* 0x2BC */ Vec2f unk_0x2BC;
    /* 0x2C4 */ void* unk_0x2C4; // emitter
    /* 0x2C8 */ UnkStruct_8021ABC0 unk_0x2C8;
} UnkActor;

extern void* lbl_8053AED0;
extern const f32 lbl_8053FC5C; /* 0.0f */
extern const f32 lbl_8053FC90; /* 35.0f */
extern const f32 lbl_8053FC94; /* 1.5f */
extern const f32 lbl_8053FC98; /* 60.0f */

/* where the line from pos along angle leaves the box, pushed out by margin */
void fn_801CBB98(const UnkBox* box, const Vec3f* pos, s16 angle, Vec2f* result, f32 margin);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_8021ABC0(UnkStruct_8021ABC0* self);
void fn_8021B5A0(UnkActor* self); /* stops the emitter */
void fn_8021B5C4(UnkActor* self); /* starts the emitter */
UnkScene* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
void fn_8043A0E8(u8 arg0);
void fn_8043A608(void* self);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

static inline BOOL UnkActor_checkFlags(const UnkActor* self, u32 flags) {
    return (self->mFlags & flags) != 0;
}

static inline void UnkActor_setFlags(UnkActor* self, u32 flags) {
    self->mFlags |= flags;
}

static inline void setFlag(s32 flag) {
    if (flag != 0) {
        fn_802D8050(fn_802D6A9C(), flag, TRUE, 0xFF);
    }
}

/* states during which the emitter runs */
static inline u8 isEmitterState(s32 state) {
    u8 result = FALSE;

    switch (state) {
        case 5:
        case 11:
            result = TRUE;
            break;
    }
    return result;
}

void fn_80219AFC(UnkActor* self, s32 state) {
    if (!isEmitterState(self->mState) && isEmitterState(state)) {
        fn_8021B5C4(self);
    } else if (isEmitterState(self->mState) && !isEmitterState(state)) {
        fn_8021B5A0(self);
    }

    switch (self->mState) {
        case 5:
            fn_8021ABC0(&self->unk_0x2C8);
            break;
        case 7:
        case 9:
            setFlag(self->unk_0x2B0);
            if (self->mFlags & 0x10000) {
                fn_8043A0E8(1);
            }
            if (self->mFlags & 0x8000) {
                fn_8043A608(lbl_8053AED0);
                self->mFlags &= ~0x8000;
            }
            break;
    }

    switch (state) {
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        case 4: {
            Vec2f edge;
            const UnkBox* box;
            const Vec3f* pos;
            s16 angle;

            self->unk_0x258 = lbl_8053FC94;
            box = getLayerBox(self->mLayer);
            pos = &self->unk_0x024;
            angle = -0x5556;
            if (UnkActor_checkFlags(self, 0x2000)) {
                angle = 0x5556;
            }
            fn_801CBB98(box, pos, angle, &edge, lbl_8053FC98);
            Vec3f_set(&self->mPos, edge.x, edge.y, lbl_8053FC90);
            break;
        }
        case 5:
            self->unk_0x258 = lbl_8053FC5C;
            fn_801D22DC(&self->mAnim, 2, 0, 0);
            break;
        case 6:
        case 8:
            self->unk_0x258 = lbl_8053FC5C;
            break;
        case 7:
        case 9:
            self->unk_0x258 = lbl_8053FC5C;
            fn_801F0E34(self, 0x4006C, 0);
            break;
        case 10:
            self->unk_0x258 = lbl_8053FC5C;
            self->unk_0x2C8.unk_0xC = 1;
            break;
        case 11:
            self->unk_0x258 = lbl_8053FC5C;
            fn_801D22DC(&self->mAnim, 3, 0, 0);
            break;
        case 12: {
            const UnkBox* box;
            s16 angle;

            self->unk_0x258 = lbl_8053FC94;
            fn_801D22DC(&self->mAnim, 1, 0, 0);
            box = getLayerBox(self->mLayer);
            if (UnkActor_checkFlags(self, 0x10000)) {
                angle = -0x3556;
                UnkActor_setFlags(self, 0x2000);
            } else if (UnkActor_checkFlags(self, 0x2000)) {
                angle = -0x2AAA;
            } else {
                angle = 0x2AAA;
            }
            fn_801CBB98(box, &self->unk_0x024, angle, &self->unk_0x2BC, lbl_8053FC98);
            break;
        }
    }

    self->mStateTimer = 0;
    self->mState = state;
}
