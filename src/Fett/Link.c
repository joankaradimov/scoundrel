#include "rs3d_decls.h"

/* link.c: the links in the texts and maps of Sweet's views: a stretch of text with a target, written into
   the text as "<target@text>", asked for by a map object, or made wherever a keyword of the loaded index
   stands. The module puts itself between the text module and the fonts, as the ANIMRES services
   "swe_link_text": swe_LinkDraw draws a link's characters in the link's color, underlined, and notes where
   they stand, which is how swe_LinkFindAtXY finds the link under the mouse. A link belongs to an owner, a
   number that a text or map object gets from swe_LinkNewOwner and frees its links by. */

/* link.flags: the link swe_LinkFindAtXY found last, drawn in its hilite color */
#ifndef LINK_HILITED
#define LINK_HILITED 0x1
#endif

/* swe_link_debug_flags: either bit makes swe_LinkFindAtXY list the links on the VIRTHERC console */
#ifndef LINK_DEBUG_LIST
#define LINK_DEBUG_LIST 0xc0000000
#endif

/* frames of the cursor file, for wor_CursorSet */
#ifndef CURSOR_NORMAL
#define CURSOR_NORMAL 0
#endif
#ifndef CURSOR_BUSY
#define CURSOR_BUSY 2
#endif

#define LINK_FILE "D:\\Scoundrel\\Code\\Fett\\source\\Link.c"

#define LINK_UPPER(c) ((c) >= 'a' && (c) <= 'z' ? (c) - 0x20 : (c))
#define LINK_LOWER(c) ((c) >= 'A' && (c) <= 'Z' ? (c) + 0x20 : (c))

/* the element of swe_link_first_chars for a keyword's first two characters */
#define LINK_FIRST_CHARS(first, second) \
    swe_link_first_chars[(((first) & 0xff) << 8) | ((second) & 0xff)]

#define LINK_FREE(ptr, line)                       \
    do {                                           \
        if ((ptr) != NULL) {                       \
            app_memory->free(ptr, LINK_FILE, line); \
        }                                          \
        (ptr) = NULL;                              \
    } while (0)

/* Keeps the LecShare service table and the config string and registers the module's three
   interfaces: the module's own, its ANIMRES services and its DEBUG interface. Returns 0. */
int __cdecl swe_LinkRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_link_lecshare = lecshare;
    swe_link_module_config = config;
    swe_link_lecshare->Register("LECMODULE=swe_link", &swe_link_lecmodule_interface);
    swe_link_lecshare->Register("ANIMRES=swe_link_text", &swe_link_animres);
    swe_link_lecshare->Register("DEBUG=swe_link_debug", &swe_link_debug_interface);
    return 0;
}

/* Takes back the three registrations of swe_LinkRegister. */
void __cdecl swe_LinkUnregister(void)
{
    swe_link_lecshare->Unregister("DEBUG=swe_link_debug");
    swe_link_lecshare->Unregister("LECMODULE=swe_link");
    swe_link_lecshare->Unregister("ANIMRES=swe_link_text");
}

/* Fills the module's ANIMRES table with the application's, but for its own draw and get_width, and
   empties the three lists. Returns 0, or -1 with a message where the application's table is the
   module's own, which would make the two call themselves. */
int __cdecl swe_LinkStartup(void)
{
    if (app_animres == &swe_link_animres) {
        swe_link_lecshare->Printf("Link Module: AnimRes Services are linked circularly.");
        return -1;
    }
    swe_link_animres = *app_animres;
    swe_link_animres.draw = swe_LinkDraw;
    swe_link_animres.get_width = swe_LinkGetWidth;
    list_init(&swe_link_index);
    list_init(&swe_link_user_index);
    list_init(&swe_link_local_links);
    return 0;
}

/* Frees the links and the entries of both indexes. */
void __cdecl swe_LinkShutdown(void)
{
    swe_LinkFreeAllLinks();
    swe_LinkFreeIndex();
}

/* Allocates an index entry with its keyword and target behind it, each copied and terminated, and
   puts it at the end of index. Returns 0 with the entry in *entry, or -1 with NULL there when there
   is no memory. */
