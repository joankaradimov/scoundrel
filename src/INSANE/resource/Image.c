#include "rs3d_decls.h"

/* image.c: INSANE's image banks, a LecShare module: a bank is a row of images, stored raw or run-length
   encoded, with a cache of bitmaps in which the caller draws or reads them. A bitmap that was asked for with
   IMAGEBANK_MODIFY is written back to its image before its cache slot is used for another one, and the slot
   not asked for longest is the one taken. The front end's graphics keep their frames in such banks, made
   with IMAGEBANK_CACHE_ALL_RAW, which gives each image a slot of its own. */

/* imagebank_create's flag, kept in imagebank.flags: the bank gets a cache slot for each entry it
   is created with (imagebank_insert adds none), and written-back pixels are stored as they are
   instead of run-length encoded. */
#ifndef IMAGEBANK_CACHE_ALL_RAW
#define IMAGEBANK_CACHE_ALL_RAW 0x1
#endif

/* imagebank_get_bitmap's flags; a cache slot remembers the last two. */
#ifndef IMAGEBANK_LOAD
#define IMAGEBANK_LOAD 0x1   /* fill the bitmap from the entry's stored pixels */
#endif
#ifndef IMAGEBANK_MODIFY
#define IMAGEBANK_MODIFY 0x2 /* the caller draws into the bitmap: it has to be written back */
#endif
#ifndef IMAGEBANK_KEEP
#define IMAGEBANK_KEEP 0x4   /* the next request takes the cached pixels, and does not load them again */
#endif

/* How an entry's pixels are stored (imagebank_entry.storage). */
#ifndef IMAGEBANK_STORAGE_NONE
#define IMAGEBANK_STORAGE_NONE 0
#endif
#ifndef IMAGEBANK_STORAGE_RLE
#define IMAGEBANK_STORAGE_RLE 2
#endif
#ifndef IMAGEBANK_STORAGE_RAW
#define IMAGEBANK_STORAGE_RAW 3
#endif

/* Entries a bank is allocated with beyond those it holds. */
#ifndef IMAGEBANK_SPARE_ENTRIES
#define IMAGEBANK_SPARE_ENTRIES 10
#endif

/* LECMODULE slot 0: keeps the service table and the configuration string, and registers the
   module and its image bank services. Always returns 0. */
int __cdecl imagebank_register(LecShare_ServiceTable *lecshare, char *config)
{
    imagebank_lecshare = lecshare;
    imagebank_module_config = config;
    /* note: both calls go through the global just stored, not through the parameter */
    imagebank_lecshare->Register("LECMODULE=insane_imagebank", &imagebank_lecmodule_interface);
    imagebank_lecshare->Register("IMAGEBANK=insane", &imagebank_interface);
    return 0;
}

/* LECMODULE slot 1: takes back both registrations of imagebank_register. */
void __cdecl imagebank_unregister(void)
{
    imagebank_lecshare->Unregister("IMAGEBANK=insane");
    imagebank_lecshare->Unregister("LECMODULE=insane_imagebank");
}

/* LECMODULE slot 2: subscribes to the bitmap and memory services. Returns 0, or -1 with a
   message when one of them is missing. */
