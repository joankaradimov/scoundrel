#include "rs3d_decls.h"

/* fonts.c: the text of the front end, the subtitles and the pause menu. A font has a material for each of
   its glyphs, or two: SOLID ones for opaque text and ALPHA ones for text that fades. Each font has a number
   of text layers, and fonts_Print lays a text out in one of them, in the one format fonts_SetFormat sets for
   all fonts; the character codes 1 to 6 stand for small images that all fonts share. Two kinds of animated
   text are built on this: a fonts_fade, which goes over from one text to the next on two layers, and a
   fonts_glow, which types a text out with a glow and a cursor block and erases it line by line. The opening
   crawl takes only the glyphs' materials and widths from here. */

/* limits the asserts name */
#ifndef FONTS_MAX_FONTS
#define FONTS_MAX_FONTS 12
#endif
#ifndef FONTS_MAX_MIPMAP
#define FONTS_MAX_MIPMAP 8
#endif
#ifndef FONTS_MAX_LAYERS_PER_FONT
#define FONTS_MAX_LAYERS_PER_FONT 20
#endif

/* The effect glyphs, which every font shares: character codes 1 to 6. */
#ifndef FONTS_NUM_FX
#define FONTS_NUM_FX 6
#endif

/* font ids: the scroller's font, and the title screen's menu font */
#ifndef SCROLLER_FONT
#define SCROLLER_FONT 3
#endif
#ifndef MENU_FONT
#define MENU_FONT 5
#endif

/* no material, as hal_CreateMaterial returns it */
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

/* fonts_format_flags */
#ifndef FONTS_FORMAT_LEFT
#define FONTS_FORMAT_LEFT 0x1 /* what callers pass for plain text; no function tests it */
#endif
#ifndef FONTS_FORMAT_CENTER
#define FONTS_FORMAT_CENTER 0x2
#endif
#ifndef FONTS_FORMAT_WRAP
#define FONTS_FORMAT_WRAP 0x4
#endif
#ifndef FONTS_FORMAT_INDENT
#define FONTS_FORMAT_INDENT 0x8
#endif
#ifndef FONTS_FORMAT_RIGHT
#define FONTS_FORMAT_RIGHT 0x10
#endif

/* layer.flags, as hal_DrawLayer reads them */
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1 /* drawn with the transparent materials */
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2 /* drawn in the layer's r, g, b, a, not in white */
#endif
#ifndef LAYER_TILE_OFFSETS
#define LAYER_TILE_OFFSETS 0x10 /* each tile at its own offset and in its texture's size */
#endif

/* hal_material_desc.flags */
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif

/* hal_tex_info.format: the kind of texel in the low four bits, and flags */
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 0x2
#endif
#ifndef HAL_FORMAT_GREY4
#define HAL_FORMAT_GREY4 0x4
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* the texel's value is its alpha */
#endif
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000 /* texels of the color key are transparent */
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000 /* the data has an alpha of its own */
#endif

#ifndef FONTS_C_FILE
#define FONTS_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c"
#endif

/* The most characters a fonts_glow has offsets for. */
#ifndef FONTS_MAX_GLOW_LEN
#define FONTS_MAX_GLOW_LEN 256
#endif

/* hal_tex_info.format */
#ifndef HAL_FORMAT_GREY8
#define HAL_FORMAT_GREY8 5
#endif

/* Clears what loading fills in all 12 fonts (mapping, material ids, layers, pools, tab stops),
   gives each its material letter, 'A' + its id, and sets the default text format: left, 320 wide. */
void __cdecl fonts_Init(void)
{
    fonts_font *f;
    uint font_id;
    uint layer_num;

    for (font_id = 0; font_id < FONTS_MAX_FONTS; font_id++) {
        f = fonts_table[font_id];
        f->Mapping = NULL;
        f->MaterialIDs_ALPHA = NULL;
        f->MaterialIDs_SOLID = NULL;
        f->MaxLayers = 0;
        f->PrintedLayers = 0;
        for (layer_num = 0; layer_num < FONTS_MAX_LAYERS_PER_FONT; layer_num++) {
            f->Layers[layer_num] = NULL;
            f->LayerSolid[layer_num] = 0;
        }
        f->Letter = (char)('A' + font_id);
        f->OffsetPool = NULL;
        f->MaterialPool = NULL;
        f->Pool = NULL;
        f->TabStops = NULL;
    }
    fonts_format_flags = FONTS_FORMAT_LEFT;
    fonts_align_width = 320;
    fonts_wrap_width = 320;
}

/* Returns the font's table of 256 glyph indexes by character (0xff: no glyph); NULL while the font
   is not loaded. */
uchar *__cdecl fonts_GetMapping(uchar font_id)
{
    return fonts_table[font_id]->Mapping;
}

/* Loads the font's images 'fonts/<name>', 'fonts/<name>_mm1' and so on, one per mipmap level,
   creates the SOLID and ALPHA materials of its glyphs, as far as the font has them, and allocates
   num_layers text layers of max_len glyphs each. The layers are not added to pool, which may be
   NULL: fonts_AddLayersToPool does that. */
