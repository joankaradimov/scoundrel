#include "rs3d_decls.h"

/* jpeg.c: a decoder for baseline JPEG images, in color or grey, which backdrop.c reads its pictures with.
   jpeg_Open loads the whole file and reads its headers, and each call of jpeg_DecodeTile then gives the next
   tile of the image in the texture format the caller chose, scaled where the parameters ask for it; the rows
   of the image are decoded only as the tiles need them. The inverse DCT is done in floating point, as in the
   IJG library's jidctflt.c. */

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
#ifndef JPEG_ANY_SIZE
#define JPEG_ANY_SIZE 0x40 /* the image need not be a whole number of tiles */
#endif
#ifndef JPEG_SCALE_TO_REF
#define JPEG_SCALE_TO_REF 0x80 /* scale from the image's size to ref_width x ref_height */
#endif
#ifndef JPEG_SMOOTH_CHROMA
#define JPEG_SMOOTH_CHROMA 0x10
#endif

/* Creates a decoder for the JPEG resource name: copies the decode parameters, loads the whole
   resource and parses its markers up to the start of scan. Returns the decoder with *error 0, or
   NULL with the error code in *error. */
jpeg_decoder * __cdecl jpeg_Open(char *name, jpeg_dec_params *params, uchar *error, int thread_id)
{
    jpeg_decoder *d;
    uint size;
    int handle;
    uchar status;
    uchar marker;
    ushort length;
    uint i;
    bool done;

    /* note: no error path frees the decoder or its buffers. */
    d = gsys_malloc(sizeof(jpeg_decoder), 0);
    if (d == NULL)
        goto out_of_memory;
    memset(d, 0, sizeof(jpeg_decoder));

    status = jpeg_SetParams(d, params);
    if (status != 0)
        goto failed;

    size = gsys_GetResourceLength(game_resource_file, name);
    if (size == 0 || size == 0xffffffff)
        goto no_resource;
    d->data = gsys_malloc(size, (ushort)d->params.malloc_flags);
    if (d->data == NULL)
        goto out_of_memory;
    handle = gsys_LoadResource(thread_id, NULL, game_resource_file, name, 0);
    if (gsys_GetData(thread_id, NULL, handle, 0, size, d->data))
        goto read_failed;
    gsys_UnloadResource(thread_id, handle);

    jpeg_AllocBlocks(d);

    done = false;
    d->pos = d->data;
    do {
        if (*d->pos++ != 0xff)
            goto no_marker;
        while (*d->pos == 0xff)
            d->pos++;
        marker = *d->pos++;

        switch (marker) {
        case 0xd8:  /* SOI */
            status = jpeg_ReadAPP0(d);
            if (status != 0)
                goto failed;
            break;

        case 0xc1:  /* SOF1 to SOF15: only baseline is supported */
        case 0xc2:
        case 0xc3:
        case 0xc5:
        case 0xc6:
        case 0xc7:
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
        case 0xcd:
        case 0xce:
        case 0xcf:
            *error = 5;
            return NULL;

        case 0xc0:  /* SOF0 */
            status = jpeg_ReadSOF(d);
            if (status != 0)
                goto failed;
            break;

        case 0xdb:  /* DQT */
            status = jpeg_ReadDQT(d);
            if (status != 0)
                goto failed;
            break;

        case 0xc4:  /* DHT */
            status = jpeg_ReadDHT(d);
            if (status != 0)
                goto failed;
            break;

        case 0xda:  /* SOS */
            status = jpeg_ReadSOS(d);
            if (status != 0)
                goto failed;
            d->scan_start = d->pos;
            done = true;
            break;

        case 0xfe:  /* COM: skipped */
            length = d->pos[0] << 8 | d->pos[1];
            d->pos += 2;
            for (i = 0; i < (uint)(length - 2); i++)
                d->pos++;
            break;

        case 0xd0:  /* RST0 to RST7 */
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
            *error = 0xb;
            return NULL;

        case 0xdc:  /* DNL */
            *error = 0xb;
            return NULL;

        case 0xd9:  /* EOI */
            *error = 0xb;
            return NULL;

        default:
            *error = 0xb;
            return NULL;
        }
    } while (!done);

    *error = 0;
    return d;

out_of_memory:
    *error = 6;
    return NULL;
no_resource:
    *error = 1;
    return NULL;
read_failed:
    *error = 2;
    return NULL;
no_marker:
    *error = 3;
    return NULL;
failed:
    *error = status;
    return NULL;
}

/* Copies and checks the decode parameters, builds the range-limit and colour tables again and
   resets the decode state. Returns 0, 0x12 (bad adjustment or allocation flags) or 0x16 (bad
   format). */
uchar __cdecl jpeg_SetParams(jpeg_decoder *d, jpeg_dec_params *params)
{
    gsys_memcpy(&d->params, params, sizeof(jpeg_dec_params));

    if ((d->params.flags & 1) != 0 && (d->params.adjust[0] < -0x100 || d->params.adjust[0] > 0x100))
        return 0x12;
    if ((d->params.flags & 2) != 0 && (d->params.adjust[1] < -0x100 || d->params.adjust[1] > 0x100))
        return 0x12;
    if ((d->params.flags & 4) != 0 && (d->params.adjust[2] < -0x100 || d->params.adjust[2] > 0x100))
        return 0x12;
    if (d->params.malloc_flags != 0 && d->params.malloc_flags != 4)
        return 0x12;

    if (d->range_limit != NULL) {
        d->range_limit -= 0x100;
        gsys_free(d->range_limit);
    }
    if (d->ColorRangeLimitTab != NULL) {
        d->ColorRangeLimitTab -= 0x100;
        gsys_free(d->ColorRangeLimitTab);
    }
    jpeg_PrepareRangeLimitTab(d);

    if (d->Cr_r_tab != NULL)
        gsys_free(d->Cr_r_tab);
    if (d->Cb_b_tab != NULL)
        gsys_free(d->Cb_b_tab);
    if (d->Cr_g_tab != NULL)
        gsys_free(d->Cr_g_tab);
    if (d->Cb_g_tab != NULL)
        gsys_free(d->Cb_g_tab);
    jpeg_BuildColorTabs(d);

    if (d->params.format != HAL_FORMAT_RGB16 && d->params.format != HAL_FORMAT_RGB32
        && d->params.format != HAL_FORMAT_GREY4 && d->params.format != HAL_FORMAT_GREY8)
        return 0x16;

    d->pos = d->scan_start;
    d->bits_left = 0;
    d->plane_row = 0;
    d->rows_decoded = 0;
    d->mcu_row = 0;
    d->tile_x = 0;
    d->tile_y = 0;
    d->at_eoi = 0;
    return 0;
}

