// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 lbl_80539E10;
extern u32 lbl_80539E14;
extern u32 lbl_80539E18;
extern u32 lbl_8053A9F8;
extern u32 lbl_8053A9FC;
extern u32 lbl_80539E10; /* SizeOfLoadMatColors */
extern u32 lbl_80539E14; /* SizeOfLoadAmbColors */
extern u32 lbl_80539E18; /* SizeOfLoadColorChans */
extern u32 lbl_8053A9F8; /* SizeOfJ3DColorBlockLightOffLoad */
extern u32 lbl_8053A9FC; /* SizeOfJ3DColorBlockAmbientOnLoad */
void fn_800DF6DC(void) {
    lbl_8053A9F8 = lbl_80539E10 + lbl_80539E18;
    lbl_8053A9FC = lbl_80539E10 + lbl_80539E14 + lbl_80539E18;
}