void __cdecl fonts_LoadFont(layer_pool *pool, ushort font_id, ushort num_layers, ushort max_len)
{
    uchar mipmap_level = 0;
    hal_material_desc mat = {
        .flags = HAL_MATERIAL_TEXTURED,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .name = "___",
    };
    hal_tex_info tex_info = {
        .name = fonts_tex_name,
        .level = 1,
        .format = HAL_FORMAT_GREY4,
    };
    backdrop_image *FontMEM[FONTS_MAX_MIPMAP];
    char filename[64];
    char mip_suffix[8];
    fonts_font *f;
    layer *l;
    uchar *pixels;
    uint i;
    uint level;
    uint length;
    uint mip_scale;
    int handle;
    ushort glyph_width;
    ushort row;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 678);
    }
    f = fonts_table[font_id];
    fonts_CreateMapping((uchar)font_id);

    f->MaterialIDs_SOLID = gsys_malloc(f->NumChars * sizeof(ushort), 0);
    f->MaterialIDs_ALPHA = gsys_malloc(f->NumChars * sizeof(ushort), 0);
    if (f->MaterialIDs_SOLID == NULL || f->MaterialIDs_ALPHA == NULL) {
        _assert("f->MaterialIDs_SOLID && f->MaterialIDs_ALPHA",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 685);
    }

    for (i = 0; i < FONTS_MAX_MIPMAP; i++) {
        FontMEM[i] = NULL;
    }
    for (i = 0; i < f->NumMipmaps; i++) {
        mip_suffix[0] = '\0';
        if (i > 0) {
            sprintf(mip_suffix, "_mm%ld", i);
        }
        sprintf(filename, "fonts/%s%s", f->Name, mip_suffix);
        length = gsys_GetResourceLength(-1, filename);
        if (length == 0xffffffff || length == 0) {
            break;
        }
        FontMEM[i] = gsys_malloc(length, 0);
        if (FontMEM[i] == NULL) {
            _assert("FontMEM[i]", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 700);
        }
        handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, filename, 0);
        gsys_GetData(game_thread_id, NULL, handle, 0, length, FontMEM[i]);
        gsys_UnloadResource(game_thread_id, handle);
        mipmap_level = (uchar)(i + 1);
        if (mipmap_level > FONTS_MAX_MIPMAP) {
            _assert("mipmap_level <= FONTS_MAX_MIPMAP",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 706);
        }
    }

    /* note: nothing checks that the first image was found */
    tex_info.colorkey.r = FontMEM[0]->colorkey.r;
    tex_info.colorkey.g = FontMEM[0]->colorkey.g;
    tex_info.colorkey.b = FontMEM[0]->colorkey.b;
    tex_info.height = f->Height;

    /* the names are the font's letter, the character, and 'S' or 'A' */
    tex_info.name[0] = f->Letter;
    mat.name[0] = f->Letter;
    for (i = 0; i < f->NumChars; i++) {
        mat.name[1] = f->Chars[i];
        tex_info.name[1] = f->Chars[i];
        for (level = 0; level < mipmap_level; level++) {
            mip_scale = 1 << level;
            tex_info.data[level] = FontMEM[level]->data
                + (f->CellWidth / mip_scale + 1) / 2 * f->CellHeight / mip_scale * i;
        }

        if (mipmap_level == 1 && font_id != SCROLLER_FONT) {
            /* cut the glyph's cell to the glyph's own width, moving its rows together in place */
            glyph_width = f->Widths[i];
            if (font_id == 0 || font_id == MENU_FONT) {
                glyph_width += 3;
                if (glyph_width > f->CellWidth) {
                    glyph_width = f->CellWidth;
                }
            }
            glyph_width = (glyph_width + 1) & 0xfffe;
            for (row = 0; row < f->Height; row++) {
                pixels = tex_info.data[0];
                gsys_memcpy(pixels + row * glyph_width / 2, pixels + row * f->CellWidth / 2,
                            glyph_width / 2);
            }
            tex_info.width = glyph_width;
        } else {
            tex_info.width = f->CellWidth;
        }
        tex_info.level = mipmap_level;

        if (f->HasSolid == 1) {
            mat.name[2] = 'S';
            tex_info.name[2] = 'S';
            tex_info.format = HAL_FORMAT_COLORKEY | HAL_FORMAT_GREY4;
            f->MaterialIDs_SOLID[i] = hal_CreateMaterial(&mat, &tex_info, false);
            if (f->MaterialIDs_SOLID[i] == HAL_MATERR) {
                _assert("f->MaterialIDs_SOLID[i] != HAL_MATERR",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 773);
            }
        } else {
            f->MaterialIDs_SOLID[i] = HAL_MATERR;
        }
        if (f->HasAlpha == 1) {
            mat.name[2] = 'A';
            tex_info.name[2] = 'A';
            tex_info.format = HAL_FORMAT_VALUE_ALPHA | HAL_FORMAT_GREY4;
            f->MaterialIDs_ALPHA[i] = hal_CreateMaterial(&mat, &tex_info, false);
            if (f->MaterialIDs_ALPHA[i] == HAL_MATERR) {
                _assert("f->MaterialIDs_ALPHA[i] != HAL_MATERR",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 782);
            }
        } else {
            f->MaterialIDs_ALPHA[i] = HAL_MATERR;
        }
    }

    for (i = 0; i < FONTS_MAX_MIPMAP; i++) {
        if (FontMEM[i] != NULL) {
            gsys_free(FontMEM[i]);
            FontMEM[i] = NULL;
        }
    }

    for (i = 0; i < FONTS_MAX_LAYERS_PER_FONT; i++) {
        f->LayerSolid[i] = 1;
        f->Layers[i] = NULL;
    }
    if (num_layers > FONTS_MAX_LAYERS_PER_FONT) {
        _assert("num_layers <= FONTS_MAX_LAYERS_PER_FONT",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 801);
    }
    for (i = 0; i < num_layers; i++) {
        f->Layers[i] = gsys_malloc(sizeof(layer), 0);
        if (f->Layers[i] == NULL) {
            _assert("f->Layers[i]", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 804);
        }
    }
    for (i = 0; i < num_layers; i++) {
        l = f->Layers[i];
        memset(l, 0, sizeof(layer));
        l->height = 1;
        l->width = 1;
        l->scale_x = 1.0f;
        l->scale_y = 1.0f;
        l->flags = LAYER_TILE_OFFSETS | LAYER_COLORED;
        l->r = 255;
        l->g = 255;
        l->b = 255;
        l->a = 255;
    }

    f->MaxLayers = num_layers;
    f->PrintedLayers = 0;
    f->Pool = pool;
    f->TabStops = NULL;
    f->MaxLen = max_len;
    f->OffsetPool = gsys_malloc(max_len * sizeof(layer_pos) * num_layers, 0);
    f->MaterialPool = gsys_malloc(max_len * sizeof(ushort) * num_layers, 0);
    if (f->OffsetPool == NULL) {
        _assert("f->OffsetPool", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 827);
    }
    if (f->MaterialPool == NULL) {
        _assert("f->MaterialPool", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 828);
    }
    f->UseSolid = f->HasSolid;
}

/* Allocates and fills the font's Mapping: for each character its index in Chars, 0 for the codes
   1 to 6 of the special-character images, 0xff for a character the font does not have. */
