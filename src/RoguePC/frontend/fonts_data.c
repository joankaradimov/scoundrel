/* fonts.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *fonts_fx_names[6] = {"yellow_bnt", "m_bronze", "m_silver", "m_gold", "tm", "r"};
char fonts_fx_widths[6] = {14, '(', '(', '(', 20, 22};
layer_pos fonts_fx_offsets[6] = {{.y = -1}, {.x = -20, .y = -20}, {.x = -20, .y = -20}, {.x = -20, .y = -20}};
fonts_font fonts_font0_italic35 = {
    .NumChars = 54,
    .CellWidth = 28,
    .CellHeight = 35,
    .Height = 35,
    .CharSpacing = -2,
    .LineSpacing = 4,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXY0123456789;:_'/&\"Z,!?-<>{}\304\326\334",
    .Name = "italic35",
    .Widths = (uchar *)"\25\25\24\25\24\22\24\25\r\17\25\21\32\25\25\25\24\25\24\20\22\21\31\24\21\22\21\25\24\22\24\24\22\24\22\17\14\24\10\26\24\21\25\14\21\22\25\33\33\25\25\27\27\25",
    .SpaceAdjust = -7,
    .NumMipmaps = 1,
    .HasAlpha = 1,
    .HasSolid = 1
};
fonts_font fonts_font5_italic35 = {
    .NumChars = 54,
    .CellWidth = 28,
    .CellHeight = 35,
    .Height = 35,
    .CharSpacing = -2,
    .LineSpacing = 4,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXY0123456789;:_'/&\"Z,!?-<>{}\304\326\334",
    .Name = "italic35",
    .Widths = (uchar *)"\25\25\24\25\24\22\24\25\r\17\25\21\32\25\25\25\24\25\24\20\22\21\31\24\21\22\21\25\24\22\24\24\22\24\22\17\14\24\10\26\24\21\25\14\21\22\25\33\33\25\25\27\27\25",
    .SpaceAdjust = -7,
    .NumMipmaps = 1,
    .HasAlpha = 1
};
fonts_font fonts_font1_normal10 = {
    .NumChars = 56,
    .CellWidth = 14,
    .CellHeight = 14,
    .Height = 14,
    .CharSpacing = 1,
    .LineSpacing = 4,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#&*()_-=+\\/,.;:'\304\326\334",
    .Name = "normal10",
    .Widths = (uchar *)"\13\10\7\10\7\10\10\10\6\n\n\10\13\n\10\10\10\10\10\10\n\13\13\n\n\7\7\7\7\10\7\10\7\7\7\7\3\7\7\6\3\3\13\7\10\7\7\7\3\3\3\3\3\n\n\n8",
    .SpaceAdjust = -7,
    .NumMipmaps = 1,
    .HasAlpha = 1,
    .HasSolid = 1
};
fonts_font fonts_font6_normal10 = {
    .NumChars = 56,
    .CellWidth = 14,
    .CellHeight = 14,
    .Height = 14,
    .CharSpacing = 1,
    .LineSpacing = 1,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#&*()_-=+\\/,.;:'\304\326\334",
    .Name = "normal10",
    .Widths = (uchar *)"\13\10\7\10\7\10\10\10\6\n\n\10\13\n\10\10\10\10\10\10\n\13\13\n\n\7\7\7\7\10\7\10\7\7\7\7\3\7\7\6\3\3\13\7\10\7\7\7\3\3\3\3\3\n\n\n8",
    .SpaceAdjust = -6,
    .NumMipmaps = 1,
    .HasAlpha = 1,
    .HasSolid = 1
};
fonts_font fonts_font2_normal11 = {
    .NumChars = 55,
    .CellWidth = 10,
    .CellHeight = 15,
    .Height = 15,
    .CharSpacing = 1,
    .LineSpacing = 2,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#&\"'()_-?/\\,?.:\304\326\334",
    .Name = "normal11",
    .Widths = (uchar *)"\6\6\6\6\6\6\6\6\3\3\7\6\10\6\7\7\7\6\6\6\6\6\10\6\6\5\6\5\6\6\6\6\6\5\6\6\3\6\7\5\2\5\5\10\3\6\5\5\3\6\2\2\7\7\7",
    .SpaceAdjust = -5,
    .NumMipmaps = 1,
    .HasAlpha = 1,
    .HasSolid = 1
};
fonts_font fonts_font7_normal11 = {
    .NumChars = 55,
    .CellWidth = 10,
    .CellHeight = 15,
    .Height = 15,
    .CharSpacing = 1,
    .LineSpacing = 2,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#&\"'()_-?/\\,?.:\304\326\334",
    .Name = "normal11",
    .Widths = (uchar *)"\6\6\6\6\6\6\6\6\3\3\7\6\10\6\7\7\7\6\6\6\6\6\10\6\6\5\6\5\6\6\6\6\6\5\6\6\3\6\7\5\2\5\5\10\3\6\5\5\3\6\2\2\7\7\7",
    .SpaceAdjust = -5,
    .NumMipmaps = 1,
    .HasAlpha = 1,
    .HasSolid = 1
};
fonts_font fonts_font3_starwars50 = {
    .NumChars = 101,
    .CellWidth = 64,
    .CellHeight = 64,
    .Height = 64,
    .CharSpacing = 1,
    .LineSpacing = 2,
    .Chars = (uchar *)
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!?,.:;'/\\-_()\304\326\334\344\366\374\337\342\340\341\350\351\354\355\356\357\353\352\363\364\372\373\241"
    "\277\307\347",
    .Name = "starwars50",
    .Widths = (uchar *)
    "\32\33\32\33\30\27\32\32\r\20\34\27!\32\33\33\33\33\31\30\31\31$\31\30\26\27\30\27\30\27\21\30\27\14\14\30\14\"\27\30\30\30\23\25\23\27\26\36\26\26\25\31\24\30\30\30\30\31\26\31\31\17\27\r\r\r\r\r\25\25\20!\24\22\34\35\33\32\32\32\32\32\32\32\32\32\24\24\24\24\32\32\32\32\32\32\24"
    "\32\32\30",
    .SpaceAdjust = -20,
    .NumMipmaps = 1,
    .HasAlpha = 1
};
fonts_font fonts_font4_subtitle8 = {
    .NumChars = 51,
    .CellWidth = 6,
    .CellHeight = 12,
    .Height = 10,
    .CharSpacing = 1,
    .LineSpacing = -2,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?.,\"'#$\304\326\334\321\277\241",
    .Name = "subtitle8",
    .Widths = (uchar *)"\5\5\5\5\4\4\5\5\2\4\5\4\6\5\5\5\5\5\5\4\5\5\6\5\5\4\5\3\5\5\5\5\5\5\5\5\2\4\5\3\5\3\6\6\5\5\5\5\4\2",
    .SpaceAdjust = -2,
    .NumMipmaps = 1,
    .HasSolid = 1
};
fonts_font fonts_font10_subtitle12 = {
    .NumChars = 51,
    .CellWidth = 12,
    .CellHeight = 12,
    .Height = 10,
    .CharSpacing = 1,
    .LineSpacing = -2,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?.,\"'#$\304\326\334\321\277\241-",
    .Name = "subtitle12",
    .Widths = (uchar *)"\n\n\n\n\10\10\n\n\4\10\n\10\14\n\n\n\n\n\n\10\n\n\14\n\n\10\n\6\n\n\n\n\n\n\n\n\4\10\n\6\n\6\14\14\n\n\n\n\10\4\5",
    .SpaceAdjust = -2,
    .NumMipmaps = 1,
    .HasSolid = 1
};
fonts_font fonts_font11_subtitle20 = {
    .NumChars = 52,
    .CellWidth = 10,
    .CellHeight = 20,
    .Height = 15,
    .CharSpacing = 2,
    .LineSpacing = -3,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789:;.,?!-'#$\304\326\334\321\277\241",
    .Name = "subtitle20",
    .Widths = (uchar *)"\10\7\7\7\6\6\7\7\3\7\7\6\n\10\7\7\7\7\7\7\7\10\n\10\t\7\5\7\7\7\10\7\7\6\7\7\3\3\3\3\7\3\4\4\n\n\10\7\7\10\7\3",
    .SpaceAdjust = -6,
    .NumMipmaps = 1,
    .HasSolid = 1
};
fonts_font fonts_font8_hatten13 = {
    .NumChars = 52,
    .CellWidth = 12,
    .CellHeight = 20,
    .Height = 20,
    .CharSpacing = 2,
    .LineSpacing = -2,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789:;.,?!-'&()/%\304\326\334",
    .Name = "hatten13",
    .Widths = (uchar *)"\10\7\7\7\6\6\7\7\3\7\10\6\13\7\7\7\7\7\7\6\7\7\13\10\7\7\7\5\7\7\10\7\7\7\7\7\2\2\2\3\6\3\3\3\10\5\5\6\6\10\10\10",
    .SpaceAdjust = -7,
    .NumMipmaps = 1,
    .HasAlpha = 1
};
fonts_font fonts_font9_credits = {
    .NumChars = 85,
    .CellWidth = 30,
    .CellHeight = 38,
    .Height = 27,
    .LineSpacing = -5,
    .Chars = (uchar *)"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789,./*'\":;@()&-$%^\304\326\334\344\366\374\351",
    .Name = "credits",
    .Widths = (uchar *)"\27\26\25\27\23\23\26\25\t\13\27\22\34\25\27\25\27\26\25\24\25\27\36\27\27\24\20\22\20\21\22\13\22\21\10\10\22\10\33\21\22\22\21\14\20\13\21\20\31\22\21\20\25\22\24\24\25\24\25\24\25\25\t\t\t\r\7\16\t\t\30\n\10\32\t\30\30\34\27\27\27\20\21\21\22",
    .SpaceAdjust = -20,
    .NumMipmaps = 1,
    .HasAlpha = 1
};
fonts_font *fonts_table[12] = {
    &fonts_font0_italic35, &fonts_font1_normal10, &fonts_font2_normal11, &fonts_font3_starwars50,
    &fonts_font4_subtitle8, &fonts_font5_italic35, &fonts_font6_normal10, &fonts_font7_normal11,
    &fonts_font8_hatten13, &fonts_font9_credits, &fonts_font10_subtitle12, &fonts_font11_subtitle20
};
char fonts_tex_name[4] = "___";
char fonts_fx_tex_name[4] = "___";
camera_desc interceptor_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -1.95f, .z = -0.25f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 6.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.25f, .z = -3.2f},
        .target_offset = {.y = -0.5f, .z = 10.25f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 3.5f,
        .offset = {.y = -3.5f, .z = -1e+01f},
        .target_offset = {.y = -0.75f, .z = 1e+01f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 10,
        .speed = 1.75f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.25f, .z = -0.2f},
        .target_offset = {.y = -0.5f, .z = 0.25f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.z = 1e+01f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 2.0f, .y = -1.75f, .z = 1.0f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -4.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -2.0f, .y = -1.75f, .z = 1.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 6.75f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 8.0f, .z = 2.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -8.0f, .z = 2.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.y = -89.0f},
        .offset = {.y = -8.0f, .z = 2.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = 2.0f, .y = 2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
short fonts_wrap_width;
char fonts_format_flags;
fonts_indent_fn fonts_indent_callback;
ushort FONTS_FX_MatIDs_ALPHA[6];
ushort FONTS_FX_MatIDs_SOLID[6];
short fonts_align_width;
