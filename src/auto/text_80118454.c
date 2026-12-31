// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct UnkStruct_80119E5C {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_80119E5C;

typedef struct UnkStruct_801183BC {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
} UnkStruct_801183BC;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern UnkStruct_80119E5C* fn_80119E5C(UnkStruct_80119E5C* self, s16 shouldDelete);

extern DestructorChain lbl_804BC4F8;
extern UnkStruct_80119E5C lbl_804BC504;
extern s8 lbl_8053AA91;
extern const f32 lbl_8053C798;

// Same code as fn_80119DD0, inlined here.
static inline UnkStruct_80119E5C* getInstance(void) {
    if (!lbl_8053AA91) {
        lbl_804BC504.unk_0x0 = 0;
        lbl_804BC504.unk_0x1 = 0;
        lbl_804BC504.unk_0x2 = 0;
        lbl_804BC504.unk_0x8 = 0;
        lbl_804BC504.unk_0xC = 0;
        lbl_804BC504.unk_0x10 = 0;
        lbl_804BC504.unk_0x14 = lbl_8053C798;
        lbl_804BC504.unk_0x18 = lbl_8053C798;
        lbl_804BC504.unk_0x1C = 0;
        lbl_804BC504.unk_0x20 = 0;
        lbl_804BC504.unk_0x24 = 0;
        lbl_804BC504.unk_0x28 = 0;
        lbl_804BC504.unk_0x2C = 0;
        __register_global_object(&lbl_804BC504, fn_80119E5C, &lbl_804BC4F8);
        lbl_8053AA91 = 1;
    }
    return &lbl_804BC504;
}

// Counterpart of fn_801183BC, which clears the same two flags.
void fn_80118454(UnkStruct_801183BC* self) {
    self->unk_0x1 = 1;
    getInstance()->unk_0x1 = 1;
}