void __cdecl fonts_CreateMapping(uchar font_id)
{
    fonts_font *f;
    uint c;
    uint i;
    uchar glyph;

    f = fonts_table[font_id];
    f->Mapping = gsys_malloc(256, 0);
    if (f->Mapping == NULL) {
        _assert("f->Mapping != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 630);
    }
    for (c = 0; c < 256; c++) {
        glyph = 0xff;
        if (c > 0 && c <= FONTS_NUM_FX) {
            glyph = 0;
        } else {
            for (i = 0; i < f->NumChars; i++) {
                if (f->Chars[i] == c) {
                    glyph = (uchar)i;
                    break;
                }
            }
        }
        f->Mapping[c] = glyph;
    }
}

/* Loads the six special-character images that fonts_fx_names lists and creates their ALPHA and SOLID
   materials, which all fonts share. With alpha_only the SOLID ids are the ALPHA ones again. */
void __cdecl fonts_LoadFX(bool alpha_only)
{
    hal_material_desc mat = {
        .flags = HAL_MATERIAL_TEXTURED,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .name = "___",
    };
    hal_tex_info tex_info = {
        .name = fonts_fx_tex_name,
        .level = 1,
    };
    char filename[64];
    backdrop_image *Image;
    uint i;

    for (i = 0; i < FONTS_NUM_FX; i++) {
        sprintf(filename, "fonts/%s", fonts_fx_names[i]);
        Image = data_LoadResource(filename);
        if (Image == NULL) {
            _assert("Image", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 850);
        }
        tex_info.colorkey.r = Image->colorkey.r;
        tex_info.colorkey.g = Image->colorkey.g;
        tex_info.colorkey.b = Image->colorkey.b;
        tex_info.width = Image->width;
        tex_info.height = Image->height;

        /* the names are 'X', the image's digit, and 'A' or 'S' */
        tex_info.name[0] = 'X';
        tex_info.name[1] = (char)('0' + i);
        mat.name[0] = 'X';
        mat.name[1] = (char)('0' + i);
        tex_info.data[0] = Image->data;

        mat.name[2] = 'A';
        tex_info.name[2] = 'A';
        tex_info.format = HAL_FORMAT_ALPHA | HAL_FORMAT_RGB16;
        FONTS_FX_MatIDs_ALPHA[i] = hal_CreateMaterial(&mat, &tex_info, false);
        if (FONTS_FX_MatIDs_ALPHA[i] == HAL_MATERR) {
            _assert("FONTS_FX_MatIDs_ALPHA[i] != HAL_MATERR",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 869);
        }
        if (!alpha_only) {
            mat.name[2] = 'S';
            tex_info.name[2] = 'S';
            tex_info.format = HAL_FORMAT_COLORKEY | HAL_FORMAT_RGB16;
            FONTS_FX_MatIDs_SOLID[i] = hal_CreateMaterial(&mat, &tex_info, false);
            if (FONTS_FX_MatIDs_SOLID[i] == HAL_MATERR) {
                _assert("FONTS_FX_MatIDs_SOLID[i] != HAL_MATERR",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 877);
            }
        } else {
            FONTS_FX_MatIDs_SOLID[i] = FONTS_FX_MatIDs_ALPHA[i];
        }
        gsys_free(Image);
    }
}

/* Marks the font as not loaded: clears its mapping, its material ids and the mask of printed layers.
   It frees none of them, and leaves the layers and pools in place. */
void __cdecl fonts_UnloadFont(ushort font_id)
{
    fonts_font *f;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 892);
    }
    f = fonts_table[font_id];
    f->MaterialIDs_SOLID = NULL;
    f->MaterialIDs_ALPHA = NULL;
    f->Mapping = NULL;
    f->PrintedLayers = 0;
}

/* Sets the color of one of the font's text layers from three bytes: red, green, blue. */
void __cdecl fonts_SetLayerColor(ushort font_id, ushort layer_num, uchar *rgb)
{
    layer *l;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 927);
    }
    l = fonts_table[font_id]->Layers[layer_num];
    if (l == NULL) {
        _assert("l", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 929);
    }
    l->r = rgb[0];
    l->g = rgb[1];
    l->b = rgb[2];
}

/* Sets the alpha of a text layer and gives its glyphs the materials that go with it: SOLID at 255,
   ALPHA below. A font with ALPHA materials, or without SOLID ones, gets 254 for 255 and so always
   ALPHA; one without ALPHA materials draws no characters below 255. With a pool the layer is shown,
   or hidden where alpha is 0 or it has no glyphs.
   Nothing happens to a layer that was not printed since the font was loaded. */
void __cdecl fonts_SetLayerAlpha(ushort font_id, ushort layer_num, uchar alpha)
{
    fonts_font *f;
    layer *l;
    uint i;
    uint j;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 946);
    }
    f = fonts_table[font_id];
    if (!(f->PrintedLayers & (1 << layer_num))) {
        return;
    }
    if (alpha == 255 && f->HasAlpha) {
        alpha = 254;
    }
    if (alpha == 255 && !f->HasSolid) {
        alpha = 254;
    }

    l = fonts_GetLayer(font_id, layer_num);
    if (alpha == 255) {
        if (!f->LayerSolid[layer_num]) {
            for (i = 0; i < l->width; i++) {
                for (j = 0; j < f->NumChars; j++) {
                    if (l->map[i] == f->MaterialIDs_ALPHA[j]) {
                        l->map[i] = f->MaterialIDs_SOLID[j];
                        break;
                    }
                }
                for (j = 0; j < FONTS_NUM_FX; j++) {
                    if (l->map[i] == FONTS_FX_MatIDs_ALPHA[j]) {
                        l->map[i] = FONTS_FX_MatIDs_SOLID[j];
                        break;
                    }
                }
            }
            f->LayerSolid[layer_num] = 1;
        }
        l->flags &= ~LAYER_TRANSLUCENT;
    } else {
        if (f->LayerSolid[layer_num]) {
            for (i = 0; i < l->width; i++) {
                for (j = 0; j < f->NumChars; j++) {
                    if (l->map[i] == f->MaterialIDs_SOLID[j]) {
                        l->map[i] = f->MaterialIDs_ALPHA[j];
                        break;
                    }
                }
                for (j = 0; j < FONTS_NUM_FX; j++) {
                    if (l->map[i] == FONTS_FX_MatIDs_SOLID[j]) {
                        l->map[i] = FONTS_FX_MatIDs_ALPHA[j];
                        break;
                    }
                }
            }
            f->LayerSolid[layer_num] = 0;
        }
        l->flags |= LAYER_TRANSLUCENT;
    }
    l->a = alpha;
    if (f->Pool != NULL) {
        layer_util_SetLayerVisible(f->Pool, l, alpha != 0 && l->width != 0);
    }
}

