// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
    /* 0x1C */ virtual u32 readResource(void* buffer, u32 bufferSize, const char* path);
    /* 0x20 */ virtual u32 readResource(void* buffer, u32 bufferSize, u32 type, const char* name);
    /* 0x24 */ virtual void removeResourceAll();
    /* 0x28 */ virtual bool removeResource(void* resource);
    /* 0x2C */ virtual bool detachResource(void* resource);
    /* 0x30 */ virtual u32 getResSize(const void* resource) const;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

/* a file queued for transfer to a player's GBA */
struct UnkTransfer {
    /* 0x000 */ char fileName[0x100];
    /* 0x100 */ s32 sizeInWords;
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ u8 pad_0x108[0x4];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 id;
    /* 0x114 */ u32 gbaAddress;
    /* 0x118 */ u8 unk_0x118;
    /* 0x119 */ u8 unk_0x119;
    /* 0x11A */ u8 unk_0x11A;
}; /* size 0x11C */

extern "C" {
extern UnkTransfer lbl_804FBC18[4][32]; /* ring buffer per player */
extern s32 lbl_80504A28[4];             /* next entry per player */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
u32 fn_80403284(const char* name); /* resource size */
}
#pragma cplusplus reset
