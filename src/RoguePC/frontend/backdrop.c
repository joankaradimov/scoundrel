#include "rs3d_decls.h"

/* backdrop.c: the full pictures behind the front end's screens and the smaller ones on them. A backdrop is
   an image cut into tiles, with a material for each tile and one layer that shows them all; it is read from
   a JPEG or from an image resource, both under "backdrop/", and another JPEG can be loaded into its tiles
   later. The module also has the front end's fade to black, a black layer (TheLayer) stretched over the view
   whose alpha rises, and the drop shadows of pictures and of the slider on the title's screens. The title's
   screens, the level selection, the hangar and the opening crawl use it. A load is over when
   backdrop_StartReload returns, though its callers still ask backdrop_GetFinishedLoad for the end. */

#ifndef BACKDROP_C_FILE
#define BACKDROP_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\backdrop.c"
#endif

/* the material id that stands for no material; the asserts spell the name */
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

/* hal_material_desc.flags: the material has a texture */
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif

/* the pixel format of an image, a texture and a JPEG decoder's output */
#ifndef HAL_FORMAT_KIND
#define HAL_FORMAT_KIND 0xf
#endif
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0
#endif
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 2
#endif
#ifndef HAL_FORMAT_RGB32
#define HAL_FORMAT_RGB32 3
#endif
#ifndef HAL_FORMAT_GREY4
#define HAL_FORMAT_GREY4 4
#endif
#ifndef HAL_FORMAT_GREY8
#define HAL_FORMAT_GREY8 5
#endif

/* a separate alpha map of 8 or of 4 bits a texel, at the data pointer after the pixels' */
#ifndef HAL_FORMAT_ALPHA_MAP8
#define HAL_FORMAT_ALPHA_MAP8 0x400
#endif
#ifndef HAL_FORMAT_ALPHA_MAP4
#define HAL_FORMAT_ALPHA_MAP4 0x800
#endif
/* a pixel's value is its alpha too */
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000
#endif
/* the palette's entries, or the texels, have an alpha of their own: a palette entry is four bytes, not three */
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000
#endif

/* backdrop.Flags: a second JPEG, '<name>alpha', holds the alpha, decoded to 4 or to 8 bits */
#ifndef BACKDROP_ALPHA4
#define BACKDROP_ALPHA4 0x2
#endif
#ifndef BACKDROP_ALPHA8
#define BACKDROP_ALPHA8 0x4
#endif

/* jpeg_dec_params.flags */
#ifndef JPEG_SMOOTH_CHROMA
#define JPEG_SMOOTH_CHROMA 0x10
#endif
#ifndef JPEG_ANY_SIZE
#define JPEG_ANY_SIZE 0x40 /* the image need not be a whole number of tiles */
#endif
#ifndef JPEG_SCALE_TO_REF
#define JPEG_SCALE_TO_REF 0x80 /* scale from the image's size to ref_width x ref_height */
#endif

/* layer.flags */
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2 /* drawn in the layer's r, g, b and a */
#endif
#ifndef LAYER_POINT_SAMPLED
#define LAYER_POINT_SAMPLED 0x20
#endif

/* Creates a backdrop from the JPEG resource 'backdrop/<name>': decodes all of its tiles into materials
   and sizes its layer to the image. */
backdrop *__cdecl backdrop_LoadJpeg(char *name, ushort format, short tile_width, short tile_height,
                                    uint flags, int thread_id)
{
    backdrop *b;
    backdrop_reader r;
    layer *l;
    uint i;

    b = backdrop_Create(format, tile_width, tile_height, flags);
    backdrop_BeginJpegLoad(b, &r, name, thread_id);
    backdrop_LoadJpegTiles(b, &r, (ushort)b->NumTiles);

    l = b->Layer;
    l->width = r.d->width / tile_width;
    l->height = r.d->height / tile_height;
    l->scale_x = 1.0f;
    l->scale_y = 1.0f;
    l->r = 0xff;
    l->g = 0xff;
    l->b = 0xff;
    l->a = 0xff;
    for (i = 0; i < b->NumTiles; i++)
        l->map[i] = b->MaterialIDs[i];

    backdrop_EndJpegLoad(b, &r);
    return b;
}

/* Decodes the JPEG resource 'backdrop/<name>' into the tiles of a backdrop that backdrop_Create or
   backdrop_CreateCompatible made. */