/* Scales a printed text layer about the centre of its text, from the position it was printed at, and
   returns how far down that moved it. The layer has to hold at least one glyph: the last one's
   offset is read without a check. */
float __cdecl fonts_SetLayerScale(ushort font_id, ushort layer_num, float scale)
{
    fonts_font *f;
    layer *l;
    float width;
    float height;
    float dy;
    short min_x;
    short max_x;
    short right;
    short i;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1028);
    }
    f = fonts_table[font_id];
    l = f->Layers[layer_num];
    min_x = 10000;
    max_x = -10000;
    for (i = 0; i < l->width; i++) {
        right = l->offsets[i].x + fonts_GetMaterialWidth(font_id, l->map[i]);
        if (right > max_x) {
            max_x = right;
        }
        if (l->offsets[i].x < min_x) {
            min_x = l->offsets[i].x;
        }
    }
    width = (float)(max_x - min_x);
    height = (float)(l->offsets[l->width - 1].y + f->Height - l->offsets[0].y);

    l->scale_x = scale;
    l->scale_y = scale;
    dy = (1.0f - scale) * height / 2.0f;
    l->x = (float)f->LayerPos[layer_num].x + (1.0f - scale) * (width / 2.0f + (float)min_x);
    l->y = (float)f->LayerPos[layer_num].y + dy;
    return dy;
}

/* Returns one of the font's text layers; NULL where the font was loaded with fewer. */
layer *__cdecl fonts_GetLayer(ushort font_id, ushort layer_num)
{
    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1060);
    }
    return fonts_table[font_id]->Layers[layer_num];
}

/* Adds all of the font's text layers, hidden, to the pool it was loaded with, at the given priority;
   does nothing for a font without a pool. */
void __cdecl fonts_AddLayersToPool(ushort font_id, uchar priority)
{
    fonts_font *f;
    uint i;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1073);
    }
    f = fonts_table[font_id];
    if (f->Pool != NULL) {
        for (i = 0; i < f->MaxLayers; i++) {
            layer_util_AddLayer(f->Pool, f->Layers[i], priority);
        }
    }
}

/* Lays text out in one of the font's layers at (x, y), in the format fonts_SetFormat set, and returns
   the layer. With a pool the layer is shown, or hidden where the text has no glyphs. Word wrap
   writes line ends into text. */
layer *__cdecl fonts_Print(ushort font_id, char *text, ushort layer_num, short x, short y)
{
    fonts_font *f;
    layer *l;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1091);
    }
    f = fonts_table[font_id];
    if (layer_num > f->MaxLayers - 1) {
        _assert("layer_num <= f->MaxLayers-1", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1093);
    }
    f->PrintedLayers |= 1 << layer_num;
    f->LayerSolid[layer_num] = f->HasSolid;
    l = f->Layers[layer_num];
    if (l == NULL) {
        _assert("l", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1097);
    }
    l->offsets = &f->OffsetPool[f->MaxLen * layer_num];
    l->map = &f->MaterialPool[f->MaxLen * layer_num];
    fonts_LayoutText(font_id, l, f->MaxLen, text, x, y);
    if (f->Pool != NULL) {
        layer_util_SetLayerVisible(f->Pool, f->Layers[layer_num], l->width != 0);
    }
    if (!f->HasSolid) {
        l->flags |= LAYER_TRANSLUCENT;
    }
    f->LayerPos[layer_num].x = x;
    f->LayerPos[layer_num].y = y;
    return f->Layers[layer_num];
}

/* Fills l's map and offsets, which have to hold max_len glyphs, with the glyphs of text, and sets its
   glyph count and its position (x, y). In text, the codes 1 to 6 are the special-character images, a
   tab goes to the font's next tab stop, a newline starts a line and '~' one that is a single pixel
   lower. Word wrap replaces the space it breaks at with a newline, in text itself. That the glyphs
   fit is asserted only after they are written. */
void __cdecl fonts_LayoutText(ushort font_id, layer *l, uint max_len, char *text, short x, short y)
{
    fonts_font *f;
    ushort *map;
    layer_pos *offsets;
    uint pos;
    uint c;
    short pen_x;
    short pen_y;
    short line_end;
    short line_width;
    short i;
    uchar tab;
    uchar ch;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1146);
    }
    f = fonts_table[font_id];
    map = l->map;
    offsets = l->offsets;
    pos = c = pen_y = tab = 0;
    pen_x = fonts_GetLineIndent(pen_y);

    for (;;) {
        ch = text[pos++];
        switch (ch) {
        case ' ':
            pen_x += f->CellWidth + f->CharSpacing + f->SpaceAdjust;
            break;

        case '\t':
            if (f->TabStops != NULL) {
                pen_x = (short)f->TabStops[tab];
                if (tab < f->NumTabStops - 1) {
                    tab++;
                }
            }
            break;

        case '~':
            pen_y++;
            pen_x = fonts_GetLineIndent(pen_y);
            tab = 0;
            break;

        case '\n':
            pen_y += f->CellHeight + f->LineSpacing;
            pen_x = fonts_GetLineIndent(pen_y);
            tab = 0;
            break;

        case '\0':
            goto end_of_text;

        default:
            if (ch >= ' ') {
                ch = f->Mapping[ch];
                if (ch == 0xff) {
                    pen_x += f->CellWidth + f->CharSpacing;
                    continue;
                }
                map[c] = f->UseSolid ? f->MaterialIDs_SOLID[ch] : f->MaterialIDs_ALPHA[ch];
                offsets[c].x = pen_x;
                offsets[c].y = pen_y;
                pen_x += (f->FixedWidth ? f->CellWidth : f->Widths[ch]) + f->CharSpacing;
            } else {
                if (ch > FONTS_NUM_FX) {
                    pen_x += f->CellWidth + f->CharSpacing;
                    continue;
                }
                map[c] = FONTS_FX_MatIDs_SOLID[ch - 1];
                offsets[c].x = pen_x + fonts_fx_offsets[ch - 1].x;
                offsets[c].y = pen_y + fonts_fx_offsets[ch - 1].y;
                pen_x += fonts_fx_widths[ch - 1] + f->CharSpacing;
            }
            c++;
            if ((fonts_format_flags & FONTS_FORMAT_WRAP) && pen_x > fonts_wrap_width) {
                /* back to the last space, taking the glyphs since then out again */
                /* note: a line without a space runs back past its start, even past the text's */
                for (;;) {
                    pos--;
                    if (f->Mapping[(uchar)text[pos]] != 0xff) {
                        c--;
                    }
                    if (text[pos] == ' ') {
                        text[pos] = '\n';
                        break;
                    }
                }
            }
            break;
        }
    }

