/* gsys_input.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

DIOBJECTDATAFORMAT c_rgodfDIJoystick[44] = {
    {.pguid = &GUID_XAxis, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_YAxis, .dwOfs = 4, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_ZAxis, .dwOfs = 8, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_RxAxis, .dwOfs = 12, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_RyAxis, .dwOfs = 16, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_RzAxis, .dwOfs = 20, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_Slider, .dwOfs = 24, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_Slider, .dwOfs = 28, .dwType = 0x80ffff03u, .dwFlags = 256},
    {.pguid = &GUID_POV, .dwOfs = 32, .dwType = 0x80ffff10u},
    {.pguid = &GUID_POV, .dwOfs = 36, .dwType = 0x80ffff10u},
    {.pguid = &GUID_POV, .dwOfs = 40, .dwType = 0x80ffff10u},
    {.pguid = &GUID_POV, .dwOfs = 44, .dwType = 0x80ffff10u},
    {.dwOfs = 48, .dwType = 0x80ffff0cu},
    {.dwOfs = 49, .dwType = 0x80ffff0cu},
    {.dwOfs = 50, .dwType = 0x80ffff0cu},
    {.dwOfs = 51, .dwType = 0x80ffff0cu},
    {.dwOfs = 52, .dwType = 0x80ffff0cu},
    {.dwOfs = 53, .dwType = 0x80ffff0cu},
    {.dwOfs = 54, .dwType = 0x80ffff0cu},
    {.dwOfs = 55, .dwType = 0x80ffff0cu},
    {.dwOfs = 56, .dwType = 0x80ffff0cu},
    {.dwOfs = 57, .dwType = 0x80ffff0cu},
    {.dwOfs = 58, .dwType = 0x80ffff0cu},
    {.dwOfs = 59, .dwType = 0x80ffff0cu},
    {.dwOfs = 60, .dwType = 0x80ffff0cu},
    {.dwOfs = 61, .dwType = 0x80ffff0cu},
    {.dwOfs = 62, .dwType = 0x80ffff0cu},
    {.dwOfs = 63, .dwType = 0x80ffff0cu},
    {.dwOfs = 64, .dwType = 0x80ffff0cu},
    {.dwOfs = 65, .dwType = 0x80ffff0cu},
    {.dwOfs = 66, .dwType = 0x80ffff0cu},
    {.dwOfs = 67, .dwType = 0x80ffff0cu},
    {.dwOfs = 68, .dwType = 0x80ffff0cu},
    {.dwOfs = 69, .dwType = 0x80ffff0cu},
    {.dwOfs = 70, .dwType = 0x80ffff0cu},
    {.dwOfs = 71, .dwType = 0x80ffff0cu},
    {.dwOfs = 72, .dwType = 0x80ffff0cu},
    {.dwOfs = 73, .dwType = 0x80ffff0cu},
    {.dwOfs = 74, .dwType = 0x80ffff0cu},
    {.dwOfs = 75, .dwType = 0x80ffff0cu},
    {.dwOfs = 76, .dwType = 0x80ffff0cu},
    {.dwOfs = 77, .dwType = 0x80ffff0cu},
    {.dwOfs = 78, .dwType = 0x80ffff0cu},
    {.dwOfs = 79, .dwType = 0x80ffff0cu}
};
DIDATAFORMAT c_dfDIJoystick = {
    .dwSize = 24,
    .dwObjSize = 16,
    .dwFlags = 1,
    .dwDataSize = 80,
    .dwNumObjs = 44,
    .rgodf = c_rgodfDIJoystick
};
DIOBJECTDATAFORMAT c_rgodfDIMouse[7] = {
    {.pguid = &GUID_XAxis, .dwType = 0xffff03},
    {.pguid = &GUID_YAxis, .dwOfs = 4, .dwType = 0xffff03},
    {.pguid = &GUID_ZAxis, .dwOfs = 8, .dwType = 0x80ffff03u},
    {.dwOfs = 12, .dwType = 0xffff0c},
    {.dwOfs = 13, .dwType = 0xffff0c},
    {.dwOfs = 14, .dwType = 0x80ffff0cu},
    {.dwOfs = 15, .dwType = 0x80ffff0cu}
};
DIDATAFORMAT c_dfDIMouse = {
    .dwSize = 24,
    .dwObjSize = 16,
    .dwFlags = 2,
    .dwDataSize = 16,
    .dwNumObjs = 7,
    .rgodf = c_rgodfDIMouse
};
DIOBJECTDATAFORMAT c_rgodfDIKeyboard[256] = {
    {.pguid = &GUID_Key, .dwType = 0x8000000cu},
    {.pguid = &GUID_Key, .dwOfs = 1, .dwType = 0x8000010cu},
    {.pguid = &GUID_Key, .dwOfs = 2, .dwType = 0x8000020cu},
    {.pguid = &GUID_Key, .dwOfs = 3, .dwType = 0x8000030cu},
    {.pguid = &GUID_Key, .dwOfs = 4, .dwType = 0x8000040cu},
    {.pguid = &GUID_Key, .dwOfs = 5, .dwType = 0x8000050cu},
    {.pguid = &GUID_Key, .dwOfs = 6, .dwType = 0x8000060cu},
    {.pguid = &GUID_Key, .dwOfs = 7, .dwType = 0x8000070cu},
    {.pguid = &GUID_Key, .dwOfs = 8, .dwType = 0x8000080cu},
    {.pguid = &GUID_Key, .dwOfs = 9, .dwType = 0x8000090cu},
    {.pguid = &GUID_Key, .dwOfs = 10, .dwType = 0x80000a0cu},
    {.pguid = &GUID_Key, .dwOfs = 11, .dwType = 0x80000b0cu},
    {.pguid = &GUID_Key, .dwOfs = 12, .dwType = 0x80000c0cu},
    {.pguid = &GUID_Key, .dwOfs = 13, .dwType = 0x80000d0cu},
    {.pguid = &GUID_Key, .dwOfs = 14, .dwType = 0x80000e0cu},
    {.pguid = &GUID_Key, .dwOfs = 15, .dwType = 0x80000f0cu},
    {.pguid = &GUID_Key, .dwOfs = 16, .dwType = 0x8000100cu},
    {.pguid = &GUID_Key, .dwOfs = 17, .dwType = 0x8000110cu},
    {.pguid = &GUID_Key, .dwOfs = 18, .dwType = 0x8000120cu},
    {.pguid = &GUID_Key, .dwOfs = 19, .dwType = 0x8000130cu},
    {.pguid = &GUID_Key, .dwOfs = 20, .dwType = 0x8000140cu},
    {.pguid = &GUID_Key, .dwOfs = 21, .dwType = 0x8000150cu},
    {.pguid = &GUID_Key, .dwOfs = 22, .dwType = 0x8000160cu},
    {.pguid = &GUID_Key, .dwOfs = 23, .dwType = 0x8000170cu},
    {.pguid = &GUID_Key, .dwOfs = 24, .dwType = 0x8000180cu},
    {.pguid = &GUID_Key, .dwOfs = 25, .dwType = 0x8000190cu},
    {.pguid = &GUID_Key, .dwOfs = 26, .dwType = 0x80001a0cu},
    {.pguid = &GUID_Key, .dwOfs = 27, .dwType = 0x80001b0cu},
    {.pguid = &GUID_Key, .dwOfs = 28, .dwType = 0x80001c0cu},
    {.pguid = &GUID_Key, .dwOfs = 29, .dwType = 0x80001d0cu},
    {.pguid = &GUID_Key, .dwOfs = 30, .dwType = 0x80001e0cu},
    {.pguid = &GUID_Key, .dwOfs = 31, .dwType = 0x80001f0cu},
    {.pguid = &GUID_Key, .dwOfs = 32, .dwType = 0x8000200cu},
    {.pguid = &GUID_Key, .dwOfs = 33, .dwType = 0x8000210cu},
    {.pguid = &GUID_Key, .dwOfs = 34, .dwType = 0x8000220cu},
    {.pguid = &GUID_Key, .dwOfs = 35, .dwType = 0x8000230cu},
    {.pguid = &GUID_Key, .dwOfs = 36, .dwType = 0x8000240cu},
    {.pguid = &GUID_Key, .dwOfs = 37, .dwType = 0x8000250cu},
    {.pguid = &GUID_Key, .dwOfs = 38, .dwType = 0x8000260cu},
    {.pguid = &GUID_Key, .dwOfs = 39, .dwType = 0x8000270cu},
    {.pguid = &GUID_Key, .dwOfs = 40, .dwType = 0x8000280cu},
    {.pguid = &GUID_Key, .dwOfs = 41, .dwType = 0x8000290cu},
    {.pguid = &GUID_Key, .dwOfs = 42, .dwType = 0x80002a0cu},
    {.pguid = &GUID_Key, .dwOfs = 43, .dwType = 0x80002b0cu},
    {.pguid = &GUID_Key, .dwOfs = 44, .dwType = 0x80002c0cu},
    {.pguid = &GUID_Key, .dwOfs = 45, .dwType = 0x80002d0cu},
    {.pguid = &GUID_Key, .dwOfs = 46, .dwType = 0x80002e0cu},
    {.pguid = &GUID_Key, .dwOfs = 47, .dwType = 0x80002f0cu},
    {.pguid = &GUID_Key, .dwOfs = 48, .dwType = 0x8000300cu},
    {.pguid = &GUID_Key, .dwOfs = 49, .dwType = 0x8000310cu},
    {.pguid = &GUID_Key, .dwOfs = 50, .dwType = 0x8000320cu},
    {.pguid = &GUID_Key, .dwOfs = 51, .dwType = 0x8000330cu},
    {.pguid = &GUID_Key, .dwOfs = 52, .dwType = 0x8000340cu},
    {.pguid = &GUID_Key, .dwOfs = 53, .dwType = 0x8000350cu},
    {.pguid = &GUID_Key, .dwOfs = 54, .dwType = 0x8000360cu},
    {.pguid = &GUID_Key, .dwOfs = 55, .dwType = 0x8000370cu},
    {.pguid = &GUID_Key, .dwOfs = 56, .dwType = 0x8000380cu},
    {.pguid = &GUID_Key, .dwOfs = 57, .dwType = 0x8000390cu},
    {.pguid = &GUID_Key, .dwOfs = 58, .dwType = 0x80003a0cu},
    {.pguid = &GUID_Key, .dwOfs = 59, .dwType = 0x80003b0cu},
    {.pguid = &GUID_Key, .dwOfs = 60, .dwType = 0x80003c0cu},
    {.pguid = &GUID_Key, .dwOfs = 61, .dwType = 0x80003d0cu},
    {.pguid = &GUID_Key, .dwOfs = 62, .dwType = 0x80003e0cu},
    {.pguid = &GUID_Key, .dwOfs = 63, .dwType = 0x80003f0cu},
    {.pguid = &GUID_Key, .dwOfs = 64, .dwType = 0x8000400cu},
    {.pguid = &GUID_Key, .dwOfs = 65, .dwType = 0x8000410cu},
    {.pguid = &GUID_Key, .dwOfs = 66, .dwType = 0x8000420cu},
    {.pguid = &GUID_Key, .dwOfs = 67, .dwType = 0x8000430cu},
    {.pguid = &GUID_Key, .dwOfs = 68, .dwType = 0x8000440cu},
    {.pguid = &GUID_Key, .dwOfs = 69, .dwType = 0x8000450cu},
    {.pguid = &GUID_Key, .dwOfs = 70, .dwType = 0x8000460cu},
    {.pguid = &GUID_Key, .dwOfs = 71, .dwType = 0x8000470cu},
    {.pguid = &GUID_Key, .dwOfs = 72, .dwType = 0x8000480cu},
    {.pguid = &GUID_Key, .dwOfs = 73, .dwType = 0x8000490cu},
    {.pguid = &GUID_Key, .dwOfs = 74, .dwType = 0x80004a0cu},
    {.pguid = &GUID_Key, .dwOfs = 75, .dwType = 0x80004b0cu},
    {.pguid = &GUID_Key, .dwOfs = 76, .dwType = 0x80004c0cu},
    {.pguid = &GUID_Key, .dwOfs = 77, .dwType = 0x80004d0cu},
    {.pguid = &GUID_Key, .dwOfs = 78, .dwType = 0x80004e0cu},
    {.pguid = &GUID_Key, .dwOfs = 79, .dwType = 0x80004f0cu},
    {.pguid = &GUID_Key, .dwOfs = 80, .dwType = 0x8000500cu},
    {.pguid = &GUID_Key, .dwOfs = 81, .dwType = 0x8000510cu},
    {.pguid = &GUID_Key, .dwOfs = 82, .dwType = 0x8000520cu},
    {.pguid = &GUID_Key, .dwOfs = 83, .dwType = 0x8000530cu},
    {.pguid = &GUID_Key, .dwOfs = 84, .dwType = 0x8000540cu},
    {.pguid = &GUID_Key, .dwOfs = 85, .dwType = 0x8000550cu},
    {.pguid = &GUID_Key, .dwOfs = 86, .dwType = 0x8000560cu},
    {.pguid = &GUID_Key, .dwOfs = 87, .dwType = 0x8000570cu},
    {.pguid = &GUID_Key, .dwOfs = 88, .dwType = 0x8000580cu},
    {.pguid = &GUID_Key, .dwOfs = 89, .dwType = 0x8000590cu},
    {.pguid = &GUID_Key, .dwOfs = 90, .dwType = 0x80005a0cu},
    {.pguid = &GUID_Key, .dwOfs = 91, .dwType = 0x80005b0cu},
    {.pguid = &GUID_Key, .dwOfs = 92, .dwType = 0x80005c0cu},
    {.pguid = &GUID_Key, .dwOfs = 93, .dwType = 0x80005d0cu},
    {.pguid = &GUID_Key, .dwOfs = 94, .dwType = 0x80005e0cu},
    {.pguid = &GUID_Key, .dwOfs = 95, .dwType = 0x80005f0cu},
    {.pguid = &GUID_Key, .dwOfs = 96, .dwType = 0x8000600cu},
    {.pguid = &GUID_Key, .dwOfs = 97, .dwType = 0x8000610cu},
    {.pguid = &GUID_Key, .dwOfs = 98, .dwType = 0x8000620cu},
    {.pguid = &GUID_Key, .dwOfs = 99, .dwType = 0x8000630cu},
    {.pguid = &GUID_Key, .dwOfs = 100, .dwType = 0x8000640cu},
    {.pguid = &GUID_Key, .dwOfs = 101, .dwType = 0x8000650cu},
    {.pguid = &GUID_Key, .dwOfs = 102, .dwType = 0x8000660cu},
    {.pguid = &GUID_Key, .dwOfs = 103, .dwType = 0x8000670cu},
    {.pguid = &GUID_Key, .dwOfs = 104, .dwType = 0x8000680cu},
    {.pguid = &GUID_Key, .dwOfs = 105, .dwType = 0x8000690cu},
    {.pguid = &GUID_Key, .dwOfs = 106, .dwType = 0x80006a0cu},
    {.pguid = &GUID_Key, .dwOfs = 107, .dwType = 0x80006b0cu},
    {.pguid = &GUID_Key, .dwOfs = 108, .dwType = 0x80006c0cu},
    {.pguid = &GUID_Key, .dwOfs = 109, .dwType = 0x80006d0cu},
    {.pguid = &GUID_Key, .dwOfs = 110, .dwType = 0x80006e0cu},
    {.pguid = &GUID_Key, .dwOfs = 111, .dwType = 0x80006f0cu},
    {.pguid = &GUID_Key, .dwOfs = 112, .dwType = 0x8000700cu},
    {.pguid = &GUID_Key, .dwOfs = 113, .dwType = 0x8000710cu},
    {.pguid = &GUID_Key, .dwOfs = 114, .dwType = 0x8000720cu},
    {.pguid = &GUID_Key, .dwOfs = 115, .dwType = 0x8000730cu},
    {.pguid = &GUID_Key, .dwOfs = 116, .dwType = 0x8000740cu},
    {.pguid = &GUID_Key, .dwOfs = 117, .dwType = 0x8000750cu},
    {.pguid = &GUID_Key, .dwOfs = 118, .dwType = 0x8000760cu},
    {.pguid = &GUID_Key, .dwOfs = 119, .dwType = 0x8000770cu},
    {.pguid = &GUID_Key, .dwOfs = 120, .dwType = 0x8000780cu},
    {.pguid = &GUID_Key, .dwOfs = 121, .dwType = 0x8000790cu},
    {.pguid = &GUID_Key, .dwOfs = 122, .dwType = 0x80007a0cu},
    {.pguid = &GUID_Key, .dwOfs = 123, .dwType = 0x80007b0cu},
    {.pguid = &GUID_Key, .dwOfs = 124, .dwType = 0x80007c0cu},
    {.pguid = &GUID_Key, .dwOfs = 125, .dwType = 0x80007d0cu},
    {.pguid = &GUID_Key, .dwOfs = 126, .dwType = 0x80007e0cu},
    {.pguid = &GUID_Key, .dwOfs = 127, .dwType = 0x80007f0cu},
    {.pguid = &GUID_Key, .dwOfs = 128, .dwType = 0x8000800cu},
    {.pguid = &GUID_Key, .dwOfs = 129, .dwType = 0x8000810cu},
    {.pguid = &GUID_Key, .dwOfs = 130, .dwType = 0x8000820cu},
    {.pguid = &GUID_Key, .dwOfs = 131, .dwType = 0x8000830cu},
    {.pguid = &GUID_Key, .dwOfs = 132, .dwType = 0x8000840cu},
    {.pguid = &GUID_Key, .dwOfs = 133, .dwType = 0x8000850cu},
    {.pguid = &GUID_Key, .dwOfs = 134, .dwType = 0x8000860cu},
    {.pguid = &GUID_Key, .dwOfs = 135, .dwType = 0x8000870cu},
    {.pguid = &GUID_Key, .dwOfs = 136, .dwType = 0x8000880cu},
    {.pguid = &GUID_Key, .dwOfs = 137, .dwType = 0x8000890cu},
    {.pguid = &GUID_Key, .dwOfs = 138, .dwType = 0x80008a0cu},
    {.pguid = &GUID_Key, .dwOfs = 139, .dwType = 0x80008b0cu},
    {.pguid = &GUID_Key, .dwOfs = 140, .dwType = 0x80008c0cu},
    {.pguid = &GUID_Key, .dwOfs = 141, .dwType = 0x80008d0cu},
    {.pguid = &GUID_Key, .dwOfs = 142, .dwType = 0x80008e0cu},
    {.pguid = &GUID_Key, .dwOfs = 143, .dwType = 0x80008f0cu},
    {.pguid = &GUID_Key, .dwOfs = 144, .dwType = 0x8000900cu},
    {.pguid = &GUID_Key, .dwOfs = 145, .dwType = 0x8000910cu},
    {.pguid = &GUID_Key, .dwOfs = 146, .dwType = 0x8000920cu},
    {.pguid = &GUID_Key, .dwOfs = 147, .dwType = 0x8000930cu},
    {.pguid = &GUID_Key, .dwOfs = 148, .dwType = 0x8000940cu},
    {.pguid = &GUID_Key, .dwOfs = 149, .dwType = 0x8000950cu},
    {.pguid = &GUID_Key, .dwOfs = 150, .dwType = 0x8000960cu},
    {.pguid = &GUID_Key, .dwOfs = 151, .dwType = 0x8000970cu},
    {.pguid = &GUID_Key, .dwOfs = 152, .dwType = 0x8000980cu},
    {.pguid = &GUID_Key, .dwOfs = 153, .dwType = 0x8000990cu},
    {.pguid = &GUID_Key, .dwOfs = 154, .dwType = 0x80009a0cu},
    {.pguid = &GUID_Key, .dwOfs = 155, .dwType = 0x80009b0cu},
    {.pguid = &GUID_Key, .dwOfs = 156, .dwType = 0x80009c0cu},
    {.pguid = &GUID_Key, .dwOfs = 157, .dwType = 0x80009d0cu},
    {.pguid = &GUID_Key, .dwOfs = 158, .dwType = 0x80009e0cu},
    {.pguid = &GUID_Key, .dwOfs = 159, .dwType = 0x80009f0cu},
    {.pguid = &GUID_Key, .dwOfs = 160, .dwType = 0x8000a00cu},
    {.pguid = &GUID_Key, .dwOfs = 161, .dwType = 0x8000a10cu},
    {.pguid = &GUID_Key, .dwOfs = 162, .dwType = 0x8000a20cu},
    {.pguid = &GUID_Key, .dwOfs = 163, .dwType = 0x8000a30cu},
    {.pguid = &GUID_Key, .dwOfs = 164, .dwType = 0x8000a40cu},
    {.pguid = &GUID_Key, .dwOfs = 165, .dwType = 0x8000a50cu},
    {.pguid = &GUID_Key, .dwOfs = 166, .dwType = 0x8000a60cu},
    {.pguid = &GUID_Key, .dwOfs = 167, .dwType = 0x8000a70cu},
    {.pguid = &GUID_Key, .dwOfs = 168, .dwType = 0x8000a80cu},
    {.pguid = &GUID_Key, .dwOfs = 169, .dwType = 0x8000a90cu},
    {.pguid = &GUID_Key, .dwOfs = 170, .dwType = 0x8000aa0cu},
    {.pguid = &GUID_Key, .dwOfs = 171, .dwType = 0x8000ab0cu},
    {.pguid = &GUID_Key, .dwOfs = 172, .dwType = 0x8000ac0cu},
    {.pguid = &GUID_Key, .dwOfs = 173, .dwType = 0x8000ad0cu},
    {.pguid = &GUID_Key, .dwOfs = 174, .dwType = 0x8000ae0cu},
    {.pguid = &GUID_Key, .dwOfs = 175, .dwType = 0x8000af0cu},
    {.pguid = &GUID_Key, .dwOfs = 176, .dwType = 0x8000b00cu},
    {.pguid = &GUID_Key, .dwOfs = 177, .dwType = 0x8000b10cu},
    {.pguid = &GUID_Key, .dwOfs = 178, .dwType = 0x8000b20cu},
    {.pguid = &GUID_Key, .dwOfs = 179, .dwType = 0x8000b30cu},
    {.pguid = &GUID_Key, .dwOfs = 180, .dwType = 0x8000b40cu},
    {.pguid = &GUID_Key, .dwOfs = 181, .dwType = 0x8000b50cu},
    {.pguid = &GUID_Key, .dwOfs = 182, .dwType = 0x8000b60cu},
    {.pguid = &GUID_Key, .dwOfs = 183, .dwType = 0x8000b70cu},
    {.pguid = &GUID_Key, .dwOfs = 184, .dwType = 0x8000b80cu},
    {.pguid = &GUID_Key, .dwOfs = 185, .dwType = 0x8000b90cu},
    {.pguid = &GUID_Key, .dwOfs = 186, .dwType = 0x8000ba0cu},
    {.pguid = &GUID_Key, .dwOfs = 187, .dwType = 0x8000bb0cu},
    {.pguid = &GUID_Key, .dwOfs = 188, .dwType = 0x8000bc0cu},
    {.pguid = &GUID_Key, .dwOfs = 189, .dwType = 0x8000bd0cu},
    {.pguid = &GUID_Key, .dwOfs = 190, .dwType = 0x8000be0cu},
    {.pguid = &GUID_Key, .dwOfs = 191, .dwType = 0x8000bf0cu},
    {.pguid = &GUID_Key, .dwOfs = 192, .dwType = 0x8000c00cu},
    {.pguid = &GUID_Key, .dwOfs = 193, .dwType = 0x8000c10cu},
    {.pguid = &GUID_Key, .dwOfs = 194, .dwType = 0x8000c20cu},
    {.pguid = &GUID_Key, .dwOfs = 195, .dwType = 0x8000c30cu},
    {.pguid = &GUID_Key, .dwOfs = 196, .dwType = 0x8000c40cu},
    {.pguid = &GUID_Key, .dwOfs = 197, .dwType = 0x8000c50cu},
    {.pguid = &GUID_Key, .dwOfs = 198, .dwType = 0x8000c60cu},
    {.pguid = &GUID_Key, .dwOfs = 199, .dwType = 0x8000c70cu},
    {.pguid = &GUID_Key, .dwOfs = 200, .dwType = 0x8000c80cu},
    {.pguid = &GUID_Key, .dwOfs = 201, .dwType = 0x8000c90cu},
    {.pguid = &GUID_Key, .dwOfs = 202, .dwType = 0x8000ca0cu},
    {.pguid = &GUID_Key, .dwOfs = 203, .dwType = 0x8000cb0cu},
    {.pguid = &GUID_Key, .dwOfs = 204, .dwType = 0x8000cc0cu},
    {.pguid = &GUID_Key, .dwOfs = 205, .dwType = 0x8000cd0cu},
    {.pguid = &GUID_Key, .dwOfs = 206, .dwType = 0x8000ce0cu},
    {.pguid = &GUID_Key, .dwOfs = 207, .dwType = 0x8000cf0cu},
    {.pguid = &GUID_Key, .dwOfs = 208, .dwType = 0x8000d00cu},
    {.pguid = &GUID_Key, .dwOfs = 209, .dwType = 0x8000d10cu},
    {.pguid = &GUID_Key, .dwOfs = 210, .dwType = 0x8000d20cu},
    {.pguid = &GUID_Key, .dwOfs = 211, .dwType = 0x8000d30cu},
    {.pguid = &GUID_Key, .dwOfs = 212, .dwType = 0x8000d40cu},
    {.pguid = &GUID_Key, .dwOfs = 213, .dwType = 0x8000d50cu},
    {.pguid = &GUID_Key, .dwOfs = 214, .dwType = 0x8000d60cu},
    {.pguid = &GUID_Key, .dwOfs = 215, .dwType = 0x8000d70cu},
    {.pguid = &GUID_Key, .dwOfs = 216, .dwType = 0x8000d80cu},
    {.pguid = &GUID_Key, .dwOfs = 217, .dwType = 0x8000d90cu},
    {.pguid = &GUID_Key, .dwOfs = 218, .dwType = 0x8000da0cu},
    {.pguid = &GUID_Key, .dwOfs = 219, .dwType = 0x8000db0cu},
    {.pguid = &GUID_Key, .dwOfs = 220, .dwType = 0x8000dc0cu},
    {.pguid = &GUID_Key, .dwOfs = 221, .dwType = 0x8000dd0cu},
    {.pguid = &GUID_Key, .dwOfs = 222, .dwType = 0x8000de0cu},
    {.pguid = &GUID_Key, .dwOfs = 223, .dwType = 0x8000df0cu},
    {.pguid = &GUID_Key, .dwOfs = 224, .dwType = 0x8000e00cu},
    {.pguid = &GUID_Key, .dwOfs = 225, .dwType = 0x8000e10cu},
    {.pguid = &GUID_Key, .dwOfs = 226, .dwType = 0x8000e20cu},
    {.pguid = &GUID_Key, .dwOfs = 227, .dwType = 0x8000e30cu},
    {.pguid = &GUID_Key, .dwOfs = 228, .dwType = 0x8000e40cu},
    {.pguid = &GUID_Key, .dwOfs = 229, .dwType = 0x8000e50cu},
    {.pguid = &GUID_Key, .dwOfs = 230, .dwType = 0x8000e60cu},
    {.pguid = &GUID_Key, .dwOfs = 231, .dwType = 0x8000e70cu},
    {.pguid = &GUID_Key, .dwOfs = 232, .dwType = 0x8000e80cu},
    {.pguid = &GUID_Key, .dwOfs = 233, .dwType = 0x8000e90cu},
    {.pguid = &GUID_Key, .dwOfs = 234, .dwType = 0x8000ea0cu},
    {.pguid = &GUID_Key, .dwOfs = 235, .dwType = 0x8000eb0cu},
    {.pguid = &GUID_Key, .dwOfs = 236, .dwType = 0x8000ec0cu},
    {.pguid = &GUID_Key, .dwOfs = 237, .dwType = 0x8000ed0cu},
    {.pguid = &GUID_Key, .dwOfs = 238, .dwType = 0x8000ee0cu},
    {.pguid = &GUID_Key, .dwOfs = 239, .dwType = 0x8000ef0cu},
    {.pguid = &GUID_Key, .dwOfs = 240, .dwType = 0x8000f00cu},
    {.pguid = &GUID_Key, .dwOfs = 241, .dwType = 0x8000f10cu},
    {.pguid = &GUID_Key, .dwOfs = 242, .dwType = 0x8000f20cu},
    {.pguid = &GUID_Key, .dwOfs = 243, .dwType = 0x8000f30cu},
    {.pguid = &GUID_Key, .dwOfs = 244, .dwType = 0x8000f40cu},
    {.pguid = &GUID_Key, .dwOfs = 245, .dwType = 0x8000f50cu},
    {.pguid = &GUID_Key, .dwOfs = 246, .dwType = 0x8000f60cu},
    {.pguid = &GUID_Key, .dwOfs = 247, .dwType = 0x8000f70cu},
    {.pguid = &GUID_Key, .dwOfs = 248, .dwType = 0x8000f80cu},
    {.pguid = &GUID_Key, .dwOfs = 249, .dwType = 0x8000f90cu},
    {.pguid = &GUID_Key, .dwOfs = 250, .dwType = 0x8000fa0cu},
    {.pguid = &GUID_Key, .dwOfs = 251, .dwType = 0x8000fb0cu},
    {.pguid = &GUID_Key, .dwOfs = 252, .dwType = 0x8000fc0cu},
    {.pguid = &GUID_Key, .dwOfs = 253, .dwType = 0x8000fd0cu},
    {.pguid = &GUID_Key, .dwOfs = 254, .dwType = 0x8000fe0cu},
    {.pguid = &GUID_Key, .dwOfs = 255, .dwType = 0x8000ff0cu}
};
DIDATAFORMAT c_dfDIKeyboard = {
    .dwSize = 24,
    .dwObjSize = 16,
    .dwFlags = 2,
    .dwDataSize = 256,
    .dwNumObjs = 256,
    .rgodf = c_rgodfDIKeyboard
};
GUID IID_IDirectInputDevice2A = {
    .Data1 = 0x5944e682,
    .Data2 = 51502,
    .Data3 = 4559,
    .Data4 = {191, 199, 68, 69, 83, 84}
};
GUID IID_IDirectInputDevice2W = {
    .Data1 = 0x5944e683,
    .Data2 = 51502,
    .Data3 = 4559,
    .Data4 = {191, 199, 68, 69, 83, 84}
};
GUID IID_IDirectInputEffect = {
    .Data1 = 0xe7e1f7c0u,
    .Data2 = 35026,
    .Data3 = 4560,
    .Data4 = {154, 208, 0, 160, 201, 160, 110, 53}
};
GUID GUID_XAxis = {.Data1 = 0xa36d02e0u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_YAxis = {.Data1 = 0xa36d02e1u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_ZAxis = {.Data1 = 0xa36d02e2u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_RxAxis = {.Data1 = 0xa36d02f4u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_RyAxis = {.Data1 = 0xa36d02f5u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_RzAxis = {.Data1 = 0xa36d02e3u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_Slider = {.Data1 = 0xa36d02e4u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_Button = {.Data1 = 0xa36d02f0u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_Key = {.Data1 = 0x55728220, .Data2 = 54076, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_POV = {.Data1 = 0xa36d02f2u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_Unknown = {.Data1 = 0xa36d02f3u, .Data2 = 51699, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_SysMouse = {.Data1 = 0x6f1d2b60, .Data2 = 54688, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_SysKeyboard = {.Data1 = 0x6f1d2b61, .Data2 = 54688, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_Joystick = {.Data1 = 0x6f1d2b70, .Data2 = 54688, .Data3 = 4559, .Data4 = {191, 199, 68, 69, 83, 84}};
GUID GUID_ConstantForce = {
    .Data1 = 0x13541c20,
    .Data2 = 36403,
    .Data3 = 4560,
    .Data4 = {154, 208, 0, 160, 201, 160, 110, 53}
};
GUID GUID_RampForce = {
    .Data1 = 0x13541c21,
    .Data2 = 36403,
    .Data3 = 4560,
    .Data4 = {154, 208, 0, 160, 201, 160, 110, 53}
};
GUID GUID_Square = {
    .Data1 = 0x13541c22,
    .Data2 = 36403,
    .Data3 = 4560,
    .Data4 = {154, 208, 0, 160, 201, 160, 110, 53}
};
GUID GUID_Sine = {
    .Data1 = 0x13541c23,
    .Data2 = 36403,
    .Data3 = 4560,
    .Data4 = {154, 208, 0, 160, 201, 160, 110, 53}
};
dword gsys_ff_axes[2] = {0, 4};
LONG gsys_ff_direction[2] = {45000};
CRITICAL_SECTION gsys_key_lock;
int gsys_ff_serial;
gsys_ffentry gsys_ff_table[128];
gsys_joyff *gsys_ff_enum_target;
int gsys_ff_table_serial;
gsys_keyevent gsys_key_events[64];
gsys_joystate *gsys_joy_state;
gsys_mousestate *gsys_mouse_state;
uchar gsys_key_event_count;
gsys_keystate *gsys_key_state;
bool gsys_key_events_on;
gsys_ffslot gsys_ff_slots[16];
LPDIRECTINPUTA gsys_dinput;
DWORD gsys_dinput_version;
bool gsys_ff_disabled;
uchar gsys_joy_count;
gsys_joystick gsys_joysticks[4];
LPDIRECTINPUTDEVICEA gsys_key_device;
DIDEVICEINSTANCE_DX3A gsys_key_info;
bool gsys_key_present;
bool gsys_key_need_acquire;
LPDIRECTINPUTDEVICEA gsys_mouse_device;
DIDEVICEINSTANCE_DX3A gsys_mouse_info;
bool gsys_mouse_present;
bool gsys_mouse_need_acquire;
DIDEVCAPS gsys_mouse_caps;
