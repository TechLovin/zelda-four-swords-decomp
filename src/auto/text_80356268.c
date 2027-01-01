/* Functions from 0x80356268 to 0x80356514, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkStruct_80356268 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x04 */ Vec3f unk_0x04;
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_80356268; // size 0x14

// The log actor of text_80354D64.c and text_80355610.c
typedef struct UnkActor_80356268 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ Box2f mBounds; // relative to the position
    /* 0x070 */ Box2f unk_0x070;
    /* 0x080 */ Box2f unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x1A4 - 0xBC];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ s32 unk_0x244[4];
    /* 0x254 */ s32 unk_0x254[4];
    /* 0x264 */ u8 unk_0x264[4];
    /* 0x268 */ UnkStruct_80356268 unk_0x268[4];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0; // 1: the log is drawn turned by 90 degrees
    /* 0x2C4 */ s32 unk_0x2C4; // which log texture
    /* 0x2C8 */ s32 unk_0x2C8; // 0: log, 1: sprite
    /* 0x2CC */ u8 unk_0x2CC;
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ Vec3f unk_0x2D4;
    /* 0x2E0 */ s32 unk_0x2E0;
} UnkActor_80356268;

extern const f32 lbl_80542790; // 0.0f
extern const f32 lbl_805427B4;
extern const f32 lbl_805427B8;
extern const f32 lbl_805427BC;
extern const f32 lbl_805427C0;
extern const f32 lbl_805427C4;
extern const f32 lbl_805427C8;
extern const f32 lbl_805427CC;
extern const f32 lbl_805427D0;
extern const f32 lbl_805427D4;
extern const f32 lbl_805427D8;
extern const f32 lbl_805427DC;

static inline void Box2f_set(Box2f* box, f32 minX, f32 minY, f32 maxX, f32 maxY) {
    box->minX = minX;
    box->minY = minY;
    box->maxX = maxX;
    box->maxY = maxY;
}

void fn_80356268(UnkActor_80356268* self) {
    s32 i;

    self->unk_0x2C0 = self->mParams & 1;
    self->unk_0x2C4 = (self->mParams >> 4) & 1;
    self->unk_0x2C8 = (self->mParams >> 8) & 1;
    self->unk_0x1A4 = 2;

    switch (self->unk_0x2C8) {
        case 0:
            switch (self->unk_0x2C0) {
                case 0:
                    switch (self->unk_0x2C4) {
                        case 0:
                            Box2f_set(&self->mBounds, lbl_805427B4, lbl_805427B8, lbl_805427BC, lbl_805427C0);
                            Box2f_set(&self->unk_0x080, lbl_805427C4, lbl_805427B8, lbl_805427C8, lbl_805427C0);
                            break;
                        case 1:
                            Box2f_set(&self->mBounds, lbl_805427B4, lbl_805427CC, lbl_805427BC, lbl_805427D0);
                            Box2f_set(&self->unk_0x080, lbl_805427C4, lbl_805427D4, lbl_805427C8, lbl_805427D8);
                            break;
                    }
                    break;
                case 1:
                    switch (self->unk_0x2C4) {
                        case 0:
                            Box2f_set(&self->mBounds, lbl_805427B8, lbl_805427B4, lbl_805427C0, lbl_805427BC);
                            Box2f_set(&self->unk_0x080, lbl_805427B8, lbl_805427C4, lbl_805427C0, lbl_805427C8);
                            break;
                        case 1:
                            Box2f_set(&self->mBounds, lbl_805427CC, lbl_805427B4, lbl_805427D0, lbl_805427BC);
                            Box2f_set(&self->unk_0x080, lbl_805427D4, lbl_805427C4, lbl_805427D8, lbl_805427C8);
                            break;
                    }
                    break;
            }
            break;
        case 1:
            Box2f_set(&self->mBounds, lbl_805427D4, lbl_805427DC, lbl_805427D8, lbl_805427C0);
            Box2f_set(&self->unk_0x080, lbl_805427D4, lbl_805427DC, lbl_805427D8, lbl_805427C0);
            Box2f_set(&self->unk_0x070, lbl_805427D4, lbl_805427DC, lbl_805427D8, lbl_805427C0);
            break;
    }

    for (i = 0; i < 4; i++) {
        self->unk_0x234[i] = -1;
        self->unk_0x264[i] = 0;
        self->unk_0x268[i].unk_0x00 = 1;
        self->unk_0x268[i].unk_0x04.x = self->unk_0x268[i].unk_0x04.y = self->unk_0x268[i].unk_0x04.z = lbl_80542790;
        self->unk_0x268[i].unk_0x10 = 0;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x254[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x244[i] = 0;
    }
    self->unk_0x0B8 = 2;
    self->unk_0x230 = 0;
    self->unk_0x2B8 = 0;
    self->unk_0x2BC = 0;
    self->unk_0x2D0 = -1;
    self->unk_0x2D4.x = self->unk_0x2D4.y = self->unk_0x2D4.z = lbl_80542790;
    self->unk_0x2CC = 0;
    self->unk_0x2E0 = 0;
}