end_of_text:
    if (c > max_len) {
        _assert("c <= max_len", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1234);
    }
    l->width = (ushort)c;
    l->x = (float)x;
    l->y = (float)y;

    if (fonts_format_flags & (FONTS_FORMAT_CENTER | FONTS_FORMAT_RIGHT)) {
        pos = 0;
        while (pos < c) {
            /* a line ends where the next glyph is not further right */
            line_end = (short)pos;
            while ((uint)line_end < c) {
                if ((uint)line_end++ < c - 1 && offsets[line_end].x <= offsets[line_end - 1].x) {
                    break;
                }
            }
            line_width = fonts_GetMaterialWidth(font_id, map[line_end - 1]) + offsets[line_end - 1].x;
            for (i = (short)pos; i < line_end; i++) {
                offsets[i].x += (fonts_align_width - line_width)
                    / ((fonts_format_flags & FONTS_FORMAT_CENTER) ? 2 : 1);
            }
            pos = line_end;
        }
    }
}

/* Returns where a text line at height y starts: what the indent callback says, or 0 while the format
   has no FONTS_FORMAT_INDENT. */
short __cdecl fonts_GetLineIndent(short y)
{
    short indent;

    if (fonts_format_flags & FONTS_FORMAT_INDENT) {
        indent = fonts_indent_callback(y);
    } else {
        indent = 0;
    }
    return indent;
}

/* Sets the format of all text laid out from now on, in any font: the FONTS_FORMAT_ flags, the width
   that centered and right-aligned lines are placed in, and the width that word wrap breaks lines at. */
void __cdecl fonts_SetFormat(uchar flags, short align_width, short wrap_width)
{
    fonts_format_flags = flags;
    fonts_align_width = align_width;
    fonts_wrap_width = wrap_width;
}

/* Creates a text item that can fade from one text to another, on the font's layers layer_num and
   layer_num + 1: prints text into both and shows the first at full opacity, the second not at all.
   A later fade goes speed of its 255 steps every 1/30 s. The item keeps the pointer to text. */
fonts_fade *__cdecl fonts_CreateFade(ushort font_id, char *text, uchar speed, ushort layer_num, short x,
                                     short y)
{
    fonts_font *f;
    fonts_fade *fi;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1296);
    }
    f = fonts_table[font_id];
    fonts_Print(font_id, text, layer_num, x, y);
    fonts_Print(font_id, text, layer_num + 1, x, y);
    fi = gsys_malloc(sizeof(fonts_fade), 0);
    if (fi == NULL) {
        _assert("fi", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\fonts.c", 1303);
    }
    fi->Current = 0;
    fi->Dir = 0;
    fi->Pos = 0.0f;
    fi->FontID = (uchar)font_id;
    fi->LayerNum = (uchar)layer_num;
    fi->X = x;
    fi->Y = y;
    fi->Speed = speed;
    fi->Text = text;
    fi->Pool = f->Pool;
    fonts_UpdateFade(fi, 1.0f, 0.0f);
    return fi;
}

/* What fonts_UpdateGlow returns. */
#ifndef FONTS_GLOW_NONE
#define FONTS_GLOW_NONE 0
#define FONTS_GLOW_TYPING_STARTED 1
#define FONTS_GLOW_TYPED 2
#define FONTS_GLOW_ERASE_STARTED 3
#define FONTS_GLOW_LINE_ERASED 4
#define FONTS_GLOW_ERASED 5
#endif

#ifndef MIN
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#endif

/* Starts a cross-fade from the item's text to a new one: the new text is printed into the layer that
   held the previous text, and the old one again into the other. Pos of a fade still running then goes
   to that fade's end, from which the new one starts. The item keeps the pointer to the text, which has
   to stay valid until the next call.
   Returns the number of the layer that has the new text. */
int __cdecl fonts_SetFadeText(fonts_fade *fi, char *text)
{
    fi->Current = 1 - fi->Current;
    fonts_Print(fi->FontID, text, fi->Current + fi->LayerNum, fi->X, fi->Y);
    fonts_Print(fi->FontID, fi->Text, 1 - fi->Current + fi->LayerNum, fi->X, fi->Y);

    if (fi->Dir != 0) {
        fi->Pos = (float)(fi->Dir == -1 ? 0 : 255);
    }
    fi->Dir = fi->Pos == 255.0f ? -1 : 1;
    fi->Text = text;
    return fi->Current + fi->LayerNum;
}

/* Returns the layer of a cross-fade item that holds its current text. */
layer *__cdecl fonts_GetFadeLayer(fonts_fade *fi)
{
    return fonts_GetLayer(fi->FontID, fi->Current + fi->LayerNum);
}

/* Returns the layer of a cross-fade item that holds its previous text. */
layer *__cdecl fonts_GetFadeOldLayer(fonts_fade *fi)
{
    return fonts_GetLayer(fi->FontID, 1 - fi->Current + fi->LayerNum);
}

/* Advances a cross-fade by dt seconds, Speed steps of Pos every 1/30 s, and stops it when Pos leaves
   0 to 255. In any case sets the alphas of the item's two layers, opacity * (255 - Pos) for the first
   and opacity * Pos for the second. */