/* Frees a decoder and what it holds: the Huffman tables, the image planes, the coefficient blocks,
   the range-limit and colour tables and the file's data. */
void __cdecl jpeg_Close(jpeg_decoder *d)
{
    byte i;

    if (d != NULL) {
        for (i = 0; i < 4; i++) {
            if ((d->huff_mask & (1 << i)) != 0) {
                gsys_free(d->huff[i].huffsize);
                gsys_free(d->huff[i].huffcode);
            }
        }
        for (i = 0; i < 3; i++) {
            if (d->Components[i].Image != NULL)
                gsys_free(d->Components[i].Image);
        }
        if (d->blocks[0] != NULL)
            gsys_free(d->blocks[0]);
        /* note: ColorRangeLimitTab is not freed. */
        if (d->range_limit != NULL) {
            d->range_limit -= 0x100;
            gsys_free(d->range_limit);
        }
        if (d->Cr_r_tab != NULL)
            gsys_free(d->Cr_r_tab);
        if (d->Cb_b_tab != NULL)
            gsys_free(d->Cb_b_tab);
        if (d->Cr_g_tab != NULL)
            gsys_free(d->Cr_g_tab);
        if (d->Cb_g_tab != NULL)
            gsys_free(d->Cb_g_tab);
        if (d->data != NULL)
            gsys_free(d->data);
    }
    gsys_free(d);
}

/* Reads the JFIF APP0 segment that follows SOI. Returns 0, 3 (marker or identifier), 4 (version
   other than 1.01), 7 (it holds a thumbnail) or 8 (segment length). */
uchar __cdecl jpeg_ReadAPP0(jpeg_decoder *d)
{
    uchar marker[2] = { 0xff, 0xe0 };
    uchar ident[5] = { 'J', 'F', 'I', 'F', 0 };
    ushort length;
    ushort version;
    uchar thumb_w;
    uchar thumb_h;
    uint i;

    for (i = 0; i < 2; i++) {
        if (*d->pos++ != marker[i])
            return 3;
    }
    length = d->pos[0] << 8 | d->pos[1];
    d->pos += 2;
    for (i = 0; i < 5; i++) {
        if (*d->pos++ != ident[i])
            return 3;
    }
    version = d->pos[0] << 8 | d->pos[1];
    d->pos += 2;
    if (version != 0x101)
        return 4;
    for (i = 0; i < 5; i++)     /* the density's unit, x and y */
        d->pos++;
    thumb_w = *d->pos++;
    thumb_h = *d->pos++;
    if (thumb_w != 0 || thumb_h != 0)
        return 7;
    if (d->pos - d->data != length + 4)
        return 8;
    return 0;
}

/* Reads the frame header: the image size, the components with their sampling factors and
   quantisation tables, and from them the largest sampling factors and each component's size.
   Returns 0, 10 (precision other than 8 bits), 0x15 (the size is not a whole number of tiles, and
   the params do not have JPEG_ANY_SIZE), 0xc (component count) or 0x13 (component id). */
uchar __cdecl jpeg_ReadSOF(jpeg_decoder *d)
{
    uchar precision;
    uchar sampling;
    byte i;
    jpeg_dec_comp *comp;

    d->pos += 2;                /* the segment's length */
    precision = *d->pos++;
    if (precision != 8)
        return 10;
    d->height = d->pos[0] << 8 | d->pos[1];
    d->pos += 2;
    d->width = d->pos[0] << 8 | d->pos[1];
    d->pos += 2;
    if ((d->params.flags & JPEG_ANY_SIZE) == 0 &&
        (d->width % d->params.tile_width != 0 || d->height % d->params.tile_height != 0))
        return 0x15;

    d->num_components = *d->pos++;
    if (d->num_components != 3 && d->num_components != 1)
        return 0xc;
    for (i = 0; i < d->num_components; i++) {
        d->Components[i].id = *d->pos++;
        if (d->Components[i].id != i + 1)
            return 0x13;
        sampling = *d->pos++;
        d->Components[i].h_samp = sampling >> 4;
        d->Components[i].v_samp = sampling & 0xf;
        d->Components[i].quant_tbl = *d->pos++;
    }

    d->max_h_samp = 1;
    d->max_v_samp = 1;
    for (i = 0; i < d->num_components; i++) {
        comp = &d->Components[i];
        d->max_h_samp = d->max_h_samp > comp->h_samp ? d->max_h_samp : comp->h_samp;
        d->max_v_samp = d->max_v_samp > comp->v_samp ? d->max_v_samp : comp->v_samp;
    }

    /* the image height over the count of MCU rows, both rounded up */
    d->mcu_row_height = (d->height + (d->height + d->max_v_samp * 8 - 1) / (d->max_v_samp * 8) - 1) /
                        ((d->height + d->max_v_samp * 8 - 1) / (d->max_v_samp * 8));

    for (i = 0; i < d->num_components; i++) {
        comp = &d->Components[i];
        comp->width = (d->width * comp->h_samp + d->max_h_samp - 1) / d->max_h_samp;
        comp->height = (d->height * comp->v_samp + d->max_v_samp - 1) / d->max_v_samp;
    }
    return 0;
}