void __cdecl backdrop_ReloadJpeg(backdrop *b, char *name, int thread_id)
{
    backdrop_reader r;

    backdrop_BeginJpegLoad(b, &r, name, thread_id);
    backdrop_LoadJpegTiles(b, &r, (ushort)b->NumTiles);
    backdrop_EndJpegLoad(b, &r);
}

/* Opens 'backdrop/<name>', and '<name>alpha' where b's flags ask for an alpha map, as JPEG decoders in r
   and prepares r's material, texture and tile buffers. Where b's image has no size yet, it takes the
   JPEG's, and b gets its material table and its layer. */
void __cdecl backdrop_BeginJpegLoad(backdrop *b, backdrop_reader *r, char *name, int thread_id)
{
    jpeg_dec_params dec_params;
    char path[48];
    uchar error[4];
    layer *l;
    uint i;
    uint tile_size;
    uint alpha_size;

    dec_params.tile_width = b->TileWidth;
    dec_params.tile_height = b->TileHeight;
    dec_params.ref_width = b->ScaledWidth;
    dec_params.ref_height = b->ScaledHeight;
    dec_params.format = b->Image->format;
    dec_params.malloc_flags = 0;
    dec_params.flags = JPEG_ANY_SIZE | JPEG_SMOOTH_CHROMA;
    if (b->ScaledWidth != 0 && b->ScaledHeight != 0)
        dec_params.flags |= JPEG_SCALE_TO_REF;

    sprintf(path, "backdrop/%s", name);
    r->d = jpeg_Open(path, &dec_params, error, thread_id);
    if (r->d == NULL)
        _assert("r->d", BACKDROP_C_FILE, 149);

    if (b->Image->width == 0) {
        b->Image->width = r->d->width;
        b->Image->height = r->d->height;
        switch (b->Image->format) {
        case HAL_FORMAT_RGB32:
            b->NibblesPerPixel = 8;
            break;
        case HAL_FORMAT_RGB16:
            b->NibblesPerPixel = 4;
            break;
        case HAL_FORMAT_GREY8:
            b->NibblesPerPixel = 2;
            break;
        case HAL_FORMAT_GREY4:
            b->NibblesPerPixel = 1;
            break;
        }
        b->NumTiles = ((b->Image->width + b->TileWidth - 1) / b->TileWidth)
                      * ((b->Image->height + b->TileHeight - 1) / b->TileHeight);

        b->MaterialIDs = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
        if (b->MaterialIDs == NULL)
            _assert("b->MaterialIDs", BACKDROP_C_FILE, 166);
        for (i = 0; i < b->NumTiles; i++)
            b->MaterialIDs[i] = HAL_MATERR;

        if (b->Layer == NULL) {
            b->Layer = gsys_malloc(sizeof(layer), 0);
            if (b->Layer == NULL)
                _assert("b->Layer", BACKDROP_C_FILE, 172);
            memset(b->Layer, 0, sizeof(layer));
        }
        l = b->Layer;
        l->map = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
        if (l->map == NULL)
            _assert("l->map", BACKDROP_C_FILE, 177);
        l->width = r->d->width / b->TileWidth;
        l->height = r->d->height / b->TileHeight;
        l->scale_x = 1.0f;
        l->scale_y = 1.0f;
        l->r = 0xff;
        l->g = 0xff;
        l->b = 0xff;
        l->a = 0xff;
    }

    strcpy(r->mat_name, "P____");
    strcpy(r->tex_name, "Q_____");
    r->mat_name[1] = b->Letter + 'A';
    r->tex_name[1] = b->Letter + 'A';
    memset(&r->mat_desc, 0, sizeof(r->mat_desc));
    memset(&r->tex_info, 0, sizeof(r->tex_info));
    /* note: mat_desc.flags stays 0; the material is stored as textured since it is given a texture */
    strcpy(r->mat_desc.name, r->mat_name);
    r->tex_info.name = r->tex_name;
    r->tex_info.width = b->TileWidth;
    r->tex_info.height = b->TileHeight;
    r->tex_info.level = 1;
    r->tex_info.format = b->Image->format;

    if (b->Flags & (BACKDROP_ALPHA4 | BACKDROP_ALPHA8)) {
        if (b->Flags & BACKDROP_ALPHA4) {
            r->tex_info.format |= HAL_FORMAT_ALPHA_MAP4;
            dec_params.format = HAL_FORMAT_GREY4;
        }
        if (b->Flags & BACKDROP_ALPHA8) {
            r->tex_info.format |= HAL_FORMAT_ALPHA_MAP8;
            dec_params.format = HAL_FORMAT_GREY8;
        }
        /* the alpha has half the picture's width and height */
        dec_params.tile_width = b->TileWidth >> 1;
        dec_params.tile_height = b->TileHeight >> 1;
        r->tex_info.alpha_shift = 1;
        r->d_a = jpeg_Open(backdrop_GetAlphaName(path), &dec_params, error, thread_id);
        if (r->d_a == NULL)
            _assert("r->d_a", BACKDROP_C_FILE, 215);
    }

    tile_size = b->TileWidth * b->TileHeight * b->NibblesPerPixel / 2;
    alpha_size = (b->Flags & (BACKDROP_ALPHA4 | BACKDROP_ALPHA8)) ? b->TileWidth * b->TileHeight / 4 : 0;
    r->tex_info.data[0] = gsys_malloc(tile_size, 0);
    if (r->tex_info.data[0] == NULL)
        _assert("r->tex_info.data[0]", BACKDROP_C_FILE, 224);
    if (b->Flags & (BACKDROP_ALPHA4 | BACKDROP_ALPHA8)) {
        r->tex_info.data[1] = gsys_malloc(alpha_size, 0);
        if (r->tex_info.data[1] == NULL)
            _assert("r->tex_info.data[1]", BACKDROP_C_FILE, 227);
    }
    r->curr_tile = 0;
}