int __cdecl swe_LinkAllocIndexEntry(list_header *index, index_entry **entry, char *keyword,
                                    size_t keyword_len, char *target, size_t target_len)
{
    *entry = app_memory->alloc(sizeof(index_entry) + keyword_len + target_len + 3, LINK_FILE, 122);
    if (*entry == NULL) {
        return -1;
    }
    memory_fill(*entry, 0, sizeof(index_entry) + keyword_len + target_len + 3);
    list_insert(*entry, index, 0);
    (*entry)->keyword = (char *)(*entry + 1);
    (*entry)->target = (*entry)->keyword + keyword_len + 1;
    (*entry)->keyword_len = keyword_len;
    (*entry)->target_len = target_len;
    strncpy((*entry)->keyword, keyword, keyword_len);
    strncpy((*entry)->target, target, target_len);
    return 0;
}

/* Reads the keyword index from the file filename in dir (the two are joined as they are), in place
   of the one loaded before; every link goes with that one. A line that is not blank gives one
   entry: its target is the line up to the end of the second token, its keyword the rest as it
   stands, with the blank before it and the newline that stdfile_gets keeps. The first two characters
   of each keyword are marked in swe_link_first_chars, in either case each. Returns 0, or -1 where the
   file does not open, which leaves the index empty. */
int __cdecl swe_LinkLoadIndex(char *dir, char *filename)
{
    char *keyword;
    void *file;
    char line[200];
    index_entry *entry;
    char path[264];

    swe_LinkFreeIndex();
    sprintf(path, "%s%s", dir, filename);
    file = app_file->open(path, "rt");
    if (file == NULL) {
        native_printf("Can't open index file %s", path);
        return -1;
    }
    wor_CursorSet(CURSOR_BUSY);
    while (app_file->gets(file, line, 199) != NULL) {
        if (*str_SkipTokens(line, 0) > ' ') {
            keyword = str_SkipTokens(line, 2);
            if (swe_LinkAllocIndexEntry(&swe_link_index, &entry, keyword, strlen(keyword), line,
                                        keyword - line) == 0) {
                LINK_FIRST_CHARS(LINK_UPPER(entry->keyword[0]), LINK_UPPER(entry->keyword[1])) = 1;
                LINK_FIRST_CHARS(LINK_UPPER(entry->keyword[0]), LINK_LOWER(entry->keyword[1])) = 1;
                LINK_FIRST_CHARS(LINK_LOWER(entry->keyword[0]), LINK_UPPER(entry->keyword[1])) = 1;
                LINK_FIRST_CHARS(LINK_LOWER(entry->keyword[0]), LINK_LOWER(entry->keyword[1])) = 1;
            } else {
                native_printf("Can't allocate index entry");
            }
        }
    }
    wor_CursorSet(CURSOR_NORMAL);
    app_file->close(file);
    return 0;
}

/* Frees the links and the user entries, then the keyword index, and clears the marks of its
   keywords' first characters. */
void __cdecl swe_LinkFreeIndex(void)
{
    void *entry;

    swe_LinkFreeAllLinks();
    memory_fill(swe_link_first_chars, 0, sizeof(swe_link_first_chars));
    while (swe_link_index.tail.prev != &swe_link_index.head) {
        entry = swe_link_index.tail.prev;
        list_remove(entry);
        LINK_FREE(entry, 217);
    }
}

/* Frees every link and every entry of the user index, whoever owns them. */
void __cdecl swe_LinkFreeAllLinks(void)
{
    void *node;

    while (swe_link_local_links.tail.prev != &swe_link_local_links.head) {
        node = swe_link_local_links.tail.prev;
        list_remove(node);
        LINK_FREE(node, 238);
    }
    while (swe_link_user_index.tail.prev != &swe_link_user_index.head) {
        node = swe_link_user_index.tail.prev;
        list_remove(node);
        LINK_FREE(node, 245);
    }
}

/* Makes the links of a text for one owner. Each "<target@text>" in str becomes a user link over its
   text, and the characters around that text are overwritten with '\r'. Then each place where a
   keyword of the index stands, whatever its case and with no letter before or after it, gets a link
   to the keyword's entry. The links point into str, which has to outlive them. Returns 0. */