/* Reads the quantisation tables of a DQT segment, each scaled for the inverse DCT. Returns 0, or 9
   for a table index above 3. */
uchar __cdecl jpeg_ReadDQT(jpeg_decoder *d)
{
    float raw_quant[64];
    ushort length;
    ushort table;
    ushort i;
    ushort row;
    ushort col;

    length = d->pos[0] << 8 | d->pos[1];
    d->pos += 2;
    length -= 2;
    do {
        table = *d->pos++;
        if (table >= 4)
            return 9;
        for (i = 0; i < 64; i++) {
            raw_quant[jpeg_zigzag[i]] = *d->pos;
            d->pos++;
        }
        d->quant_mask |= 1 << table;
        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                d->quant[table][i] = (float)(raw_quant[i] * jpeg_idct_scale[row] * jpeg_idct_scale[col]);
                i++;
            }
        }
        length -= 1 + 64;
    } while (length != 0);
    return 0;
}

/* Reads the Huffman tables of a DHT segment into d->huff[class + id * 2] and builds each one's
   decode table. Returns 0, 0xd (bad class or id), or the error of the table that failed. */
uchar __cdecl jpeg_ReadDHT(jpeg_decoder *d)
{
    ushort length;
    uchar class_id;
    uchar tbl_id;
    uchar tbl_class;
    uchar tbl;
    uchar *bits;
    ushort num_values;
    uchar status;
    byte i;

    length = d->pos[0] << 8 | d->pos[1];
    d->pos += 2;
    length -= 2;
    do {
        class_id = *d->pos++;
        tbl_id = class_id & 0xf;
        tbl_class = class_id >> 4;
        bits = d->pos;
        if (tbl_class > 1 || tbl_id >= 2)
            return 0xd;
        tbl = tbl_class + tbl_id * 2;

        num_values = 0;
        for (i = 0; i < 16; i++) {
            num_values += *d->pos;
            d->pos++;
        }
        d->huff[tbl].bits = bits;
        d->huff[tbl].huffval = d->pos;
        d->huff[tbl].num_values = num_values;
        /* note: with 256 values or more this loop never ends, since i is a byte. */
        for (i = 0; i < num_values; i++)
            d->pos++;

        status = jpeg_BuildHuffSizes(d, tbl, bits);
        if (status != 0)
            return status;
        status = jpeg_BuildHuffCodes(d, tbl);
        if (status != 0)
            return status;
        /* note: the check of the DC symbols this returns is dropped. */
        jpeg_BuildHuffDecodeTab(d, tbl);
        d->huff_mask |= 1 << tbl;
        length -= num_values + 1 + 16;
    } while (length != 0);
    return 0;
}

/* Reads the start-of-scan header: the components' Huffman tables and the spectral selection, and
   allocates each component's image plane. Returns 0, 0xc (component count), 0xe (component id, or
   not a sequential scan), 0xf (a table that was not defined), or the error of
   jpeg_PrepareMcuTable. */
