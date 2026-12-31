// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
s32 fn_8037EFB4(s32 index);
s32 fn_803A8DFC(void* self, s32 index) {
    s32 result = 0;

    switch (index) {
        case 0:
            switch (fn_8037EFB4(index)) {
                case 0:
                    result = 1;
                    break;
                case 1:
                    result = 2;
                    break;
                case 2:
                    result = 3;
                    break;
            }
            break;
        case 1:
            switch (fn_8037EFB4(index)) {
                case 0:
                    result = 0;
                    break;
                case 1:
                    result = 2;
                    break;
                case 2:
                    result = 3;
                    break;
            }
            break;
        case 2:
            switch (fn_8037EFB4(index)) {
                case 0:
                    result = 0;
                    break;
                case 1:
                    result = 1;
                    break;
                case 2:
                    result = 3;
                    break;
            }
            break;
        case 3:
            switch (fn_8037EFB4(index)) {
                case 0:
                    result = 0;
                    break;
                case 1:
                    result = 1;
                    break;
                case 2:
                    result = 2;
                    break;
            }
            break;
    }
    return result;
}
