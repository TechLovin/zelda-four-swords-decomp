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

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ JKRArchive* unk_0x4C;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void* fn_80403084(u32 type, const char* name) {
    return lbl_80529DEC.unk_0x4C->getResource(type, name);
}
#pragma cplusplus reset
