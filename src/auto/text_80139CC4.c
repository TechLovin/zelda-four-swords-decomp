// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: this makes a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkClass_80139CC4_0C {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
};

typedef struct UnkStruct_80139CC4 {
    /* 0x00 */ u8 pad_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ UnkClass_80139CC4_0C* unk_0x0C;
    /* 0x10 */ u8 pad_0x10[0x10];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
} UnkStruct_80139CC4;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x39];
    /* 0x39 */ u8 unk_0x39;
} UnkStruct_8053AB10;

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8013B438(UnkStruct_8053AB10* self);
void fn_8023F2BC(void);
void fn_801F8658(void* self);
void fn_801902D0(void* self);
void fn_8016DA6C(void* self);
}

extern "C" void fn_80139CC4(UnkStruct_80139CC4* self) {
    fn_8013B438(lbl_8053AB10);
    self->unk_0x0C->unk_0x14();
    fn_8013B438(lbl_8053AB10);
    fn_8023F2BC();
    fn_801F8658(self->unk_0x08);
    fn_801902D0(self->unk_0x20);
    if (lbl_8053AB10->unk_0x39 == 0) {
        fn_8016DA6C(self->unk_0x24);
    }
}
