#include "rs3d_decls.h"

/* add_craft.c: what other modules ask about a player's craft in players: its position, its type, its object
   id and its list of trigger spheres. Apart from that it holds a check of the Naboo starfighter's texture
   file, which the front end makes before the craft is selected; as it passes 0 for the result, the answer is
   always 0. */

/* The common record of a player's craft, for callers that want its position. */
obj_common *__cdecl add_craft_GetPlayerPos(int player)
{
    return &players[player].craft.common;
}

/* The common record of a player's craft, for callers that use it as a whole object. */
obj_common *__cdecl add_craft_GetPlayerCommon(int player)
{
    return &players[player].craft.common;
}

/* The craft type the player is flying. */
int __cdecl add_craft_GetPlayerCraft(int player)
{
    return players[player].craft.craft;
}

/* The trigger-sphere list of the player's craft: id slots up to a 0xffff terminator. */
ushort *__cdecl add_craft_GetPlayerSpheres(int player)
{
    return players[player].craft.spheres;
}

/* The object id of a player's craft. */
ushort __cdecl add_craft_GetPlayerID(int player)
{
    return players[player].craft_id;
}

/* Loads the koelsch_HMT resource (the Naboo starfighter's materials) into a temporary buffer and
   checks its texture table: at most 40 textures, each with a pixel and a name offset that is set,
   aligned and inside the file. Returns result if the table is consistent, else 0. */
int __cdecl add_craft_CheckKoelschHMT(int result)
{
    int ret;
    uint size;
    hmt_file *data;
    int handle;
    uint offset;
    ushort count;
    ushort i;
    hmt_textures *entry;

    ret = 0;
    size = gsys_GetResourceLength(1, "koelsch_HMT");
    data = gsys_malloc(size, 0);
    if (data == NULL) {
        _assert("data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\add_craft\\add_craft.c", 898);
    }
    handle = gsys_LoadResource(game_thread_id, NULL, 1, "koelsch_HMT", 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, size, data);
    gsys_UnloadResource(game_thread_id, handle);

    /* the buffer is not relocated: its pointers are still offsets from the start of the file */
    offset = (uint)data->textures;
    if (offset <= size && (offset & 3) == 0) {
        count = ((hmt_textures *)((uchar *)data + offset))->count;
        if (count <= 40) {
            for (i = 0; i < count && offset < size; i++) {
                /* offset advances by one texture, so tex[0] of entry is texture i */
                entry = (hmt_textures *)((uchar *)data + offset);
                if (entry->tex[0].data[0] == NULL || ((uint)entry->tex[0].data[0] & 3) != 0
                    || (uint)entry->tex[0].data[0] > size) {
                    break;
                }
                if (entry->tex[0].name == NULL || ((uint)entry->tex[0].name & 3) != 0
                    || (uint)entry->tex[0].name > size) {
                    break;
                }
                offset += sizeof(hal_tex_info);
            }
            if (i == count) {
                ret = result;
            }
        }
    }

    gsys_free(data);
    return ret;
}