int __cdecl swe_LinkAllocLocalLinks(char *str, uint link_color, uint hilite_color, int link_owner,
                                    swe_object *object)
{
    uchar *p;
    uchar *tag;
    uchar *at;
    int len;
    link *new_link;
    int pos;
    char prev = '\0';
    index_entry *entry;
    char *keyword = "Star Wars"; /* note: neither this nor the 9 is ever used */
    char c;
    int keyword_len = 9;
    void *node;

    len = strlen(str);
    for (p = (uchar *)str; *p != '\0'; p++) {
        if (*p == '<') {
            tag = p;
            while (*p != '\0' && *p != '@') {
                p++;
            }
            at = p;
            while (*p != '\0' && *p != '>') {
                p++;
            }
            swe_LinkAllocUserLink((char *)at + 1, p - at - 1, (char *)tag + 1, at - tag - 1, link_color,
                                  hilite_color, link_owner, object);
            memory_fill(tag, '\r', at - tag + 1);
            /* note: in a tag that is not closed this is the text's terminator, and the loop goes on
               behind the text */
            *p = '\r';
        }
    }

    for (pos = 0; pos < len; pos++) {
        c = str[pos];
        /* note: c is signed: from 0x80 on, the index lies before the table */
        if (swe_link_first_chars[(c << 8) | (uchar)str[pos + 1]] != 0) {
            for (node = swe_link_index.head.next; node != &swe_link_index; node = entry->next) {
                entry = node;
                keyword = entry->keyword;
                keyword_len = entry->keyword_len;
                if (pos + keyword_len <= len
                    && (prev < 'A' || prev > 'Z') && (prev > 'z' || prev < 'a')
                    && (str[pos + keyword_len] < 'A' || str[pos + keyword_len] > 'Z')
                    && (str[pos + keyword_len] > 'z' || str[pos + keyword_len] < 'a')
                    && _strnicmp(str + pos, keyword, keyword_len) == 0) {
                    new_link = app_memory->alloc(sizeof(link), LINK_FILE, 356);
                    if (new_link != NULL) {
                        memory_fill(new_link, 0, sizeof(link));
                        list_insert(new_link, &swe_link_local_links, 0);
                        new_link->entry = entry;
                        new_link->text_start = str + pos;
                        new_link->text_end = str + pos + keyword_len;
                        new_link->link_color = link_color;
                        new_link->hilite_color = hilite_color;
                        new_link->link_owner = link_owner;
                    } else {
                        native_printf("Can't alloc link struct");
                    }
                }
            }
        }
        prev = c;
    }
    return 0;
}

/* Makes a link over the text_len characters at text, which has to outlive it, to an entry of its own
   in the user index with the given target and object. Returns 0 even where memory runs out, which
   only prints a message. */
int __cdecl swe_LinkAllocUserLink(char *text, size_t text_len, char *target, size_t target_len,
                                  uint link_color, uint hilite_color, int link_owner,
                                  swe_object *object)
{
    link *new_link;
    index_entry *entry;

    if (swe_LinkAllocIndexEntry(&swe_link_user_index, &entry, "user", 4, target, target_len) == 0) {
        entry->link_owner = link_owner;
        entry->object = object;
        new_link = app_memory->alloc(sizeof(link), LINK_FILE, 413);
        if (new_link != NULL) {
            memory_fill(new_link, 0, sizeof(link));
            list_insert(new_link, &swe_link_local_links, 0);
            new_link->entry = entry;
            new_link->text_start = text;
            new_link->text_end = text + text_len;
            new_link->link_color = link_color;
            new_link->hilite_color = hilite_color;
            new_link->link_owner = link_owner;
        } else {
            native_printf("Can't alloc link struct");
        }
    } else {
        native_printf("Can't allocate index entry");
    }
    return 0;
}

/* Returns a new id for an owner of links, one more than the last. */
int __cdecl swe_LinkNewOwner(void)
{
    swe_link_last_owner++;
    return swe_link_last_owner;
}

/* Frees one owner's entries of the user index and all of its links. */
void __cdecl swe_LinkFreeLocalLinks(int link_owner)
{
    void *node;
    index_entry *entry;
    index_entry *next_entry;
    link *cur;
    link *next_link;

    /* after a removal the walk goes on from the node before the one removed */
    for (node = swe_link_user_index.head.next; node != &swe_link_user_index; node = entry->next) {
        entry = node;
        if (entry->link_owner == link_owner) {
            next_entry = entry->next;
            list_remove(entry);
            LINK_FREE(entry, 464);
            entry = next_entry->prev;
        }
    }
    for (node = swe_link_local_links.head.next; node != &swe_link_local_links; node = cur->next) {
        cur = node;
        if (cur->link_owner == link_owner) {
            next_link = cur->next;
            list_remove(cur);
            LINK_FREE(cur, 478);
            cur = next_link->prev;
        }
    }
}