int __cdecl imagebank_startup(void)
{
    bitmap_storage = imagebank_lecshare->Subscribe("BITMAP.storage", imagebank_module_config);
    imagebank_memory = imagebank_lecshare->Subscribe("MEMORY.workspace", imagebank_module_config);
    if (bitmap_storage == NULL) {
        imagebank_lecshare->Printf("ImageBank Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (imagebank_memory == NULL) {
        imagebank_lecshare->Printf("ImageBank Module: Cannot allocate memory services.");
        return -1;
    }
    return 0;
}

/* LECMODULE slot 3: unsubscribes the bitmap and memory services imagebank_startup took. */
void __cdecl imagebank_shutdown(void)
{
    imagebank_lecshare->Unsubscribe(bitmap_storage);
    imagebank_lecshare->Unsubscribe(imagebank_memory);
}

/* Creates a bank of count empty entries of width by height pixels, with cache_count cache slots
   (at least count of them with IMAGEBANK_CACHE_ALL_RAW) whose bitmaps get the given format, and
   stores it in *bank. The bank, its slots and its entries are one block. Returns 0, or -101 when
   out of memory, with *bank unchanged. */
int __cdecl imagebank_create(void **bank, int width, int height, int count, int cache_count,
                             int format, uint flags)
{
    imagebank *images = NULL;
    uint bytes;
    int i;

    if ((flags & IMAGEBANK_CACHE_ALL_RAW) != 0 && cache_count < count) {
        cache_count = count;
    }
    bytes = (count + IMAGEBANK_SPARE_ENTRIES) * sizeof(imagebank_entry)
            + cache_count * sizeof(imagebank_slot) + sizeof(imagebank);
    images = imagebank_memory->alloc(bytes, "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 212);
    if (images == NULL) {
        return -101;
    }
    memory_fill(images, 0, bytes);
    images->capacity = count + IMAGEBANK_SPARE_ENTRIES;
    images->count = count;
    images->cache_count = cache_count;
    images->format = format;
    images->slots = (imagebank_slot *)images->storage;
    images->entries = (imagebank_entry *)(images->slots + cache_count);
    images->flags = flags;
    for (i = 0; i < count; i++) {
        images->entries[i].width = width;
        images->entries[i].height = height;
        images->entries[i].storage = IMAGEBANK_STORAGE_NONE;
        images->entries[i].data = NULL;
    }
    for (i = 0; i < cache_count; i++) {
        images->slots[i].flags = 0;
        images->slots[i].index = -1;
        images->slots[i].image = NULL;
    }
    *bank = images;
    return 0;
}

/* Frees a bank with its entries' stored pixels and its cached bitmaps, and clears *bank. Nothing
   happens when *bank is NULL. */
void __cdecl imagebank_free(void **bank)
{
    imagebank *images = *bank;
    int i;

    if (images != NULL) {
        for (i = 0; i < images->count; i++) {
            if (images->entries[i].data != NULL) {
                if (images->entries[i].data != NULL) {
                    imagebank_memory->free(images->entries[i].data,
                                           "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 267);
                }
                images->entries[i].data = NULL;
            }
        }
        for (i = 0; i < images->cache_count; i++) {
            if (images->slots[i].image != NULL) {
                bitmap_storage->free(&images->slots[i].image);
            }
        }
        if (images != NULL) {
            imagebank_memory->free(images, "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 278);
        }
        images = NULL;
        *bank = NULL;
    }
}

/* Inserts count empty entries of width by height pixels before entry index, and renumbers the
   cache slots of the entries behind them. Where the bank has no room for them it is allocated
   again, and *bank is the new block. Returns 0, or -1 when out of memory, with *bank unchanged. */
int __cdecl imagebank_insert(void **bank, int index, int count, int width, int height)
{
    imagebank *images = *bank;
    uint bytes;
    int err;
    int i;

    if (images->count + count > images->capacity) {
        bytes = (images->count + count + IMAGEBANK_SPARE_ENTRIES) * sizeof(imagebank_entry)
                + images->cache_count * sizeof(imagebank_slot) + sizeof(imagebank);
        images = imagebank_memory->realloc(images, bytes,
                                           "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 300);
        err = images != NULL ? 0 : -1;
        if (err != 0) {
            return err;
        }
        images->capacity = images->count + count + IMAGEBANK_SPARE_ENTRIES;
        images->slots = (imagebank_slot *)images->storage;
        images->entries = (imagebank_entry *)(images->slots + images->cache_count);
        *bank = images;
    }
    memmove(&images->entries[index + count], &images->entries[index],
            (images->count - index) * sizeof(imagebank_entry));
    memset(&images->entries[index], 0, count * sizeof(imagebank_entry));
    images->count += count;
    for (i = 0; i < count; i++) {
        images->entries[index + i].data = NULL;
        images->entries[index + i].width = width;
        images->entries[index + i].height = height;
        images->entries[index + i].storage = IMAGEBANK_STORAGE_NONE;
    }
    for (i = 0; i < images->cache_count; i++) {
        if (images->slots[i].index >= index) {
            images->slots[i].index += count;
        }
    }
    return 0;
}

/* Removes count entries from index on, or as many as there are, detaches the cache slots that held
   them and renumbers those of the entries behind them. A bank left with more than 20 entries of
   free room is allocated again, and *bank is the new block. Returns 0, or -1 when that allocation
   fails, with *bank unchanged and the entries' pixels already freed. */
int __cdecl imagebank_remove(void **bank, int index, int count)
{
    imagebank *images = *bank;
    uint bytes;
    int err;
    int i;

    if (index + count > images->count) {
        count = images->count - index;
    }
    if (count > 0) {
        /* note: the removed entries' pixels are freed only where the bank shrinks; otherwise they are
           lost: the memmove below overwrites their pointers or leaves them behind the count. */
        if (images->count - count < images->capacity - 2 * IMAGEBANK_SPARE_ENTRIES) {
            for (i = 0; i < count; i++) {
                if (images->entries[index + i].data != NULL) {
                    if (images->entries[index + i].data != NULL) {
                        imagebank_memory->free(images->entries[index + i].data,
                                               "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 355);
                    }
                    images->entries[index + i].data = NULL;
                }
            }
            /* note: the block shrinks before the entries behind the removed ones move down, so
               the last of them can lie past its new end. */
            bytes = (images->count - count + IMAGEBANK_SPARE_ENTRIES) * sizeof(imagebank_entry)
                    + images->cache_count * sizeof(imagebank_slot) + sizeof(imagebank);
            images = imagebank_memory->realloc(images, bytes,
                                               "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 360);
            err = images != NULL ? 0 : -1;
            if (err != 0) {
                return err;
            }
            images->capacity = images->count - count + IMAGEBANK_SPARE_ENTRIES;
            images->slots = (imagebank_slot *)images->storage;
            images->entries = (imagebank_entry *)(images->slots + images->cache_count);
            *bank = images;
        }
        memmove(&images->entries[index], &images->entries[index + count],
                (images->count - index - count) * sizeof(imagebank_entry));
        images->count -= count;
    }
    for (i = 0; i < images->cache_count; i++) {
        if (images->slots[i].index >= index) {
            if (images->slots[i].index >= index + count) {
                images->slots[i].index -= count;
            } else {
                images->slots[i].flags = 0;
                images->slots[i].index = -1;
            }
        }
    }
    return 0;
}

/* Returns the width of an entry, in pixels. */
int __cdecl imagebank_get_width(void *bank, int index)
{
    imagebank *images = bank;

    return images->entries[index].width;
}

/* Returns the height of an entry, in pixels. */
int __cdecl imagebank_get_height(void *bank, int index)
{
    imagebank *images = bank;

    return images->entries[index].height;
}

/* Returns the number of entries. */
int __cdecl imagebank_get_count(void *bank)
{
    imagebank *images = bank;

    return images->count;
}

/* Returns the cached bitmap of an entry. An entry no slot holds takes the slot unused for the most
   requests, whose modified pixels are first written back to their own entry. With IMAGEBANK_LOAD
   the bitmap is filled from the entry, unless the slot held the entry under IMAGEBANK_KEEP;
   without it a newly taken slot's pixels are whatever the bitmap had. IMAGEBANK_MODIFY and
   IMAGEBANK_KEEP are remembered in the slot. The bitmap stays the bank's. Returns NULL when the
   old pixels cannot be written back or the bitmap cannot be allocated. */
bitmap * __cdecl imagebank_get_bitmap(void *bank, int index, uint flags)
{
    imagebank *images = bank;
    int slot;
    int oldest;

    for (slot = 0; slot < images->cache_count; slot++) {
        images->slots[slot].age++;
    }
    for (slot = 0; slot < images->cache_count; slot++) {
        if (index == images->slots[slot].index && images->slots[slot].image != NULL) {
            if ((images->slots[slot].flags & IMAGEBANK_KEEP) == 0) {
                /* note: modified pixels that were not to be kept are loaded over here, without
                   being written back. */
                if ((flags & IMAGEBANK_LOAD) != 0) {
                    imagebank_load_bitmap(&images->slots[slot].image, &images->entries[index]);
                }
            } else if ((images->slots[slot].flags & IMAGEBANK_MODIFY) != 0
                       && (flags & IMAGEBANK_KEEP) == 0) {
                if (imagebank_store_bitmap(&images->slots[slot].image,
                                           &images->entries[images->slots[slot].index],
                                           images->flags) != 0) {
                    return NULL;
                }
                images->slots[slot].flags &= ~IMAGEBANK_MODIFY;
            }
            images->slots[slot].age = 0;
            images->slots[slot].flags = (flags & (IMAGEBANK_MODIFY | IMAGEBANK_KEEP))
                                        | (images->slots[slot].flags & IMAGEBANK_MODIFY);
            return images->slots[slot].image;
        }
    }

    oldest = 0;
    for (slot = 1; slot < images->cache_count; slot++) {
        if (images->slots[slot].age > images->slots[oldest].age) {
            oldest = slot;
        }
    }
    slot = oldest;
    if (images->slots[slot].image != NULL
        && (images->slots[slot].flags & IMAGEBANK_MODIFY) != 0) {
        if (imagebank_store_bitmap(&images->slots[slot].image,
                                   &images->entries[images->slots[slot].index],
                                   images->flags) != 0) {
            return NULL;
        }
    }
    if (images->slots[slot].image != NULL
        && (images->slots[slot].image->width != (uint)images->entries[index].width
            || images->slots[slot].image->height != (uint)images->entries[index].height)) {
        bitmap_storage->free(&images->slots[slot].image);
    }
    if (images->slots[slot].image == NULL) {
        if (bitmap_storage->alloc(&images->slots[slot].image, images->entries[index].width,
                                  images->entries[index].height, images->format) != 0) {
            return NULL;
        }
    }
    if ((flags & IMAGEBANK_LOAD) != 0) {
        imagebank_load_bitmap(&images->slots[slot].image, &images->entries[index]);
    }
    images->slots[slot].index = index;
    images->slots[slot].age = 0;
    images->slots[slot].flags = flags & (IMAGEBANK_MODIFY | IMAGEBANK_KEEP);
    return images->slots[slot].image;
}

/* Writes the pixels of a cache slot's bitmap back to its entry, in place of those stored there:
   as they are where the bank's flags have IMAGEBANK_CACHE_ALL_RAW, else run-length encoded.
   Returns 0, or -1 when the buffer for them cannot be allocated. */
int __cdecl imagebank_store_bitmap(bitmap **slot, imagebank_entry *entry, uint flags)
{
    uint bytes = (*slot)->pitch * (*slot)->height;

    if (entry->data != NULL) {
        if (entry->data != NULL) {
            imagebank_memory->free(entry->data, "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 536);
        }
        entry->data = NULL;
    }
    if ((flags & IMAGEBANK_CACHE_ALL_RAW) != 0) {
        entry->data = imagebank_memory->alloc(bytes, "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c",
                                              545);
        if (entry->data == NULL) {
            return -1;
        }
        memory_copy(entry->data, (*slot)->data, bytes);
        entry->data_size = bytes;
        entry->storage = IMAGEBANK_STORAGE_RAW;
    } else {
        entry->data = imagebank_memory->alloc(bytes + 100,
                                              "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c", 557);
        if (entry->data == NULL) {
            return -1;
        }
        entry->data_size = rle_encode(entry->data, (*slot)->data, bytes, bytes);
        /* note: an encoding that would outgrow the bitmap gives 0: a cut-off stream stays in data,
           the entry's storage stays as it was, and the result is still 0. */
        if (entry->data_size != 0) {
            entry->storage = IMAGEBANK_STORAGE_RLE;
            entry->data = imagebank_memory->realloc(entry->data, entry->data_size,
                                                    "F:\\btm\\INSANE\\source\\RESOURCE\\Image.c",
                                                    567);
            if (entry->data != NULL) {
                return 0;
            }
            /* note: a failed realloc is no error either; the entry is left without pixels. */
        }
    }
    return 0;
}

/* Fills a cache slot's bitmap from its entry's stored pixels, or clears it to color 0 where the
   entry has none yet. An entry with a storage kind but no data leaves the bitmap as it is. */
void __cdecl imagebank_load_bitmap(bitmap **slot, imagebank_entry *entry)
{
    switch (entry->storage) {
    default:
        bitmap_clear(*slot, 0);
        break;
    case IMAGEBANK_STORAGE_RAW:
        if (entry->data != NULL) {
            memory_copy((*slot)->data, entry->data, (*slot)->pitch * (*slot)->height);
        }
        break;
    case IMAGEBANK_STORAGE_RLE:
        if (entry->data != NULL) {
            rle_decode((*slot)->data, entry->data, (*slot)->pitch * (*slot)->height);
        }
        break;
    }
}
