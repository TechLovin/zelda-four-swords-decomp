// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec_8036C750 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec_8036C750;

/* Larger relative of UnkObject_80115590 (text_80115590.c) */
typedef struct UnkObject_8036C750 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 unk_0x236;
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0xC];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ void* unk_0x294[5];
    /* 0x2A8 */ UnkVec_8036C750 unk_0x2A8[6];
    /* 0x2F0 */ s32 unk_0x2F0;
    /* 0x2F4 */ s32 unk_0x2F4;
    /* 0x2F8 */ void* unk_0x2F8[6];
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ u8 unk_0x318[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ void* unk_0x35C[7];
    /* 0x378 */ void* unk_0x378[3];
    /* 0x384 */ void* unk_0x384[5];
    /* 0x398 */ void* unk_0x398;
    /* 0x39C */ void* unk_0x39C[6];
    /* 0x3B4 */ void* unk_0x3B4[2];
    /* 0x3BC */ void* unk_0x3BC[6];
    /* 0x3D4 */ void* unk_0x3D4[6];
    /* 0x3EC */ void* unk_0x3EC[5];
    /* 0x400 */ void* unk_0x400[5];
} UnkObject_8036C750;

extern u8 lbl_804AE088[]; /* vtable */
extern void* lbl_8053AF80;
extern const f32 lbl_80542C6C; /* 0.0f */

void fn_8003B2CC(void); /* vector constructor, empty */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);
void fn_80458F9C(void* self, u32 fadeCount);

/* The original is a C++ constructor: its exception table destroys the member at 0x318 and the base class. */
#pragma cplusplus on
class UnkBase_8010E074 {
public:
    UnkBase_8010E074(void* vt) {
        fn_8010E074(this);
        vtable = vt;
    }
    ~UnkBase_8010E074(); /* dtor_8010E004 */

    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
};

struct UnkVecArray_8036C750 {
    UnkVecArray_8036C750() { fn_80066FFC(mEntries, (void*)fn_8003B2CC, 0, sizeof(UnkVec_8036C750), 6); }

    UnkVec_8036C750 mEntries[6];
};

struct AnimPlayer_801D267C {
    AnimPlayer_801D267C() { fn_801D267C(this); }
    ~AnimPlayer_801D267C(); /* dtor_80105D80 */

    u32 mData[0x38 / 4];
};

/* Larger relative of UnkObject_80115590 (text_80115590.c) */
class UnkActor : public UnkBase_8010E074 {
public:
    inline UnkActor();

    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 unk_0x236;
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0xC];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ void* unk_0x294[5];
    /* 0x2A8 */ UnkVecArray_8036C750 unk_0x2A8;
    /* 0x2F0 */ s32 unk_0x2F0;
    /* 0x2F4 */ s32 unk_0x2F4;
    /* 0x2F8 */ void* unk_0x2F8[6];
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ AnimPlayer_801D267C unk_0x318;
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ void* unk_0x35C[7];
    /* 0x378 */ void* unk_0x378[3];
    /* 0x384 */ void* unk_0x384[5];
    /* 0x398 */ void* unk_0x398;
    /* 0x39C */ void* unk_0x39C[6];
    /* 0x3B4 */ void* unk_0x3B4[2];
    /* 0x3BC */ void* unk_0x3BC[6];
    /* 0x3D4 */ void* unk_0x3D4[6];
    /* 0x3EC */ void* unk_0x3EC[5];
    /* 0x400 */ void* unk_0x400[5];
}; // size 0x414

inline UnkActor::UnkActor()
    : UnkBase_8010E074(lbl_804AE088),
      unk_0x230(0),
      unk_0x234(1),
      unk_0x235(1),
      unk_0x236(0),
      unk_0x237(0),
      unk_0x238(1),
      unk_0x23C(0),
      unk_0x240(0),
      unk_0x244(0),
      unk_0x248(0),
      unk_0x24C(0),
      unk_0x250(lbl_80542C6C),
      unk_0x254(0),
      unk_0x258(0),
      unk_0x25C(-1),
      unk_0x26C(0),
      unk_0x270(0),
      unk_0x274(0),
      unk_0x278(lbl_80542C6C),
      unk_0x27C(lbl_80542C6C),
      unk_0x280(lbl_80542C6C),
      unk_0x284(lbl_80542C6C),
      unk_0x288(lbl_80542C6C),
      unk_0x28C(-1),
      unk_0x290(lbl_80542C6C),
      unk_0x2F0(0),
      unk_0x310(0),
      unk_0x314(0) {
    unk_0x350 = 0;
    unk_0x354 = 0;
    unk_0x358 = 0;
    unk_0x398 = 0;
    for (s32 i = 0; i < 7; i++) {
        unk_0x35C[i] = 0;
        if (i < 2) {
            unk_0x3B4[i] = 0;
        }
        if (i < 3) {
            unk_0x378[i] = 0;
        }
        if (i < 5) {
            unk_0x384[i] = 0;
            unk_0x3EC[i] = 0;
            unk_0x400[i] = 0;
            unk_0x294[i] = 0;
        }
        if (i < 6) {
            unk_0x3BC[i] = 0;
            unk_0x3D4[i] = 0;
            unk_0x39C[i] = 0;
            unk_0x2F8[i] = 0;
        }
    }
    fn_80458F9C(lbl_8053AF80, 60);
}
#pragma cplusplus reset

UnkObject_8036C750* fn_8036C750(UnkObject_8036C750* self) {
    s32 i;

    fn_8010E074(self);
    self->vtable = lbl_804AE088;
    self->unk_0x230 = 0;
    self->unk_0x234 = 1;
    self->unk_0x235 = 1;
    self->unk_0x236 = 0;
    self->unk_0x237 = 0;
    self->unk_0x238 = 1;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = lbl_80542C6C;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = -1;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->unk_0x274 = 0;
    self->unk_0x278 = lbl_80542C6C;
    self->unk_0x27C = lbl_80542C6C;
    self->unk_0x280 = lbl_80542C6C;
    self->unk_0x284 = lbl_80542C6C;
    self->unk_0x288 = lbl_80542C6C;
    self->unk_0x28C = -1;
    self->unk_0x290 = lbl_80542C6C;
    fn_80066FFC(self->unk_0x2A8, (void*)fn_8003B2CC, NULL, sizeof(UnkVec_8036C750), 6);
    self->unk_0x2F0 = 0;
    self->unk_0x310 = 0;
    self->unk_0x314 = 0;
    fn_801D267C(self->unk_0x318);
    self->unk_0x350 = 0;
    self->unk_0x354 = 0;
    self->unk_0x358 = 0;
    self->unk_0x398 = NULL;
    for (i = 0; i < 7; i++) {
        self->unk_0x35C[i] = NULL;
        if (i < 2) {
            self->unk_0x3B4[i] = NULL;
        }
        if (i < 3) {
            self->unk_0x378[i] = NULL;
        }
        if (i < 5) {
            self->unk_0x384[i] = NULL;
            self->unk_0x3EC[i] = NULL;
            self->unk_0x400[i] = NULL;
            self->unk_0x294[i] = NULL;
        }
        if (i < 6) {
            self->unk_0x3BC[i] = NULL;
            self->unk_0x3D4[i] = NULL;
            self->unk_0x39C[i] = NULL;
            self->unk_0x2F8[i] = NULL;
        }
    }
    fn_80458F9C(lbl_8053AF80, 60);
    return self;
}