/* Forgets where the links of one owner were drawn, so that swe_LinkFindAtXY finds none of them until
   they are drawn again. */
void __cdecl swe_LinkClearOwnerRects(int owner)
{
    void *node;
    link *cur;

    for (node = swe_link_local_links.head.next; node != &swe_link_local_links; node = cur->next) {
        cur = node;
        if (cur->link_owner == owner) {
            cur->num_rects = 0;
        }
    }
}

/* Finds the link drawn at (x, y), makes it the one hilited link and returns its target, or NULL
   where there is none. Where object is not NULL and a link is found, *object gets its entry's
   object, which is NULL for a keyword's link. swe_LinkGetHiliteOwner then tells the link's owner and
   whether the link is another than the call before found. */
char * __cdecl swe_LinkFindAtXY(int x, int y, swe_object **object)
{
    int height;
    int width;
    link *cur;
    int rect;
    void *node;

    swe_link_hilite_owner = 0;
    swe_link_hilite_changed = 0;
    if ((swe_link_debug_flags & LINK_DEBUG_LIST) != 0) {
        height = app_virtherc->get_height();
        width = app_virtherc->get_width();
        app_virtherc->fill_rect(0, 0, width, height, 0x20);
        app_virtherc->set_cursor(0, 0);
        app_virtherc->printf("Local Links\n");
        for (node = swe_link_local_links.head.next; node != &swe_link_local_links;
             node = cur->next) {
            cur = node;
            app_virtherc->printf("%ld. (%d,%d,%d,%d)   '%c%c%c%c...'\n", cur->link_owner,
                                 cur->rects[0].x, cur->rects[0].y, cur->rects[0].width,
                                 cur->rects[0].height, (uchar)cur->text_start[0],
                                 (uchar)cur->text_start[1], (uchar)cur->text_start[2],
                                 (uchar)cur->text_start[3]);
        }
    }

    for (node = swe_link_local_links.head.next; node != &swe_link_local_links; node = cur->next) {
        cur = node;
        cur->flags &= ~LINK_HILITED;
    }

    for (node = swe_link_local_links.head.next; node != &swe_link_local_links; node = cur->next) {
        cur = node;
        for (rect = 0; rect < cur->num_rects; rect++) {
            if (x >= cur->rects[rect].x && y >= cur->rects[rect].y
                && x < cur->rects[rect].x + cur->rects[rect].width
                && y < cur->rects[rect].y + cur->rects[rect].height) {
                cur->flags |= LINK_HILITED;
                swe_link_hilite_owner = cur->link_owner;
                swe_link_hilite_changed = cur != swe_link_hilite_link;
                if (object != NULL) {
                    *object = cur->entry->object;
                }
                swe_link_hilite_link = cur;
                return cur->entry->target;
            }
        }
    }
    swe_link_hilite_link = NULL;
    return NULL;
}

/* Returns the owner id of the link the last swe_LinkFindAtXY found, or 0 where it found none. Where
   changed is not NULL, *changed gets whether that link is another than the call before that one found
   (also where that one found none); it is 0 where none was found. */
int __cdecl swe_LinkGetHiliteOwner(int *changed)
{
    if (changed != NULL) {
        *changed = swe_link_hilite_changed;
    }
    return swe_link_hilite_owner;
}

/* The module's ANIMRES get_width: the application's, but 0 for '[' and ']' in a resource of more
   than 256 cells.
   note: the codes swe_LinkDraw does not draw there are '{' and '}'. */
int __cdecl swe_LinkGetWidth(void *res, int index)
{
    if ((index == '[' || index == ']') && app_animres->get_count(res) > 256) {
        return 0;
    }
    return app_animres->get_width(res, index);
}

/* The module's ANIMRES draw: draws cell index through the application's and returns 0. text_pos is
   the address of the character the cell stands for.
   In a resource of more than 256 cells '{' and '}' are not drawn: they move the cells of the
   characters after them 256 up and back down, until the text goes on elsewhere.
   A character of a link that is not a blank is drawn in the link's color, or its hilite color, and
   underlined, and its place is added to the link's rectangles, one for each of at most two lines:
   that is where swe_LinkFindAtXY finds the link. */