void __cdecl fonts_UpdateFade(fonts_fade *fi, float opacity, float dt)
{
    /* note: the two layers are fetched and not used. */
    fonts_GetLayer(fi->FontID, fi->LayerNum);
    fonts_GetLayer(fi->FontID, fi->LayerNum + 1);

    if (fi->Dir != 0) {
        fi->Pos = fi->Dir * fi->Speed * dt * 30.0f + fi->Pos;
        if (fi->Pos < 0.0f || fi->Pos > 255.0f) {
            fi->Dir = 0;
            if (fi->Pos < 0.0f) {
                fi->Pos = 0.0f;
            }
            if (fi->Pos > 255.0f) {
                fi->Pos = 255.0f;
            }
        }
    }

    fonts_SetLayerAlpha(fi->FontID, fi->LayerNum, (uchar)(int)((255.0f - fi->Pos) * opacity));
    fonts_SetLayerAlpha(fi->FontID, fi->LayerNum + 1, (uchar)(int)(opacity * fi->Pos));
}

/* Returns whether a cross-fade item is still fading. */
bool __cdecl fonts_IsFading(fonts_fade *fi)
{
    return fi->Dir != 0;
}

/* Creates a typewriter item that types rate characters a second into one text layer of the font, at
   (x, y). It has a glow layer, which draws the newest characters again, scale times as large and with
   the given alpha, and a cursor block; both go into the font's pool, if it has one, hidden. The text
   layer is printed empty. */
fonts_glow *__cdecl fonts_CreateGlow(ushort font_id, uchar rate, ushort layer_num, short x, short y,
                                     uchar alpha, float scale)
{
    fonts_font *f;
    fonts_glow *gl;
    layer *l;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1406);
    }
    f = fonts_table[font_id];

    gl = gsys_malloc(sizeof(fonts_glow), 0);
    if (gl == NULL) {
        _assert("gl", FONTS_C_FILE, 1410);
    }
    memset(gl, 0, sizeof(fonts_glow));
    gl->FontID = (uchar)font_id;
    gl->LayerNum = (uchar)layer_num;
    gl->X = x;
    gl->Y = y;
    gl->Alpha = alpha;
    gl->Scale = scale;
    gl->Rate = rate;
    gl->Pool = f->Pool;
    gl->Block = fonts_CreateBlock(f->CellWidth, f->Height);
    gl->Block->Layer.a = 0;

    l = &gl->Layer;
    l->scale_x = 1.0f;
    l->scale_y = 1.0f;
    l->flags = LAYER_TILE_OFFSETS | LAYER_COLORED;
    l->width = 1;
    l->height = 1;
    if (!f->HasSolid) {
        l->flags |= LAYER_TRANSLUCENT;
    }

    if (f->Pool != NULL) {
        layer_util_AddLayer(f->Pool, l, 10);
        layer_util_AddLayer(f->Pool, &gl->Block->Layer, 10);
        layer_util_SetLayerVisible(f->Pool, l, false);
        layer_util_SetLayerVisible(f->Pool, &gl->Block->Layer, false);
    }
    fonts_Print(gl->FontID, "", gl->LayerNum, gl->X, gl->Y);
    return gl;
}

/* Starts typing a text in a typewriter item: prints the whole of it into the item's layer, hidden, and
   resets the timers. The newest glow_len characters will glow. Does nothing while the item erases. The
   item needs a pool here, which fonts_UpdateGlow does without. */
void __cdecl fonts_StartGlow(fonts_glow *gl, char *text, uchar glow_len)
{
    layer *l;

    if (!gl->Erasing) {
        gl->Time = 0.0f;
        gl->GlowTime = 0.0f;
        gl->GlowLen = glow_len;
        gl->Typed = false;
        /* note: GlowLen is a byte, so this never fails. */
        if (gl->GlowLen > FONTS_MAX_GLOW_LEN) {
            _assert("gl->GlowLen <= FONTS_MAX_GLOW_LEN", FONTS_C_FILE, 1460);
        }
        fonts_Print(gl->FontID, text, gl->LayerNum, gl->X, gl->Y);
        l = fonts_GetLayer(gl->FontID, gl->LayerNum);
        layer_util_SetLayerVisible(gl->Pool, l, false);
        gl->NumChars = l->width;
        gl->Active = true;
    }
}

/* Advances a typewriter item by dt seconds.
   Typing, it shows the first Time * Rate characters (at least one, where the text has any), the last
   GlowLen of them drawn again larger and brighter by the glow layer, and the cursor block on the
   newest. When all are shown the block goes, and the glow shrinks by a character every 1/30 s until
   the item is idle.
   Erasing, it takes the first line off the text whenever more than 0.05 s have passed, and the glow
   covers the first line left; the block is not shown.
   Returns a FONTS_GLOW_ event. FONTS_GLOW_ERASE_STARTED comes from every update that finds the timer at
   0, so again from the one after each erased line, even where that update erases a line itself. */