/* Decodes the next num_tiles tiles from r's decoders and makes a material of each, or puts it in place of
   the one the tile has; stores the ids in b's material table and in its layer's map. */
void __cdecl backdrop_LoadJpegTiles(backdrop *b, backdrop_reader *r, ushort num_tiles)
{
    uint i;

    for (i = 0; i < num_tiles; i++) {
        sprintf(r->mat_desc.name + 2, "%03ld", r->curr_tile);
        sprintf(r->tex_info.name + 2, "%03ld", r->curr_tile);
        jpeg_DecodeTile(r->d, r->tex_info.data[0]);
        if (b->Flags & (BACKDROP_ALPHA4 | BACKDROP_ALPHA8))
            jpeg_DecodeTile(r->d_a, r->tex_info.data[1]);

        b->MaterialIDs[r->curr_tile] =
            b->MaterialIDs[r->curr_tile] == HAL_MATERR
                ? hal_CreateMaterial(&r->mat_desc, &r->tex_info, false)
                : hal_ReplaceMaterial(b->MaterialIDs[r->curr_tile], &r->mat_desc, &r->tex_info, false);
        if (b->MaterialIDs[r->curr_tile] == HAL_MATERR)
            _assert("b->MaterialIDs[r->curr_tile] != HAL_MATERR", BACKDROP_C_FILE, 251);
        b->Layer->map[r->curr_tile] = b->MaterialIDs[r->curr_tile];
        r->curr_tile++;
    }
}

/* Frees r's tile buffers and closes its decoders. */
void __cdecl backdrop_EndJpegLoad(backdrop *b, backdrop_reader *r)
{
    if (b->Flags & (BACKDROP_ALPHA4 | BACKDROP_ALPHA8)) {
        gsys_free(r->tex_info.data[1]);
        jpeg_Close(r->d_a);
    }
    gsys_free(r->tex_info.data[0]);
    jpeg_Close(r->d);
}

/* Allocates a backdrop for JPEG images, with the next material letter and an image header of no size: the
   first load gives it its size, its material table and its layer. */
backdrop *__cdecl backdrop_Create(ushort format, ushort tile_width, ushort tile_height, uint flags)
{
    backdrop *b;

    b = gsys_malloc(sizeof(backdrop), 0);
    if (b == NULL)
        _assert("b", BACKDROP_C_FILE, 286);
    memset(b, 0, sizeof(backdrop));
    b->Image = gsys_malloc(sizeof(backdrop_image), 0);
    if (b->Image == NULL)
        _assert("b->Image", BACKDROP_C_FILE, 290);
    memset(b->Image, 0, sizeof(backdrop_image));
    b->Image->format = format;
    b->Flags = flags;
    b->TileWidth = tile_width;
    b->TileHeight = tile_height;
    b->Letter = backdrop_next_letter;
    backdrop_next_letter++;
    return b;
}

/* Creates a backdrop with src's format, tile size and material letter for an image of width x height
   pixels, with its layer and its material table, whose ids it does not set: backdrop_CopyTiles does.
   Where neither scaled_width nor scaled_height is 0, a JPEG loaded into it is scaled from its own
   size to scaled_width x scaled_height. */