int __cdecl swe_LinkDraw(void *res, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, uint color,
                         int back_color, int index, uint flags, char *text_pos)
{
    int count;
    int width;
    int height;
    link *cur;
    void *node;

    count = app_animres->get_count(res);
    if (text_pos < swe_link_last_char || text_pos > swe_link_last_char + 100) {
        swe_link_cell_offset = 0;
    }
    if (count > 256) {
        if (index == '{') {
            swe_link_cell_offset += 256;
            swe_link_last_char = text_pos - 1;
            return 0;
        }
        if (index == '}') {
            swe_link_cell_offset -= 256;
            if (swe_link_cell_offset < 0) {
                swe_link_cell_offset = 0;
            }
            swe_link_last_char = text_pos;
            return 0;
        }
        index += swe_link_cell_offset;
    }

    if (res != NULL && index > ' ') {
        width = app_animres->get_width(res, index);
        height = app_animres->get_height(res, 'p');
        if (clip == NULL) {
            if (y + height < 0) {
                goto no_link;
            }
            /* note: unsigned, so a y above the bitmap's top edge counts as below its bottom */
            if ((uint)y > bitmap->height) {
                goto no_link;
            }
        } else {
            if (y + height < clip->y) {
                goto no_link;
            }
            if (y > clip->y + clip->height) {
                goto no_link;
            }
        }
        for (node = swe_link_local_links.head.next; node != &swe_link_local_links;
             node = cur->next) {
            cur = node;
            if (text_pos >= cur->text_start && text_pos < cur->text_end) {
                if (text_pos == cur->text_start || swe_link_last_char < cur->text_start
                    || swe_link_last_char > text_pos) {
                    /* the link's first character of this drawing */
                    cur->rects[0].x = x;
                    cur->rects[0].y = y;
                    cur->rects[0].width = width;
                    cur->rects[0].height = height;
                    cur->num_rects = 1;
                } else if (cur->num_rects != 0) {
                    if (cur->rects[cur->num_rects - 1].y != y) {
                        if (cur->num_rects < 2) {
                            cur->rects[cur->num_rects].x = x;
                            cur->rects[cur->num_rects].y = y;
                            cur->rects[cur->num_rects].width = width;
                            cur->rects[cur->num_rects].height = height;
                            cur->num_rects++;
                        }
                    } else {
                        cur->rects[cur->num_rects - 1].width += width;
                    }
                }
                color = (cur->flags & LINK_HILITED) != 0 ? cur->hilite_color : cur->link_color;
                /* close behind the last underline on the same line, the new one starts at its end */
                if (swe_link_underline_y == y && x > swe_link_underline_x
                    && x < swe_link_underline_x + 50 && text_pos != cur->text_start
                    && text_pos != cur->text_start + 1) {
                    bitmap_fill_row(bitmap, clip, swe_link_underline_x, y + height,
                                    x + width - swe_link_underline_x, color);
                } else {
                    bitmap_fill_row(bitmap, clip, x, y + height, width, color);
                }
                app_animres->draw(res, bitmap, clip, x, y, color, back_color, index, flags,
                                  text_pos);
                swe_link_last_char = text_pos;
                swe_link_underline_x = x + width;
                swe_link_underline_y = y;
                return 0;
            }
        }
    }

no_link:
    if (index != ' ') {
        swe_link_underline_y = -1;
    }
    app_animres->draw(res, bitmap, clip, x, y, color, back_color, index, flags, text_pos);
    swe_link_last_char = text_pos;
    return 0;
}

/* The first slot of the DEBUG interface: the interface's name for 0, its title for 1, a description
   for 2, and an empty string for any other index. */
char * __cdecl swe_LinkDebugDescribe(int index)
{
    switch (index) {
    case 0:
        return "Text Links";
    case 1:
        return "SWEET text hyperlink System.";
    case 2:
        return "This is the debugging interface for the SWEET text-hyperlink module.";
    default:
        return "";
    }
}

/* Sets the module's debug flags. */
void __cdecl swe_LinkDebugSetFlags(uint flags)
{
    swe_link_debug_flags = flags;
}

/* Returns the module's debug flags. */
uint __cdecl swe_LinkDebugGetFlags(void)
{
    return swe_link_debug_flags;
}
