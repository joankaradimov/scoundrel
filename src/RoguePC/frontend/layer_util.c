#include "rs3d_decls.h"

/* layer_util.c: pools of 2D layers. A layer_pool lists the layers of a screen in the order of their
   priority, each shown or hidden; once a frame layer_util_LinkVisibleLayers links those that would show
   anything into the list a view draws. The front end's screens and the cutscenes keep their pictures, texts
   and fades in such pools. */

#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif

/* Allocates an empty layer pool with room for num_layers layers. */
layer_pool * __cdecl layer_util_CreatePool(ushort num_layers)
{
    layer_pool *p;

    if (num_layers >= 256) {
        _assert("num_layers < 256", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\layer_util.c", 41);
    }
    p = gsys_malloc(sizeof(layer_pool), 0);
    if (p == NULL) {
        _assert("p", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\layer_util.c", 43);
    }
    p->Items = gsys_malloc(num_layers * sizeof(layer_pool_item), 0);
    if (p->Items == NULL) {
        _assert("p->Items", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\layer_util.c", 45);
    }
    p->NumLayers = 0;
    p->MaxNumLayers = num_layers;
    return p;
}

/* Frees a layer pool and its item array. */
void __cdecl layer_util_DestroyPool(layer_pool *pool)
{
    gsys_free(pool->Items);
    gsys_free(pool);
}

/* Inserts a layer into the pool, hidden, in the order of priority; does nothing if it is already
   there. */
void __cdecl layer_util_AddLayer(layer_pool *pool, layer *l, uchar priority)
{
    byte i;
    byte j;

    if (pool->NumLayers >= pool->MaxNumLayers) {
        _assert("pool->NumLayers < pool->MaxNumLayers",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\layer_util.c", 70);
    }
    for (i = 0; i < pool->NumLayers; i++) {
        if (pool->Items[i].layer == l) {
            return;
        }
    }

    i = 0;
    while (i < pool->NumLayers && pool->Items[i].priority < priority) {
        i++;
    }
    for (j = (byte)pool->NumLayers; j > i; j--) {
        pool->Items[j].layer = pool->Items[j - 1].layer;
        pool->Items[j].priority = pool->Items[j - 1].priority;
        pool->Items[j].visible = pool->Items[j - 1].visible;
    }
    pool->Items[i].layer = l;
    pool->Items[i].priority = priority;
    pool->Items[i].visible = 0;
    pool->NumLayers++;
}

/* Removes a layer from the pool, keeping the order. */
void __cdecl layer_util_RemoveLayer(layer_pool *pool, layer *l)
{
    byte i;
    byte j;

    if (pool->NumLayers != 0) {
        for (i = 0; i < pool->NumLayers; i++) {
            if (pool->Items[i].layer == l) {
                break;
            }
        }
        if (i != pool->NumLayers) {
            for (j = i; j < pool->NumLayers - 1; j++) {
                pool->Items[j].layer = pool->Items[j + 1].layer;
                pool->Items[j].priority = pool->Items[j + 1].priority;
                pool->Items[j].visible = pool->Items[j + 1].visible;
            }
        }
        /* note: the count drops even when the layer was not in the pool */
        pool->NumLayers--;
    }
}

/* Shows or hides a layer of the pool. */
void __cdecl layer_util_SetLayerVisible(layer_pool *pool, layer *l, uchar visible)
{
    byte i;

    for (i = 0; i < pool->NumLayers; i++) {
        if (pool->Items[i].layer == l) {
            pool->Items[i].visible = visible;
            return;
        }
    }
}

/* Returns the layer's visible flag, or 0 when it is not in the pool. */
uchar __cdecl layer_util_IsLayerVisible(layer_pool *pool, layer *l)
{
    byte i;

    for (i = 0; i < pool->NumLayers; i++) {
        if (pool->Items[i].layer == l) {
            return pool->Items[i].visible;
        }
    }
    return 0;
}

/* Moves a layer of the pool to a new priority, keeping its visible flag. */
void __cdecl layer_util_SetLayerPriority(layer_pool *pool, layer *l, uchar priority)
{
    byte i;
    uchar visible;

    for (i = 0; i < pool->NumLayers; i++) {
        if (pool->Items[i].layer == l) {
            visible = pool->Items[i].visible;
            layer_util_RemoveLayer(pool, l);
            layer_util_AddLayer(pool, l, priority);
            layer_util_SetLayerVisible(pool, l, visible);
            return;
        }
    }
}

/* Links the pool's drawable layers (visible, not empty, not fully transparent) in the order of
   priority through their next and prev members, and returns the first, or NULL. */
layer * __cdecl layer_util_LinkVisibleLayers(layer_pool *pool)
{
    layer **layers;
    layer *l;
    byte count;
    byte i;

    layers = gsys_malloc(256 * sizeof(layer *), 0);
    if (layers == NULL) {
        _assert("layers", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\layer_util.c", 188);
    }
    count = 0;
    layers[count] = NULL;
    for (i = 0; i < pool->NumLayers; i++) {
        if (pool->Items[i].visible != 0) {
            l = pool->Items[i].layer;
            if ((l->flags & LAYER_TRANSLUCENT) != 0 && l->a == 0) {
                continue;
            }
            if (l->width == 0 || l->height == 0) {
                continue;
            }
            layers[count] = pool->Items[i].layer;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        layers[i]->prev = i == 0 ? NULL : layers[i - 1];
        layers[i]->next = i == count - 1 ? NULL : layers[i + 1];
    }
    l = layers[0];
    gsys_free(layers);
    return l;
}