backdrop *__cdecl backdrop_CreateCompatible(backdrop *src, ushort width, ushort height, uint flags,
                                            ushort scaled_width, ushort scaled_height)
{
    backdrop *b;
    layer *l;

    b = backdrop_Create(src->Image->format, src->TileWidth, src->TileHeight, flags);
    backdrop_next_letter--;
    b->Letter = src->Letter;
    b->Image->width = width;
    b->Image->height = height;
    b->ScaledWidth = scaled_width;
    b->ScaledHeight = scaled_height;
    switch (b->Image->format) {
    case HAL_FORMAT_RGB32:
        b->NibblesPerPixel = 8;
        break;
    case HAL_FORMAT_RGB16:
        b->NibblesPerPixel = 4;
        break;
    case HAL_FORMAT_GREY8:
        b->NibblesPerPixel = 2;
        break;
    case HAL_FORMAT_GREY4:
        b->NibblesPerPixel = 1;
        break;
    }
    b->NumTiles = ((b->Image->width + b->TileWidth - 1) / b->TileWidth)
                  * ((b->Image->height + b->TileHeight - 1) / b->TileHeight);

    b->MaterialIDs = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
    if (b->MaterialIDs == NULL)
        _assert("b->MaterialIDs", BACKDROP_C_FILE, 334);

    b->Layer = gsys_malloc(sizeof(layer), 0);
    if (b->Layer == NULL)
        _assert("b->Layer", BACKDROP_C_FILE, 338);
    memset(b->Layer, 0, sizeof(layer));
    l = b->Layer;
    l->map = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
    if (l->map == NULL)
        _assert("l->map", BACKDROP_C_FILE, 342);
    l->width = width / b->TileWidth;
    l->height = height / b->TileHeight;
    l->scale_x = 1.0f;
    l->scale_y = 1.0f;
    l->r = 0xff;
    l->g = 0xff;
    l->b = 0xff;
    l->a = 0xff;
    return b;
}

/* Copies dst->NumTiles material ids from src's table, from tile first_tile on, into dst's table and its
   layer's map. */
void __cdecl backdrop_CopyTiles(backdrop *dst, backdrop *src, ushort first_tile)
{
    uint i;

    for (i = 0; i < dst->NumTiles; i++) {
        dst->MaterialIDs[i] = src->MaterialIDs[first_tile + i];
        dst->Layer->map[i] = dst->MaterialIDs[i];
    }
}

/* Loads the image resource 'backdrop/<name>', cuts it into tiles and makes a material of each and a layer
   that shows them; with alpha a pixel's value is its alpha too. The image is freed: b->Image is NULL. */