uchar __cdecl fonts_UpdateGlow(fonts_glow *gl, float dt)
{
    ushort event = FONTS_GLOW_NONE;
    fonts_block *block = gl->Block;
    fonts_font *f;
    layer *l;
    layer *glow;
    ushort line_y;
    ushort num_glow;
    ushort i;
    float ofs_x;
    float ofs_y;

    if (gl->Erasing) {
        if (gl->Time == 0.0f) {
            event = FONTS_GLOW_ERASE_STARTED;
        }
        gl->Time += dt;
        if (gl->Time > 0.05f) {
            i = 0;
            gl->Time = 0.0f;
            l = fonts_GetLayer(gl->FontID, gl->LayerNum);
            /* note: unsigned here and signed in the layer, so a line at a negative y is not found, and
               nothing is taken off. */
            line_y = l->offsets[0].y;
            if (event != FONTS_GLOW_ERASE_STARTED) {
                event = FONTS_GLOW_LINE_ERASED;
            }
            while (l->offsets[i].y == line_y) {
                i++;
                if (l->width == i) {
                    gl->Erasing = false;
                    if (gl->Pool != NULL) {
                        layer_util_SetLayerVisible(gl->Pool, fonts_GetLayer(gl->FontID, gl->LayerNum),
                                                   false);
                        layer_util_SetLayerVisible(gl->Pool, &block->Layer, false);
                        layer_util_SetLayerVisible(gl->Pool, &gl->Layer, false);
                    }
                    return FONTS_GLOW_ERASED;
                }
            }
            l->map += i;
            l->offsets += i;
            l->width -= i;

            /* note: on the last line this reads the offset after the layer's last, and returns with the
               glow layer as it was if that one has the line's y too. */
            i = 0;
            line_y = l->offsets[0].y;
            while (l->offsets[i].y == line_y) {
                if (l->width == i) {
                    return (uchar)event;
                }
                i++;
            }
            num_glow = i;
            glow = &gl->Layer;
        } else {
            return (uchar)event;
        }
    } else if (gl->Active) {
        l = fonts_GetLayer(gl->FontID, gl->LayerNum);
        if (gl->Time == 0.0f) {
            event = FONTS_GLOW_TYPING_STARTED;
        }
        gl->Time += dt;
        gl->NumShown = (ushort)(int)(gl->Time * gl->Rate);
        if (gl->NumShown == 0) {
            gl->NumShown = 1;
        }
        if (gl->NumShown > gl->NumChars) {
            gl->NumShown = gl->NumChars;
        }
        l->width = gl->NumShown;
        glow = &gl->Layer;
        num_glow = MIN(l->width, gl->GlowLen);
    } else {
        return (uchar)event;
    }

    /* Half of what the font's cell grows by, over Scale. */
    /* note: the offsets below take it off in pixels and are divided by Scale themselves, so for a Scale
       above 1 the glow stands a little right of and below the character's middle. */
    f = fonts_table[gl->FontID];
    ofs_x = (gl->Scale - 1.0f) * f->CellWidth / (2.0f * gl->Scale);
    ofs_y = (gl->Scale - 1.0f) * f->Height / (2.0f * gl->Scale);
    for (i = 0; i < num_glow; i++) {
        if (!gl->Erasing) {
            gl->Offsets[i].x =
                (short)(int)((l->offsets[l->width - num_glow + i].x - ofs_x) / gl->Scale + 0.5f);
            gl->Offsets[i].y =
                (short)(int)((l->offsets[l->width - num_glow + i].y - ofs_y) / gl->Scale + 0.5f);
        } else {
            gl->Offsets[i].x = (short)(int)((l->offsets[i].x - ofs_x) / gl->Scale + 0.5f);
            gl->Offsets[i].y = (short)(int)((l->offsets[i].y - ofs_y) / gl->Scale + 0.5f);
        }
    }

    glow->offsets = gl->Offsets;
    glow->width = num_glow;
    glow->map = gl->Erasing ? l->map : &l->map[l->width - num_glow];
    glow->x = l->x;
    glow->y = l->y;
    glow->r = (uchar)(int)MIN(l->r * 1.2f, 255.0f);
    glow->g = (uchar)(int)MIN(l->g * 1.2f, 255.0f);
    glow->b = (uchar)(int)MIN(l->b * 1.2f, 255.0f);
    glow->a = gl->Alpha;
    glow->scale_x = gl->Scale;
    glow->scale_y = gl->Scale;

    block->Layer.x = l->x + l->offsets[l->width - 1].x;
    block->Layer.y = l->y + l->offsets[l->width - 1].y;
    block->Layer.r = (uchar)(int)MIN(l->r * 1.8f, 255.0f);
    block->Layer.g = (uchar)(int)MIN(l->g * 1.8f, 255.0f);
    block->Layer.b = (uchar)(int)MIN(l->b * 1.8f, 255.0f);
    block->Layer.a = gl->Erasing ? 0 : 128;

    if (gl->Pool != NULL) {
        layer_util_SetLayerVisible(gl->Pool, &block->Layer, block->Layer.a != 0);
        layer_util_SetLayerVisible(gl->Pool, &gl->Layer, glow->width != 0);
        layer_util_SetLayerVisible(gl->Pool, l, gl->NumShown != 0);
    }

    if (!gl->Erasing && gl->NumShown == gl->NumChars) {
        if (gl->Pool != NULL) {
            layer_util_SetLayerVisible(gl->Pool, &block->Layer, false);
        }
        if (!gl->Typed) {
            gl->Typed = true;
            event = FONTS_GLOW_TYPED;
        }
        if (gl->GlowLen > 0) {
            gl->GlowTime += dt;
            if (gl->GlowTime > 1.0f / 30.0f) {
                gl->GlowTime = 0.0f;
                gl->GlowLen--;
            }
        } else {
            gl->Active = false;
        }
    }
    return (uchar)event;
}

/* Returns whether a typewriter item is neither typing (or letting its glow run out) nor erasing. */
bool __cdecl fonts_IsGlowIdle(fonts_glow *gl)
{
    return !gl->Active && !gl->Erasing;
}

/* Returns the glow layer of a typewriter item. */
layer *__cdecl fonts_GetGlowLayer(fonts_glow *gl)
{
    return &gl->Layer;
}

/* Returns the cursor block of a typewriter item. */
fonts_block *__cdecl fonts_GetGlowBlock(fonts_glow *gl)
{
    return gl->Block;
}

/* Makes a typewriter item stop typing and erase its text line by line, which fonts_UpdateGlow does.
   Does nothing if it is erasing already. */
void __cdecl fonts_EraseGlow(fonts_glow *gl)
{
    if (!gl->Erasing) {
        gl->Active = false;
        gl->Erasing = true;
        gl->Time = 0.0f;
    }
}

/* Creates a layer of one tile, a filled box of xsize by ysize pixels (64 at most each way) with a
   material of its own. It is in no pool yet. */
