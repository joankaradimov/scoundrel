#include "rs3d_decls.h"

/* rect: the arithmetic of rectangles given by x, y, width and height, whose right edge x + width and bottom
   edge y + height lie just outside. The window system, the sprites and the objects of the front end clip
   with it, and the front end's list of dirty rectangles is merged with it. */

/* Writes the smallest rectangle covering both a and b into dst. */
void __cdecl rect_union(bitmap_clip_rect *dst, bitmap_clip_rect *a, bitmap_clip_rect *b)
{
    int right;   /* the larger right edge */
    int left;    /* the smaller left edge: dst's x */
    int bottom;  /* the larger bottom edge */
    int top;     /* the smaller top edge: dst's y */

    /* dst may be a or b: only dst's width is written before the y sums
       are read, and x and y go last, from the locals. */
    right = (a->x + a->width > b->x + b->width) ? a->x + a->width : b->x + b->width;
    left = (a->x < b->x) ? a->x : b->x;
    dst->width = right - left;
    bottom = (a->y + a->height > b->y + b->height) ? a->y + a->height : b->y + b->height;
    top = (a->y < b->y) ? a->y : b->y;
    dst->height = bottom - top;
    dst->x = left;
    dst->y = top;
}

/* Writes the overlap of a and b into dst; returns -1 when it is empty, 0 when it is not. */
int __cdecl rect_intersect(bitmap_clip_rect *dst, bitmap_clip_rect *a, bitmap_clip_rect *b)
{
    int right;   /* the smaller right edge */
    int left;    /* the larger left edge: dst's x */
    int bottom;  /* the smaller bottom edge */
    int top;     /* the larger top edge: dst's y */

    right = (a->x + a->width < b->x + b->width) ? a->x + a->width : b->x + b->width;
    left = (a->x > b->x) ? a->x : b->x;
    dst->width = right - left;
    bottom = (a->y + a->height < b->y + b->height) ? a->y + a->height : b->y + b->height;
    top = (a->y > b->y) ? a->y : b->y;
    dst->height = bottom - top;
    dst->x = left;
    dst->y = top;
    /* dst is written in every case: with no overlap its width or height
       is 0 or less, and the test reads them back from dst. */
    return (dst->width > 0 && dst->height > 0) ? 0 : -1;
}

/* Returns 1 when the point (x, y) lies in the rectangle, its right and bottom edge excluded, else 0. */
int __cdecl rect_contains_point(bitmap_clip_rect *rect, int x, int y)
{
    if (x < rect->x)
        return 0;
    if (y < rect->y)
        return 0;
    if (x >= rect->x + rect->width)
        return 0;
    if (y >= rect->y + rect->height)
        return 0;
    return 1;
}