backdrop *__cdecl backdrop_Load(char *name, ushort tile_width, ushort tile_height, bool alpha)
{
    backdrop *b;
    layer *l;
    hal_material_desc mat_desc;
    hal_tex_info tex_info;
    char mat_name[8];
    char tex_name[8];
    char path[64];
    uchar *pixels;
    uchar *tile;
    int num_colors;
    int tile_size;
    uint offset;
    uint i;
    uint y;

    b = gsys_malloc(sizeof(backdrop), 0);
    if (b == NULL)
        _assert("b", BACKDROP_C_FILE, 381);
    memset(b, 0, sizeof(backdrop));
    sprintf(path, "backdrop/%s", name);
    b->Image = data_LoadResource(path);
    if (b->Image == NULL)
        _assert("b->Image", BACKDROP_C_FILE, 386);
    b->Flags = 0;
    b->TileWidth = tile_width;
    b->TileHeight = tile_height;
    b->Letter = backdrop_next_letter;
    backdrop_next_letter++;

    num_colors = 256;
    b->NibblesPerPixel = 2;
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_PAL4) {
        b->NibblesPerPixel = 1;
        num_colors = 16;
    }
    /* note: a HAL_FORMAT_GREY4 image keeps the 2 nibbles of an 8-bit one */
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB16)
        b->NibblesPerPixel = 4;
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB32)
        b->NibblesPerPixel = 8;
    b->NumTiles = (b->Image->width + b->TileWidth - 1) / b->TileWidth;
    b->NumTiles *= (b->Image->height + b->TileHeight - 1) / b->TileHeight;

    b->MaterialIDs = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
    if (b->MaterialIDs == NULL)
        _assert("b->MaterialIDs", BACKDROP_C_FILE, 406);
    for (i = 0; i < b->NumTiles; i++)
        b->MaterialIDs[i] = HAL_MATERR;
    b->Layer = l = gsys_malloc(sizeof(layer), 0);
    if (b->Layer == NULL)
        _assert("b->Layer", BACKDROP_C_FILE, 409);
    memset(b->Layer, 0, sizeof(layer));
    b->Layer->map = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
    if (b->Layer->map == NULL)
        _assert("b->Layer->map", BACKDROP_C_FILE, 412);

    strcpy(mat_name, "P____");
    strcpy(tex_name, "Q_____");
    mat_name[1] = b->Letter + 'A';
    tex_name[1] = b->Letter + 'A';
    memset(&mat_desc, 0, sizeof(mat_desc));
    memset(&tex_info, 0, sizeof(tex_info));
    strcpy(mat_desc.name, mat_name);
    tex_info.name = tex_name;
    tex_info.width = b->TileWidth;
    tex_info.height = b->TileHeight;
    tex_info.level = 1;
    tex_info.format = b->Image->format | (alpha ? HAL_FORMAT_VALUE_ALPHA : 0);
    tex_info.data[8] = b->Image->data; /* the palette, where the format has one */
    tile_size = b->TileWidth * b->TileHeight * b->NibblesPerPixel / 2;
    tex_info.data[0] = gsys_malloc(tile_size, 0);
    if (tex_info.data[0] == NULL)
        _assert("tex_info.data[0]", BACKDROP_C_FILE, 432);

    pixels = b->Image->data + ((b->Image->format & HAL_FORMAT_ALPHA) ? 4 : 3) * num_colors;
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_GREY4
        || (b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_GREY8
        || (b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB16
        || (b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB32)
        pixels = b->Image->data;

    for (i = 0; i < b->NumTiles; i++) {
        sprintf(mat_desc.name + 2, "%03ld", i);
        sprintf(tex_info.name + 2, "%03ld", i);
        /* note: the tiles in a row are counted without a last partial one here, and with it in NumTiles */
        offset = i % (b->Image->width / b->TileWidth) * b->TileWidth;
        offset += i / (b->Image->width / b->TileWidth) * b->TileHeight * b->Image->width;
        offset *= b->NibblesPerPixel;
        offset /= 2;
        for (y = 0; y < b->TileHeight; y++) {
            tile = tex_info.data[0];
            gsys_memcpy(tile + y * b->TileWidth * b->NibblesPerPixel / 2,
                        pixels + (offset + y * b->Image->width * b->NibblesPerPixel / 2),
                        b->TileWidth * b->NibblesPerPixel / 2);
        }
        l->map[i] = hal_CreateMaterial(&mat_desc, &tex_info, true);
        b->MaterialIDs[i] = l->map[i];
        if (b->MaterialIDs[i] == HAL_MATERR)
            _assert("b->MaterialIDs[i] != HAL_MATERR", BACKDROP_C_FILE, 455);
    }
    gsys_free(tex_info.data[0]);

    l->width = b->Image->width / b->TileWidth;
    l->height = b->Image->height / b->TileHeight;
    l->scale_x = 1.0f;
    l->scale_y = 1.0f;
    l->r = 0xff;
    l->g = 0xff;
    l->b = 0xff;
    l->a = 0xff;
    gsys_free(b->Image);
    b->Image = NULL;
    return b;
}

/* Gives back the last material letter taken; reads nothing of b and frees nothing. */
void __cdecl backdrop_Release(backdrop *b)
{
    backdrop_next_letter--;
}

/* Returns the backdrop's layer. */
layer *__cdecl backdrop_GetLayer(backdrop *b)
{
    return b->Layer;
}

/* Moves the backdrop's layer to (x, y). */
void __cdecl backdrop_SetPos(backdrop *b, short x, short y)
{
    b->Layer->x = x;
    b->Layer->y = y;
}

/* Returns src with "alpha" after it, in the module's one buffer of 64 characters. */
char *__cdecl backdrop_GetAlphaName(char *src)
{
    char *suffix = "alpha";
    uint len;
    uint i;

    strcpy(backdrop_alpha_name, src);
    len = strlen(backdrop_alpha_name);
    for (i = 0; i < strlen(suffix) + 1; i++)
        backdrop_alpha_name[len + i] = suffix[i];
    return backdrop_alpha_name;
}

/* Creates a box of xsize x ysize pixels, multiples of 64 and of 16, whose layer repeats one white tile of
   64x16. The layer's color and alpha are left at 0. */
backdrop *__cdecl backdrop_CreateBox(short xsize, short ysize)
{
    hal_material_desc mat_desc = {
        .flags = HAL_MATERIAL_TEXTURED,
        .tex_id = 0,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .specular = 0.0f,
        .spec_exponent = 0,
        .name = "P____",
    };
    hal_tex_info tex_info = {
        .name = backdrop_box_tex_name,
        .width = 0,
        .height = 0,
        .level = 1,
        .alpha_shift = 0,
        .format = HAL_FORMAT_GREY4,
    };
    backdrop *b;
    layer *l;
    uint blocksize;
    uint i;

    if ((xsize & 63) != 0 || (ysize & 15) != 0)
        _assert("(xsize&63) == ZERO && (ysize&15)==ZERO", BACKDROP_C_FILE, 544);

    b = gsys_malloc(sizeof(backdrop), 0);
    if (b == NULL)
        _assert("b", BACKDROP_C_FILE, 548);
    memset(b, 0, sizeof(backdrop));
    b->TileWidth = 64;
    b->TileHeight = 16;
    b->NibblesPerPixel = 1;
    b->NumTiles = xsize / b->TileWidth;
    b->NumTiles *= ysize / b->TileHeight;
    b->MaterialIDs = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
    if (b->MaterialIDs == NULL)
        _assert("b->MaterialIDs", BACKDROP_C_FILE, 557);
    l = b->Layer = gsys_malloc(sizeof(layer), 0);
    if (l == NULL)
        _assert("l", BACKDROP_C_FILE, 559);
    memset(l, 0, sizeof(layer));
    l->map = gsys_malloc(b->NumTiles * sizeof(ushort), 0);
    if (l->map == NULL)
        _assert("l->map", BACKDROP_C_FILE, 562);

    blocksize = b->TileWidth * b->TileHeight * b->NibblesPerPixel / 2;
    if (blocksize > 4096)
        _assert("blocksize <= 4096", BACKDROP_C_FILE, 566);
    tex_info.width = b->TileWidth;
    tex_info.height = b->TileHeight;
    tex_info.level = 1;
    tex_info.alpha_shift = 0;
    tex_info.data[0] = gsys_malloc(blocksize, 0);
    if (tex_info.data[0] == NULL)
        _assert("tex_info.data[0]", BACKDROP_C_FILE, 573);
    memset(tex_info.data[0], 0xff, blocksize);
    tex_info.name[1] = backdrop_next_letter + 'A';
    mat_desc.name[1] = backdrop_next_letter + 'A';
    b->MaterialIDs[0] = hal_CreateMaterial(&mat_desc, &tex_info, true);
    l->map[0] = b->MaterialIDs[0];
    if (b->MaterialIDs[0] == HAL_MATERR)
        _assert("b->MaterialIDs[0] != HAL_MATERR", BACKDROP_C_FILE, 579);
    gsys_free(tex_info.data[0]);

    l->width = xsize / b->TileWidth;
    l->height = ysize / b->TileHeight;
    l->scale_x = l->scale_y = 1.0f;
    for (i = 1; i < b->NumTiles; i++) {
        l->map[i] = l->map[0];
        b->MaterialIDs[i] = HAL_MATERR;
    }
    b->Letter = backdrop_next_letter;
    backdrop_next_letter++;
    return b;
}

/* Creates TheLayer, the 64x16 box that backdrop_StartFade stretches over the view. */
void __cdecl backdrop_CreateTheLayer(void)
{
    TheLayer = backdrop_CreateBox(64, 16);
}

/* Starts a fade: stretches the layer of TheLayer, which has to exist, over the view and shows it in pool at
   priority 0. backdrop_UpdateFade then raises its alpha by speed * 30 a unit of its dt, from the value the
   layer has. Does nothing while a fade is running. */
void __cdecl backdrop_StartFade(layer_pool *pool, hal_view *view, float speed)
{
    layer *l;

    if (backdrop_fade == NULL) {
        backdrop_fade_frames = 0;
        backdrop_fade_rate = speed * 30.0f;
        if (TheLayer == NULL)
            _assert("TheLayer", BACKDROP_C_FILE, 620);
        backdrop_fade = TheLayer;
        l = backdrop_GetLayer(backdrop_fade);
        /* the original does not divide by the two scales */
        l->scale_x = view->width / 64.0f / hal_layer_scale_x;
        l->scale_y = view->height / 16.0f / hal_layer_scale_y;
        l->x = -(view->width / 2.0f) / hal_layer_scale_x;
        l->y = -(view->height / 2.0f) / hal_layer_scale_y;
        l->depth = -100.0f;
        l->flags |= 0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT;
        l->flags |= LAYER_POINT_SAMPLED;
        layer_util_AddLayer(pool, l, 0);
        layer_util_SetLayerVisible(pool, l, true);
    }
}

/* Says whether a fade is running: from backdrop_StartFade to backdrop_EndFade. */
bool __cdecl backdrop_IsFading(void)
{
    return backdrop_fade != NULL;
}

/* Advances the running fade by dt. Returns true from the eleventh call on that finds the alpha full, false
   before that and while nothing fades. Reads neither pool nor view. */
bool __cdecl backdrop_UpdateFade(layer_pool *pool, hal_view *view, float dt)
{
    float alpha;

    if (backdrop_fade != NULL) {
        alpha = backdrop_fade->Layer->a + backdrop_fade_rate * dt;
        if (alpha >= 255.0f) {
            backdrop_fade->Layer->a = 0xff;
            backdrop_fade_frames++;
            if (backdrop_fade_frames > 10)
                return true;
        } else {
            backdrop_fade->Layer->a = (uchar)alpha;
        }
    }
    return false;
}

/* Ends the running fade, if there is one: takes its layer out of pool and gives a material letter back.
   Does not read view. */
void __cdecl backdrop_EndFade(layer_pool *pool, hal_view *view)
{
    if (backdrop_fade != NULL) {
        layer_util_RemoveLayer(pool, backdrop_fade->Layer);
        backdrop_Release(backdrop_fade);
        backdrop_fade = NULL;
    }
}

/* Returns how much of the picture the fade still leaves, 1 to 0; 1 while nothing fades. Nothing calls it. */
float __cdecl backdrop_GetFadeRemaining(void)
{
    return backdrop_fade != NULL ? 1.0f - backdrop_fade->Layer->a / 255.0f : 1.0f;
}

/* Called at the start of a screen; empty in this build. */
void __cdecl backdrop_Init(int count)
{
}

/* Called at the end of a screen; empty in this build. */
void __cdecl backdrop_Exit(void)
{
}

/* Loads the JPEG 'backdrop/<name>' into b's tiles and returns the load's id for backdrop_GetFinishedLoad:
   always 0, since the load is over when it returns. */
byte __cdecl backdrop_StartReload(backdrop *b, char *name)
{
    backdrop_ReloadJpeg(b, name, game_thread_id);
    return 0;
}

/* Reports a finished load and stores its id: always true and id 0, since backdrop_StartReload has done the
   work by then. */
bool __cdecl backdrop_GetFinishedLoad(byte *id)
{
    *id = 0;
    return true;
}

/* Creates the two materials of the drop shadows, white textures whose alpha rises from 0 to max_alpha:
   ShadowLR_Mat from left to right, 64x8, and ShadowTD_Mat from the top down, 8x64. */
void __cdecl backdrop_CreateShadowMats(float max_alpha)
{
    hal_material_desc lr_mat = {
        .flags = HAL_MATERIAL_TEXTURED,
        .tex_id = 0,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .specular = 0.0f,
        .spec_exponent = 0,
        .name = "GRAD1",
    };
    hal_material_desc td_mat = {
        .flags = HAL_MATERIAL_TEXTURED,
        .tex_id = 0,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .specular = 0.0f,
        .spec_exponent = 0,
        .name = "GRAD2",
    };
    hal_tex_info lr_tex = {
        .name = "GRAD1A",
        .width = 64,
        .height = 8,
        .level = 1,
        .alpha_shift = 0,
        .format = HAL_FORMAT_ALPHA_MAP8 | HAL_FORMAT_GREY8,
    };
    hal_tex_info td_tex = {
        .name = "GRAD2A",
        .width = 8,
        .height = 64,
        .level = 1,
        .alpha_shift = 0,
        .format = HAL_FORMAT_ALPHA_MAP8 | HAL_FORMAT_GREY8,
    };
    BYTE white[512];
    BYTE lr_alpha[512];
    BYTE td_alpha[512];
    float alpha;
    uint along;
    uint across;

    for (along = 0; along < 64; along++) {
        for (across = 0; across < 8; across++) {
            white[along * 8 + across] = 0xff;
            alpha = math_utility_EaseInOut(along / 64.0f) * 1746.0f;
            if (alpha > max_alpha)
                alpha = max_alpha;
            td_alpha[along * 8 + across] = (BYTE)alpha;
            lr_alpha[across * 64 + along] = (BYTE)alpha;
        }
    }

    td_tex.data[0] = white;
    td_tex.data[1] = td_alpha;
    lr_tex.data[0] = white;
    lr_tex.data[1] = lr_alpha;
    ShadowLR_Mat = hal_CreateMaterial(&lr_mat, &lr_tex, true);
    if (ShadowLR_Mat == HAL_MATERR)
        _assert("ShadowLR_Mat != HAL_MATERR", BACKDROP_C_FILE, 869);
    ShadowTD_Mat = hal_CreateMaterial(&td_mat, &td_tex, true);
    if (ShadowTD_Mat == HAL_MATERR)
        _assert("ShadowTD_Mat != HAL_MATERR", BACKDROP_C_FILE, 871);
}

/* Creates the drop shadow of b's layer in b->Shadow, for the size of b->Image, which has to exist. */
void __cdecl backdrop_AddShadow(layer_pool *pool, backdrop *b, float size, uchar priority)
{
    layer *l;

    l = backdrop_GetLayer(b);
    backdrop_CreateShadow(pool, &b->Shadow, l, b->Image->width, b->Image->height, size, priority);
}

/* Creates the two layers of the drop shadow of l, which shows width x height pixels, and adds them to pool,
   hidden; info->ShadowLayers has to be NULL on entry. backdrop_UpdateShadowInfo places and shows them. */
void __cdecl backdrop_CreateShadow(layer_pool *pool, backdrop_shadow *info, layer *l, ushort width,
                                   ushort height, float size, uchar priority)
{
    layer *l1;
    layer *l2;

    if (info->ShadowLayers[0] != NULL)
        _assert("info->ShadowLayers[0] == NULL", BACKDROP_C_FILE, 896);
    if (info->ShadowLayers[1] != NULL)
        _assert("info->ShadowLayers[1] == NULL", BACKDROP_C_FILE, 897);
    info->ShadowLayers[0] = l1 = gsys_malloc(sizeof(layer), 0);
    info->ShadowLayers[1] = l2 = gsys_malloc(sizeof(layer), 0);
    if (l1 == NULL || l2 == NULL)
        _assert("l1 && l2", BACKDROP_C_FILE, 901);
    memset(l1, 0, sizeof(layer));
    memset(l2, 0, sizeof(layer));

    info->Size = size;
    info->Layer = l;
    info->Width = width;
    info->Height = height;
    l1->map = &ShadowLR_Mat;
    l2->map = &ShadowTD_Mat;
    l1->width = l1->height = l2->width = l2->height = 1;
    l1->flags = l2->flags = LAYER_POINT_SAMPLED | LAYER_COLORED | LAYER_TRANSLUCENT;
    layer_util_AddLayer(pool, l1, priority);
    layer_util_AddLayer(pool, l2, priority);
}

/* Updates the drop shadow that backdrop_AddShadow gave b, as backdrop_UpdateShadowInfo does. */
void __cdecl backdrop_UpdateShadow(layer_pool *vis_pool, layer_pool *pool, backdrop *b, float offset)
{
    backdrop_UpdateShadowInfo(vis_pool, pool, &b->Shadow, offset);
}

/* Places the two shadow layers along the bottom and the right edge of their layer, moved by offset both
   ways, with its scale and alpha. They are shown in pool where the alpha is not 0 and the layer itself is
   visible in vis_pool. */
void __cdecl backdrop_UpdateShadowInfo(layer_pool *vis_pool, layer_pool *pool, backdrop_shadow *info,
                                       float offset)
{
    layer *bottom = info->ShadowLayers[0];
    layer *right = info->ShadowLayers[1];
    layer *l = info->Layer;
    uchar visible;

    /* the bottom one's tile is 64x8, the right one's 8x64 */
    bottom->scale_x = (info->Width + info->Size) / 64.0f;
    bottom->scale_y = info->Size / 8.0f;
    right->scale_x = info->Size / 8.0f;
    /* note: the shadow's size counts 0 times here */
    right->scale_y = (info->Height + 0.0f * info->Size / 2.0f) / 64.0f;
    bottom->scale_x *= l->scale_x;
    right->scale_x *= l->scale_x;
    bottom->scale_y *= l->scale_y;
    right->scale_y *= l->scale_y;

    bottom->x = l->x + offset;
    bottom->y = l->y + offset + info->Height * l->scale_y;
    right->x = l->x + offset + info->Width * l->scale_x;
    right->y = l->y + offset;

    right->a = l->a;
    bottom->a = right->a;
    visible = bottom->a != 0 ? layer_util_IsLayerVisible(vis_pool, l) : false;
    layer_util_SetLayerVisible(pool, bottom, visible);
    layer_util_SetLayerVisible(pool, right, visible);
}
