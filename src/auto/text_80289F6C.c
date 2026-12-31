// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct ResTIMG {
    /* 0x0 */ u8 format;
    /* 0x1 */ u8 transparency;
    /* 0x2 */ u16 width;
    /* 0x4 */ u16 height;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_80289F6C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 unk_0x00C;
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x90 - 0x14];
    /* 0x090 */ union {
        u32 raw;
        struct {
            u32 unk_0 : 10;
            u32 unk_10 : 5;
            u32 direction : 5; /* 0, 1: along unk_0x23C; 2, 3: along unk_0x238 */
            u32 length : 5;    /* in tiles */
            u32 unk_25 : 7;
        } bits;
    } unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ f32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ ResTIMG* unk_0x240;
    /* 0x244 */ u8 unk_0x244;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_8053A198;
}
#pragma cplusplus reset