uchar __cdecl jpeg_ReadSOS(jpeg_decoder *d)
{
    uchar num_comps;
    uchar comp_id;
    uchar tables;
    uchar spectral_start;
    uchar spectral_end;
    uchar approx;
    uchar status;
    ushort plane_width;
    ushort plane_height;
    byte i;

    d->pos += 2;                /* the segment's length */
    num_comps = *d->pos++;
    if (num_comps != d->num_components)
        return 0xc;
    for (i = 0; i < num_comps; i++) {
        comp_id = *d->pos++;
        if (comp_id != i + 1)
            return 0xe;
        tables = *d->pos++;
        d->Components[i].dc_tbl = tables >> 4;
        d->Components[i].ac_tbl = tables & 0xf;
        /* note: huff_mask is indexed by class + id * 2; these two bits are the right ones only for
           table 0. */
        if ((d->huff_mask & (1 << (tables >> 4))) == 0)
            return 0xf;
        if ((d->huff_mask & (1 << ((tables & 0xf) + 1))) == 0)
            return 0xf;

        d->src_tile_width = d->params.tile_width;
        d->src_tile_height = d->params.tile_height;
        if ((d->params.flags & JPEG_SCALE_TO_REF) != 0) {
            d->src_tile_width = d->width * d->params.tile_width / d->params.ref_width;
            d->src_tile_height = d->height * d->params.tile_height / d->params.ref_height;
        }

        plane_width = (ushort)d->Components[i].width;
        plane_height = (d->src_tile_height + d->mcu_row_height - 1) / d->mcu_row_height;
        plane_height += d->src_tile_height % d->mcu_row_height != 0;
        plane_height *= d->mcu_row_height;
        plane_height >>= d->max_v_samp - d->Components[i].v_samp;
        d->Components[i].Image = gsys_malloc(plane_width * plane_height, (ushort)d->params.malloc_flags);
        if (d->Components[i].Image == NULL)
            _assert("d->Components[i].Image", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\jpeg.c", 791);
    }

    spectral_start = *d->pos++;
    spectral_end = *d->pos++;
    approx = *d->pos++;
    if (spectral_start != 0 || spectral_end != 63 || approx != 0)
        return 0xe;
    status = jpeg_PrepareMcuTable(d);
    if (status != 0)
        return status;
    return 0;
}

/* Allocates the 16 coefficient blocks of an MCU in one buffer. */
void __cdecl jpeg_AllocBlocks(jpeg_decoder *d)
{
    short *buffer;
    byte i;

    buffer = gsys_malloc(16 * 64 * sizeof(short), (ushort)d->params.malloc_flags);
    if (buffer == NULL)
        _assert("buffer", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\jpeg.c", 1057);
    for (i = 0; i < 16; i++)
        d->blocks[i] = &buffer[i * 64];
}

/* Builds the table that limits a sample to 0..255 (as IJG's prepare_range_limit_table) and a copy
   of it shifted right by 3 for 5-bit colour; both pointers stand 0x100 into their tables. */
void __cdecl jpeg_PrepareRangeLimitTab(jpeg_decoder *d)
{
    int size = 5 * 256 + 128;
    uchar *table;
    uchar *table_start;
    int i;

    table = gsys_malloc(size, (ushort)d->params.malloc_flags);
    table_start = table;
    if (table == NULL)
        _assert("table", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\jpeg.c", 1075);
    memset(table, 0, size);
    table += 256;
    d->range_limit = table;
    for (i = 0; i <= 255; i++)
        d->range_limit[i] = (uchar)i;
    table += 128;
    for (i = 128; i < 2 * 256; i++)
        table[i] = 0xff;
    gsys_memcpy(table + 4 * 256 - 128, d->range_limit, 128);

    d->ColorRangeLimitTab = gsys_malloc(size, (ushort)d->params.malloc_flags);
    if (d->ColorRangeLimitTab == NULL)
        _assert("d->ColorRangeLimitTab", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\jpeg.c", 1090);
    gsys_memcpy(d->ColorRangeLimitTab, table_start, size);
    for (i = 0; i < size; i++)
        d->ColorRangeLimitTab[i] >>= 3;
    d->ColorRangeLimitTab += 256;
}

/* Works out the scan's MCU geometry: the MCU columns and rows, each component's blocks per MCU and
   in the image, and which component each block of an MCU belongs to. Returns 0, or 0x11 when an MCU
   would hold more than 16 blocks. */
uchar __cdecl jpeg_PrepareMcuTable(jpeg_decoder *d)
{
    uint i;
    int blocks;

    d->mcu_cols = (d->width + d->max_h_samp * 8 - 1) / (d->max_h_samp * 8);
    d->mcu_rows = (d->height + d->max_v_samp * 8 - 1) / (d->max_v_samp * 8);
    d->mcu_num_blocks = 0;
    for (i = 0; i < d->num_components; i++) {
        d->Components[i].block_cols =
            (d->width * d->Components[i].h_samp + d->max_h_samp * 8 - 1) / (d->max_h_samp * 8);
        d->Components[i].block_rows =
            (d->height * d->Components[i].v_samp + d->max_v_samp * 8 - 1) / (d->max_v_samp * 8);
        d->Components[i].mcu_h = d->Components[i].h_samp;
        d->Components[i].mcu_v = d->Components[i].v_samp;
        d->Components[i].mcu_blocks = d->Components[i].mcu_h * d->Components[i].mcu_v;
        d->Components[i].mcu_width = d->Components[i].mcu_h * 8;
        blocks = d->Components[i].mcu_blocks;
        if (d->mcu_num_blocks + blocks > 16)
            return 0x11;
        while (blocks > 0) {
            d->mcu_block_comp[d->mcu_num_blocks] = (byte)i;
            d->mcu_num_blocks++;
            blocks--;
        }
        d->Components[i].dc_pred = 0;
    }
    return 0;
}

/* Expands the 16 code-length counts of Huffman table tbl into its 0-terminated list of code
   lengths. Returns 0, 6 (out of memory) or 0x10 (more than 256 codes). */
uchar __cdecl jpeg_BuildHuffSizes(jpeg_decoder *d, uchar tbl, uchar *bits)
{
    int k;
    int code_len;
    uint count;

    k = 0;
    for (code_len = 1; code_len <= 16; code_len++) {
        count = bits[code_len - 1];
        if (k + bits[code_len - 1] > 256)
            return 0x10;
        while (count != 0) {
            k++;
            count--;
        }
    }

    d->huff[tbl].huffsize = gsys_malloc(k + 1, (ushort)d->params.malloc_flags);
    if (d->huff[tbl].huffsize == NULL)
        return 6;
    k = 0;
    for (code_len = 1; code_len <= 16; code_len++) {
        count = bits[code_len - 1];
        while (count != 0) {
            d->huff[tbl].huffsize[k] = (char)code_len;
            k++;
            count--;
        }
    }
    d->huff[tbl].huffsize[k] = 0;
    d->huff[tbl].lastk = k;
    return 0;
}

/* Generates the Huffman codes of table tbl from its code lengths, after a first pass that counts
   and checks them. Returns 0, 6 (out of memory) or 0x10 (the lengths give no valid code). */
uchar __cdecl jpeg_BuildHuffCodes(jpeg_decoder *d, uchar tbl)
{
    int k;
    int code;
    int code_len;

    k = 0;
    code = 0;
    code_len = d->huff[tbl].huffsize[0];
    while (d->huff[tbl].huffsize[k] != 0) {
        while (d->huff[tbl].huffsize[k] == code_len) {
            code++;
            k++;
        }
        if (code >= 1 << code_len)
            return 0x10;
        code <<= 1;
        code_len++;
    }

    d->huff[tbl].huffcode = gsys_malloc(k * sizeof(int), (ushort)d->params.malloc_flags);
    if (d->huff[tbl].huffcode == NULL)
        return 6;
    k = 0;
    code = 0;
    code_len = d->huff[tbl].huffsize[0];
    while (d->huff[tbl].huffsize[k] != 0) {
        while (d->huff[tbl].huffsize[k] == code_len) {
            d->huff[tbl].huffcode[k] = code;
            code++;
            k++;
        }
        code <<= 1;
        code_len++;
    }
    return 0;
}

/* Builds the decode table of Huffman table tbl: for each code length the largest code and the offset
   from a code to its symbol. Returns 0, or 0x10 when a DC table has a symbol above 15. */
uchar __cdecl jpeg_BuildHuffDecodeTab(jpeg_decoder *d, uchar tbl)
{
    jpeg_dec_huff *huff;
    int code_index;
    int len;
    uint i;

    code_index = 0;
    huff = &d->huff[tbl];
    for (len = 1; len <= 16; len++) {
        if (huff->bits[len - 1] != 0) {
            huff->valoffset[len] = code_index - huff->huffcode[code_index];
            code_index += huff->bits[len - 1];
            huff->maxcode[len] = huff->huffcode[code_index - 1];
        } else {
            huff->maxcode[len] = -1;
            huff->valoffset[len] = -1;
        }
    }
    huff->maxcode[17] = 0xfffff;

    if ((tbl & 1) == 0) {
        /* note: <= reads one symbol past the table's last. */
        for (i = 0; i <= (uint)huff->lastk; i++) {
            if (huff->huffval[i] > 15)
                return 0x10;
        }
    }
    return 0;
}

/* Allocates and fills the four tables that turn Cb and Cr into red, green and blue, with the standard
   coefficients or the caller's (params flag 0x20): what Cr adds to red and Cb to blue as whole
   numbers, the two parts of green in 16.16 fixed point, to be added and then shifted down. */
void __cdecl jpeg_BuildColorTabs(jpeg_decoder *d)
{
    float coef[4];
    int i;
    int x;

    if ((d->params.flags & 0x20) != 0) {
        for (i = 0; i < 4; i++)
            coef[i] = d->params.cc_coef[i];
    } else {
        coef[0] = 1.402f;
        coef[1] = 1.772f;
        coef[2] = 0.71414f;
        coef[3] = 0.34414f;
    }

    /* note: none of the four allocations is checked. */
    d->Cr_r_tab = gsys_malloc(256 * sizeof(int), (ushort)d->params.malloc_flags);
    d->Cb_b_tab = gsys_malloc(256 * sizeof(int), (ushort)d->params.malloc_flags);
    d->Cr_g_tab = gsys_malloc(256 * sizeof(int), (ushort)d->params.malloc_flags);
    d->Cb_g_tab = gsys_malloc(256 * sizeof(int), (ushort)d->params.malloc_flags);
    for (i = 0, x = -128; i <= 255; i++, x++) {
        d->Cr_r_tab[i] = ((int)(coef[0] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        d->Cb_b_tab[i] = ((int)(coef[1] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        d->Cr_g_tab[i] = -(int)(coef[2] * 65536.0f + 0.5f) * x;
        d->Cb_g_tab[i] = -(int)(coef[3] * 65536.0f + 0.5f) * x + 0x8000;
    }
}

/* The next bit of the entropy-coded data, from the bit buffer while it holds one. */
#define NEXT_BIT(d) \
    ((d)->bits_left == 0 ? jpeg_GetBit(d) : ((d)->bits_left--, (d)->bit_buf <<= 1, ((d)->bit_buf >> 8) & 1))

/* One output sample of the inverse DCT: rounded, scaled down by 8 and range-limited. */
#define IDCT_SAMPLE(value) range_limit[(((int)(value) + 4) >> 3) & 0x3ff]

/* Writes the image's next tile into dst, params.tile_width by params.tile_height pixels in
   params.format, decoding more MCU rows first when it needs them. The tiles come from left to right,
   then row by row. The caller has to count them: the function returns false only where tile_x is the
   image's width as it is called, and it never leaves it so, so it returns true after the last tile
   too. */
bool __cdecl jpeg_DecodeTile(jpeg_decoder *d, uchar *dst)
{
    uchar *r_limit;
    uchar *g_limit;
    uchar *b_limit;
    int out_pos;
    int y_stride;
    int c_stride;
    int c_index;
    byte h_shift;
    byte v_shift;
    short keep_rows;
    short comp;
    short dx;
    short dy;
    ushort row;
    ushort col;
    ushort src_row;
    ushort src_col;
    ushort y;
    ushort cb;
    ushort cr;
    uchar r;
    uchar g;
    uchar b;

    if (d->tile_x == d->width && d->tile_y == d->height) {
        return false;
    }

    if (d->rows_decoded < d->tile_y + d->src_tile_height) {
        /* Keep the rows already decoded and not yet written: they move to the top of the planes. */
        /* note: the offset counts rows of the image for every component, so of a plane with fewer
           rows (v_samp below max_v_samp) it copies the wrong ones */
        keep_rows = d->rows_decoded - d->tile_y;
        if (keep_rows > 0) {
            for (comp = 0; comp < d->num_components; comp++) {
                gsys_memcpy(d->Components[comp].Image,
                            d->Components[comp].Image + d->Components[comp].width * d->src_tile_height,
                            keep_rows * d->Components[comp].width);
            }
            d->plane_row = keep_rows;
        } else {
            d->plane_row = 0;
        }
        while (d->rows_decoded < d->tile_y + d->src_tile_height) {
            jpeg_DecodeMcuRow(d);
            d->rows_decoded += d->mcu_row_height;
        }
    }

    r_limit = g_limit = b_limit = NULL;
    if (d->params.format == HAL_FORMAT_RGB16) {
        r_limit = (d->params.flags & 1) ? d->ColorRangeLimitTab + d->params.adjust[0] : d->ColorRangeLimitTab;
        g_limit = (d->params.flags & 2) ? d->ColorRangeLimitTab + d->params.adjust[1] : d->ColorRangeLimitTab;
        b_limit = (d->params.flags & 4) ? d->ColorRangeLimitTab + d->params.adjust[2] : d->ColorRangeLimitTab;
    } else if (d->params.format == HAL_FORMAT_RGB32) {
        r_limit = (d->params.flags & 1) ? d->range_limit + d->params.adjust[0] : d->range_limit;
        g_limit = (d->params.flags & 2) ? d->range_limit + d->params.adjust[1] : d->range_limit;
        b_limit = (d->params.flags & 4) ? d->range_limit + d->params.adjust[2] : d->range_limit;
    }

    out_pos = 0;
    y_stride = d->Components[0].width;
    if (d->params.format == HAL_FORMAT_GREY8 || d->params.format == HAL_FORMAT_GREY4) {
        if (d->params.format == HAL_FORMAT_GREY4) {
            /* 4-bit grey, the even column in the low half of the byte */
            for (row = 0; row < d->params.tile_height; row++) {
                for (col = d->tile_x; col < d->tile_x + d->params.tile_width; col++) {
                    y = d->Components[0].Image[col + row * y_stride];
                    if (col & 1) {
                        dst[out_pos] |= y & 0xf0;
                        out_pos++;
                    } else {
                        dst[out_pos] = (uchar)(y >> 4);
                    }
                }
            }
        } else {
            /* 8-bit grey */
            for (row = 0; row < d->params.tile_height; row++) {
                for (col = d->tile_x; col < d->tile_x + d->params.tile_width; col++) {
                    dst[out_pos] = d->Components[0].Image[col + row * y_stride];
                    out_pos++;
                }
            }
        }
    } else {
        c_stride = d->Components[1].width;
        h_shift = d->max_h_samp - d->Components[1].h_samp;
        v_shift = d->max_v_samp - d->Components[1].v_samp;
        if (d->params.format == HAL_FORMAT_RGB16 && (d->params.flags & 8)) {
            /* 15-bit colour, the nearest chroma sample */
            if (d->params.flags & JPEG_SCALE_TO_REF) {
                for (row = 0; row < d->params.tile_height; row++) {
                    for (col = 0; col < d->params.tile_width; col++) {
                        src_col = col * d->width / d->params.ref_width + d->tile_x;
                        src_row = row * d->height / d->params.ref_height;
                        y = d->Components[0].Image[src_col + src_row * y_stride];
                        cb = d->Components[1].Image[(src_col >> h_shift) + (src_row >> v_shift) * c_stride];
                        cr = d->Components[2].Image[(src_col >> h_shift) + (src_row >> v_shift) * c_stride];
                        r = r_limit[y + d->Cr_r_tab[cr]];
                        g = g_limit[y + ((d->Cb_g_tab[cb] + d->Cr_g_tab[cr]) >> 16)];
                        b = b_limit[y + d->Cb_b_tab[cb]];
                        ((ushort *)dst)[out_pos] = b | (g << 5) | (r << 10);
                        out_pos++;
                    }
                }
            } else {
                for (row = 0; row < d->params.tile_height; row++) {
                    for (col = d->tile_x; col < d->tile_x + d->params.tile_width; col++) {
                        y = d->Components[0].Image[col + row * y_stride];
                        cb = d->Components[1].Image[(col >> h_shift) + (row >> v_shift) * c_stride];
                        cr = d->Components[2].Image[(col >> h_shift) + (row >> v_shift) * c_stride];
                        r = r_limit[y + d->Cr_r_tab[cr]];
                        g = g_limit[y + ((d->Cb_g_tab[cb] + d->Cr_g_tab[cr]) >> 16)];
                        b = b_limit[y + d->Cb_b_tab[cb]];
                        ((ushort *)dst)[out_pos] = b | (g << 5) | (r << 10);
                        out_pos++;
                    }
                }
            }
        } else if (d->params.format == HAL_FORMAT_RGB16 && (d->params.flags & JPEG_SMOOTH_CHROMA)) {
            /* 15-bit colour, chroma mixed 10:3:3 with the sample beside it and the one diagonal to
               it, on the sides that the parity of the column and of the row choose */
            if (d->params.flags & JPEG_SCALE_TO_REF) {
                for (row = 0; row < d->params.tile_height; row++) {
                    dy = (row == 0 || row == d->params.tile_height - 1) ? 0 : (row & 1) ? 1 : -1;
                    for (col = 0; col < d->params.tile_width; col++) {
                        src_col = col * d->width / d->params.ref_width + d->tile_x;
                        src_row = row * d->height / d->params.ref_height;
                        y = d->Components[0].Image[src_col + src_row * y_stride];
                        c_index = (src_col >> h_shift) + (src_row >> v_shift) * c_stride;
                        dx = (src_col == 0 || src_col == d->params.tile_width - 1) ? 0 : (src_col & 1) ? 1 : -1;
                        cb = d->Components[1].Image[c_index] * 10;
                        cr = d->Components[2].Image[c_index] * 10;
                        c_index += dx;
                        cb += d->Components[1].Image[c_index] * 3;
                        cr += d->Components[2].Image[c_index] * 3;
                        c_index += dy * c_stride;
                        cb += d->Components[1].Image[c_index] * 3;
                        cb >>= 4;
                        cr += d->Components[2].Image[c_index] * 3;
                        cr >>= 4;
                        r = r_limit[y + d->Cr_r_tab[cr]];
                        g = g_limit[y + ((d->Cb_g_tab[cb] + d->Cr_g_tab[cr]) >> 16)];
                        b = b_limit[y + d->Cb_b_tab[cb]];
                        ((ushort *)dst)[out_pos] = b | (g << 5) | (r << 10);
                        out_pos++;
                    }
                }
            } else {
                for (row = 0; row < d->params.tile_height; row++) {
                    dy = (row == 0 || row == d->params.tile_height - 1) ? 0 : (row & 1) ? 1 : -1;
                    for (col = d->tile_x; col < d->tile_x + d->params.tile_width; col++) {
                        y = d->Components[0].Image[col + row * y_stride];
                        c_index = (col >> h_shift) + (row >> v_shift) * c_stride;
                        dx = (col == 0 || col == d->params.tile_width - 1) ? 0 : (col & 1) ? 1 : -1;
                        cb = d->Components[1].Image[c_index] * 10;
                        cr = d->Components[2].Image[c_index] * 10;
                        c_index += dx;
                        cb += d->Components[1].Image[c_index] * 3;
                        cr += d->Components[2].Image[c_index] * 3;
                        c_index += dy * c_stride;
                        cb += d->Components[1].Image[c_index] * 3;
                        cb >>= 4;
                        cr += d->Components[2].Image[c_index] * 3;
                        cr >>= 4;
                        r = r_limit[y + d->Cr_r_tab[cr]];
                        g = g_limit[y + ((d->Cb_g_tab[cb] + d->Cr_g_tab[cr]) >> 16)];
                        b = b_limit[y + d->Cb_b_tab[cb]];
                        ((ushort *)dst)[out_pos] = b | (g << 5) | (r << 10);
                        out_pos++;
                    }
                }
            }
        } else {
            /* 24-bit colour; HAL_FORMAT_RGB16 with neither chroma flag comes here too */
            for (row = 0; row < d->params.tile_height; row++) {
                dy = (row == 0 || row == d->params.tile_height - 1) ? 0 : (row & 1) ? 1 : -1;
                for (col = d->tile_x; col < d->tile_x + d->params.tile_width; col++) {
                    y = d->Components[0].Image[col + row * y_stride];
                    if ((d->params.flags & 0x18) == 8) {
                        cb = d->Components[1].Image[(col >> h_shift) + (row >> v_shift) * c_stride];
                        cr = d->Components[2].Image[(col >> h_shift) + (row >> v_shift) * c_stride];
                    } else {
                        c_index = (col >> h_shift) + (row >> v_shift) * c_stride;
                        dx = (col == 0 || col == d->params.tile_width - 1) ? 0 : (col & 1) ? 1 : -1;
                        cb = d->Components[1].Image[c_index] * 10;
                        cr = d->Components[2].Image[c_index] * 10;
                        c_index += dx;
                        cb += d->Components[1].Image[c_index] * 3;
                        cr += d->Components[2].Image[c_index] * 3;
                        c_index += dy * c_stride;
                        cb += d->Components[1].Image[c_index] * 3;
                        cb >>= 4;
                        cr += d->Components[2].Image[c_index] * 3;
                        cr >>= 4;
                    }
                    dst[out_pos] = r_limit[y + d->Cr_r_tab[cr]];
                    out_pos++;
                    dst[out_pos] = g_limit[y + ((d->Cb_g_tab[cb] + d->Cr_g_tab[cr]) >> 16)];
                    out_pos++;
                    dst[out_pos] = b_limit[y + d->Cb_b_tab[cb]];
                    out_pos++;
                }
            }
        }
    }

    /* note: only an exact hit on the image's width starts the next row of tiles */
    d->tile_x += d->src_tile_width;
    if (d->tile_x == d->width) {
        d->tile_x = 0;
        d->tile_y += d->src_tile_height;
    }
    return true;
}

/* Decodes one row of MCUs into the component planes and advances the MCU row counter. Returns true
   once the last MCU row has been decoded. */
bool __cdecl jpeg_DecodeMcuRow(jpeg_decoder *d)
{
    jpeg_dec_comp *component;
    byte mcu;
    byte scan_block;
    byte block_base;
    byte comp;
    byte block_row;
    byte block_col;
    int x;
    int y;

    for (mcu = 0; mcu < d->mcu_cols; mcu++) {
        for (scan_block = 0; scan_block < d->mcu_num_blocks; scan_block++) {
            jpeg_DecodeBlock(d, d->mcu_block_comp[scan_block], d->blocks[scan_block]);
        }
        block_base = 0;
        for (comp = 0; comp < d->num_components; comp++) {
            component = &d->Components[comp];
            y = d->plane_row >> (d->max_v_samp - component->v_samp);
            for (block_row = 0; block_row < component->mcu_v; block_row++) {
                x = mcu * component->mcu_width;
                for (block_col = 0; block_col < component->mcu_h; block_col++) {
                    jpeg_InverseDCT(d, comp, d->blocks[block_base + block_col], x, y);
                    x += 8;
                }
                y += 8;
                block_base += component->mcu_h;
            }
        }
    }
    d->mcu_row++;
    d->plane_row += d->mcu_row_height;
    return d->mcu_row >= d->mcu_rows;
}

/* Dequantises one 8x8 coefficient block and runs the float inverse DCT over it (Arai, Agui and
   Nakajima's, as the IJG library's jidctflt.c writes it), columns then rows, into the component's
   image plane at (x, y). */
void __cdecl jpeg_InverseDCT(jpeg_decoder *d, byte comp, short *block, int x, int y)
{
    float tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    float tmp10, tmp11, tmp12, tmp13;
    float z5, z10, z11, z12, z13;
    float dc;
    float workspace[64];
    float *quant;
    float *ws;
    uchar *range_limit;
    uchar *out;
    int out_offset;
    uint i;

    quant = d->quant[d->Components[comp].quant_tbl];
    ws = workspace;
    range_limit = d->range_limit + 128;

    /* Pass 1: columns from the block into the workspace. */
    for (i = 8; i > 0; i--) {
        if (block[8 * 1] == 0 && block[8 * 2] == 0 && block[8 * 3] == 0 && block[8 * 4] == 0 &&
            block[8 * 5] == 0 && block[8 * 6] == 0 && block[8 * 7] == 0) {
            dc = block[8 * 0] * quant[8 * 0];
            ws[8 * 7] = dc;
            ws[8 * 6] = dc;
            ws[8 * 5] = dc;
            ws[8 * 4] = dc;
            ws[8 * 3] = dc;
            ws[8 * 2] = dc;
            ws[8 * 1] = dc;
            ws[8 * 0] = dc;
            block++;
            quant++;
            ws++;
            continue;
        }

        /* even part */
        tmp0 = block[8 * 0] * quant[8 * 0];
        tmp1 = block[8 * 2] * quant[8 * 2];
        tmp2 = block[8 * 4] * quant[8 * 4];
        tmp3 = block[8 * 6] * quant[8 * 6];
        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;
        tmp13 = tmp1 + tmp3;
        tmp12 = (tmp1 - tmp3) * 1.4142135f - tmp13;
        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        /* odd part */
        tmp4 = block[8 * 1] * quant[8 * 1];
        tmp5 = block[8 * 3] * quant[8 * 3];
        tmp6 = block[8 * 5] * quant[8 * 5];
        tmp7 = block[8 * 7] * quant[8 * 7];
        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;
        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.4142135f;
        z5 = (z10 + z12) * 1.847759f;
        tmp10 = 1.0823922f * z12 - z5;
        tmp12 = -2.613126f * z10 + z5;
        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        ws[8 * 0] = tmp0 + tmp7;
        ws[8 * 7] = tmp0 - tmp7;
        ws[8 * 1] = tmp1 + tmp6;
        ws[8 * 6] = tmp1 - tmp6;
        ws[8 * 2] = tmp2 + tmp5;
        ws[8 * 5] = tmp2 - tmp5;
        ws[8 * 4] = tmp3 + tmp4;
        ws[8 * 3] = tmp3 - tmp4;
        block++;
        quant++;
        ws++;
    }

    /* Pass 2: rows from the workspace into the image. */
    ws = workspace;
    for (i = 0; i < 8; i++) {
        out_offset = x + (y + i) * d->Components[comp].width;
        out = d->Components[comp].Image + out_offset;

        /* even part */
        tmp10 = ws[0] + ws[4];
        tmp11 = ws[0] - ws[4];
        tmp13 = ws[2] + ws[6];
        tmp12 = (ws[2] - ws[6]) * 1.4142135f - tmp13;
        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        /* odd part */
        z13 = ws[5] + ws[3];
        z10 = ws[5] - ws[3];
        z11 = ws[1] + ws[7];
        z12 = ws[1] - ws[7];
        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.4142135f;
        z5 = (z10 + z12) * 1.847759f;
        tmp10 = 1.0823922f * z12 - z5;
        tmp12 = -2.613126f * z10 + z5;
        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        out[0] = IDCT_SAMPLE(tmp0 + tmp7);
        out[7] = IDCT_SAMPLE(tmp0 - tmp7);
        out[1] = IDCT_SAMPLE(tmp1 + tmp6);
        out[6] = IDCT_SAMPLE(tmp1 - tmp6);
        out[2] = IDCT_SAMPLE(tmp2 + tmp5);
        out[5] = IDCT_SAMPLE(tmp2 - tmp5);
        out[4] = IDCT_SAMPLE(tmp3 + tmp4);
        out[3] = IDCT_SAMPLE(tmp3 - tmp4);
        ws += 8;
    }
}

/* Decodes one 8x8 block of a component: the DC difference against the component's running
   prediction, then the AC coefficients as run and size pairs, placed through the zigzag table. */
void __cdecl jpeg_DecodeBlock(jpeg_decoder *d, byte comp, short *block)
{
    uchar dc_tbl;
    uchar ac_tbl;
    int size;
    int value;
    int run;
    int k;
    short diff;
    short dc;

    memset(block, 0, 64 * sizeof(short));
    dc_tbl = d->Components[comp].dc_tbl * 2;
    ac_tbl = d->Components[comp].ac_tbl * 2 + 1;

    diff = 0;
    size = jpeg_DecodeHuffSymbol(d, dc_tbl);
    if (size != 0) {
        diff = (short)jpeg_GetBits(d, (byte)size);
        diff = diff < (1 << (size - 1)) ? diff + (-1 << size) + 1 : diff;
    }
    dc = d->Components[comp].dc_pred + diff;
    d->Components[comp].dc_pred = dc;
    block[0] = dc;

    for (k = 1; k < 64; k++) {
        /* the symbol: the run of zeros in the high four bits, the value's size in the low four */
        value = jpeg_DecodeHuffSymbol(d, ac_tbl);
        run = value >> 4;
        value &= 0xf;
        if (value != 0) {
            k += run;
            run = jpeg_GetBits(d, (byte)value);
            value = run < (1 << (value - 1)) ? run + (-1 << value) + 1 : run;
            block[jpeg_zigzag[k]] = (short)value;
        } else {
            if (run != 15) {
                break;
            }
            k += 15;
        }
    }
}

/* Reads `count` bits of the entropy-coded data, most significant first. */
int __cdecl jpeg_GetBits(jpeg_decoder *d, byte count)
{
    int value;
    byte i;

    value = 0;
    for (i = 0; i < count; i++) {
        value = value * 2 + NEXT_BIT(d);
    }
    return value;
}

/* Returns the next bit of the entropy-coded data, refilling the one-byte bit buffer when it is
   empty. A 0xff byte swallows the byte after it, and after a 0xff 0xd9 (end of image) every refill
   gives zero bits. */
int __cdecl jpeg_GetBit(jpeg_decoder *d)
{
    uchar marker;
    int bit;

    if (d->bits_left == 0) {
        d->bits_left = 8;
        d->bit_buf = d->at_eoi ? 0 : *d->pos++;
        if (d->bit_buf == 0xff) {
            marker = *d->pos++;
            if (marker == 0xd9) {
                d->at_eoi = 1;
            }
        }
    }
    d->bits_left--;
    bit = (d->bit_buf >> 7) & 1;
    d->bit_buf <<= 1;
    return bit;
}

/* Decodes one Huffman symbol with table `table`. A code that matches nothing within 16 bits gives
   the table's first value where it has codes of length 1; where it has none, valoffset[1] is -1 and
   the byte before the values is returned. */
int __cdecl jpeg_DecodeHuffSymbol(jpeg_decoder *d, uchar table)
{
    jpeg_dec_huff *huff;
    int length;
    int code;

    length = 1;
    huff = &d->huff[table];
    code = NEXT_BIT(d);
    while (code > huff->maxcode[length]) {
        code <<= 1;
        code |= NEXT_BIT(d);
        length++;
    }
    if (length > 16) {
        code = 0;
        length = 1;
    }
    return huff->huffval[code + huff->valoffset[length]];
}