fonts_block *__cdecl fonts_CreateBlock(short xsize, short ysize)
{
    hal_material_desc mat = {
        .flags = HAL_MATERIAL_TEXTURED,
        .tex_id = 0,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .specular = 0.0f,
        .spec_exponent = 0,
        .name = "ZA_fnt",
    };
    hal_tex_info tex_info = {
        .data = {NULL},
        .name = "ZA_fnt",
        .width = 0,
        .height = 0,
        .level = 1,
        .alpha_shift = 0,
        .format = HAL_FORMAT_GREY8,
        .colorkey = {0, 0, 0, 0},
    };
    fonts_block *b;
    layer *l;

    if (xsize > 64 || ysize > 64) {
        _assert("(xsize <= 64) && (ysize <= 64)", FONTS_C_FILE, 1675);
    }
    b = gsys_malloc(sizeof(fonts_block), 0);
    if (b == NULL) {
        _assert("b", FONTS_C_FILE, 1677);
    }
    memset(b, 0, sizeof(fonts_block));

    tex_info.width = xsize;
    tex_info.height = ysize;
    tex_info.data[0] = gsys_malloc(xsize * ysize, 0);
    if (tex_info.data[0] == NULL) {
        _assert("tex_info.data[0]", FONTS_C_FILE, 1684);
    }
    memset(tex_info.data[0], 0xff, xsize * ysize);
    b->MatID = hal_CreateMaterial(&mat, &tex_info, false);
    if (b->MatID == HAL_MATERR) {
        _assert("b->MatID != HAL_MATERR", FONTS_C_FILE, 1687);
    }
    gsys_free(tex_info.data[0]);

    l = &b->Layer;
    l->next = l->prev = NULL;
    l->width = l->height = 1;
    l->x = l->y = 0.0f;
    l->scale_x = l->scale_y = 1.0f;
    l->depth = 0.0f;
    l->flags = LAYER_COLORED | LAYER_TRANSLUCENT;
    l->map = &b->MatID;
    l->offsets = NULL;
    l->r = l->g = l->b = l->a = 0xff;
    return b;
}

/* Returns the SOLID material of a character of the font, or HAL_MATERR if the font does not have the
   character. */
ushort __cdecl fonts_GetSolidMaterial(ushort font_id, char c)
{
    fonts_font *f;
    ushort i;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1715);
    }
    f = fonts_table[font_id];
    for (i = 0; i < f->NumChars; i++) {
        if (f->Chars[i] == (uchar)c) {
            return f->MaterialIDs_SOLID[i];
        }
    }
    return HAL_MATERR;
}

/* Returns the ALPHA material of a character of the font or, for a code of 1 to 6 the font does not
   have, of that effect glyph; HAL_MATERR if there is neither. */
ushort __cdecl fonts_GetAlphaMaterial(ushort font_id, char c)
{
    fonts_font *f;
    ushort i;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1734);
    }
    f = fonts_table[font_id];
    for (i = 0; i < f->NumChars; i++) {
        if (f->Chars[i] == (uchar)c) {
            return f->MaterialIDs_ALPHA[i];
        }
    }
    for (i = 0; i < FONTS_NUM_FX; i++) {
        if (c == (char)(i + 1)) {
            return FONTS_FX_MatIDs_ALPHA[i];
        }
    }
    return HAL_MATERR;
}

/* Returns the width of a character from the font's width table, or 0 if the font does not have the
   character. */
short __cdecl fonts_GetCharWidth(ushort font_id, char c)
{
    fonts_font *f;
    ushort i;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1758);
    }
    f = fonts_table[font_id];
    for (i = 0; i < f->NumChars; i++) {
        if (f->Chars[i] == (uchar)c) {
            return f->Widths[i];
        }
    }
    return 0;
}

/* Returns the height of the font's characters. */
short __cdecl fonts_GetHeight(ushort font_id)
{
    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1776);
    }
    return fonts_table[font_id]->Height;
}

/* Returns the width of the glyph a material belongs to, SOLID or ALPHA: the cell's in a fixed-width
   font, else the character's. An effect glyph is found by its SOLID material only. 0 if the material is
   none of these. */
short __cdecl fonts_GetMaterialWidth(ushort font_id, ushort material)
{
    fonts_font *f;
    ushort i;
    ushort j;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1791);
    }
    f = fonts_table[font_id];
    for (i = 0; i < f->NumChars; i++) {
        if (f->MaterialIDs_ALPHA[i] == material || f->MaterialIDs_SOLID[i] == material) {
            return f->FixedWidth ? f->CellWidth : f->Widths[i];
        }
    }
    for (j = 0; j < FONTS_NUM_FX; j++) {
        if (FONTS_FX_MatIDs_SOLID[j] == material) {
            return fonts_fx_widths[j];
        }
    }
    return 0;
}

/* Sets the function that gives the indent of a text line at height y. */
void __cdecl fonts_SetIndentCallback(fonts_indent_fn callback)
{
    fonts_indent_callback = callback;
}

/* Sets the font's tab stops. The font keeps the pointer, so the table has to stay valid while the font
   prints with it. */
void __cdecl fonts_SetTabStops(ushort font_id, ushort *tab_stops, uchar num_tab_stops)
{
    fonts_font *f;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1828);
    }
    f = fonts_table[font_id];
    f->TabStops = tab_stops;
    f->NumTabStops = num_tab_stops;
}

/* Takes the font's tab stops away. */
void __cdecl fonts_ClearTabStops(ushort font_id)
{
    fonts_font *f;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1843);
    }
    f = fonts_table[font_id];
    f->TabStops = NULL;
    f->NumTabStops = 0;
}

/* Returns the height of the text in a layer, from the top of its first character to the bottom of its
   last, times the layer's vertical scale. The layer has to hold at least one character. */
short __cdecl fonts_GetTextHeight(ushort font_id, ushort layer_num)
{
    fonts_font *f;
    layer *l;
    short height;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1860);
    }
    f = fonts_table[font_id];
    l = f->Layers[layer_num];
    height = l->offsets[l->width - 1].y - l->offsets[0].y + f->Height;
    height *= l->scale_y;
    return height;
}

/* Returns the distance from one text line of the font to the next: the cell's height and the line
   spacing. */
short __cdecl fonts_GetLineHeight(ushort font_id)
{
    fonts_font *f;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1878);
    }
    f = fonts_table[font_id];
    return f->CellHeight + f->LineSpacing;
}

/* Sets whether later prints with the font take its ALPHA materials (use_alpha) or its SOLID ones. */
void __cdecl fonts_SetAlphaMode(ushort font_id, bool use_alpha)
{
    fonts_font *f;

    if (font_id >= FONTS_MAX_FONTS) {
        _assert("font_id < FONTS_MAX_FONTS", FONTS_C_FILE, 1892);
    }
    f = fonts_table[font_id];
    f->UseSolid = !use_alpha;
}
