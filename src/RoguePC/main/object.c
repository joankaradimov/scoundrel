#include "rs3d_decls.h"

/* object.c (main): the 3D models of the game: loading them, finding them by name and drawing them. A model
   comes as two files, an _HMT with its materials and textures and an _HOB with the objects themselves, which
   go into the directory object_odir. What is drawn is an instance of such an object: it has its own nodes,
   one for each part, and so its own pose, but shares the meshes, so that a change to a mesh's format shows
   in every instance; only object_CreateInstanceCopy gives an instance a mesh of its own. A part, a named
   mesh (hob_snode) and a point group, a set of places on the model such as those of its guns, are each found
   by name. A simple object has one part and one mesh, and its instances come from a pool of 96 as long as
   that has room. */

#ifndef OBJECT_C_FILE
#define OBJECT_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\object.c"
#endif

#ifndef ODIR_END
#define ODIR_END 0xffff /* no further entry of object_odir */
#endif

/* hob_object.flags */
#ifndef HOB_OBJECT_SIMPLE
#define HOB_OBJECT_SIMPLE 0x1 /* one part with one mesh */
#endif
#ifndef HOB_OBJECT_CACHED
#define HOB_OBJECT_CACHED 0x2 /* its meshes were compiled when it was loaded */
#endif
#ifndef HOB_OBJECT_FORMAT_PHASE
#define HOB_OBJECT_FORMAT_PHASE 0x10 /* which of the two format masks was set last */
#endif

/* object_inst.flags */
#ifndef OBJECT_INST_EXTERNAL
#define OBJECT_INST_EXTERNAL 0x1 /* object_FreeInstance leaves the block alone, unless OBJECT_INST_OWN_MESH is set too */
#endif
#ifndef OBJECT_INST_POOLED
#define OBJECT_INST_POOLED 0x4 /* a block of simple_blocks */
#endif
#ifndef OBJECT_INST_ALTERNATE_FORMAT
#define OBJECT_INST_ALTERNATE_FORMAT 0x8 /* drawing it sets one of two format masks on the object's meshes, in turn */
#endif
#ifndef OBJECT_INST_KEEP_SPHERE
#define OBJECT_INST_KEEP_SPHERE 0x20 /* its bounding-sphere slot is given back only by object_FreeInstance */
#endif
#ifndef OBJECT_INST_EVEN_FRAMES
#define OBJECT_INST_EVEN_FRAMES 0x80 /* its visibility is tested on even frames; even_frame_inst_count counts it */
#endif
#ifndef OBJECT_INST_ODD_FRAMES
#define OBJECT_INST_ODD_FRAMES 0x100 /* its visibility is tested on odd frames; odd_frame_inst_count counts it */
#endif
#ifndef OBJECT_INST_VISIBLE
#define OBJECT_INST_VISIBLE 0x200 /* the result of object_DrawInstance's last test */
#endif
#ifndef OBJECT_INST_OWN_MESH
#define OBJECT_INST_OWN_MESH 0x1000 /* holds a copy of the mesh and no reference on the object */
#endif

#ifndef HAL_MESH_INSTANCE
#define HAL_MESH_INSTANCE 0x4 /* draws the mesh instance_of */
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8 /* compile into the mesh's own list */
#endif
#ifndef HAL_MESH_CACHED
#define HAL_MESH_CACHED 0x10 /* that list is built */
#endif

#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif

#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif

/* the mode of a face, its second dword: its size and the offset of its colors, both in dwords */
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif
#ifndef HAL_FACE_MODE_COLORS
#define HAL_FACE_MODE_COLORS 0x3f000
#endif

/* hob_tnode.flags: the parts of the template transform the node has */
#ifndef HOB_TNODE_PIVOT
#define HOB_TNODE_PIVOT 0x1
#endif
#ifndef HOB_TNODE_SCALE
#define HOB_TNODE_SCALE 0x2
#endif
#ifndef HOB_TNODE_ROTATION
#define HOB_TNODE_ROTATION 0x4
#endif
#ifndef HOB_TNODE_OFFSET
#define HOB_TNODE_OFFSET 0x8
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_DYNAMIC
#define HAL_MESH_DYNAMIC 0x20 /* compile it again when it is drawn */
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif

#ifndef OBJECT_ANY_MATERIAL
#define OBJECT_ANY_MATERIAL 0xffff
#endif

/* Empties the object directory and its hash, fills the stack of free bound-sphere slots with the
   numbers 1 to 128, clears the even- and odd-frame counts and allocates the pool of 96 simple
   instances. */
void __cdecl object_Init(void)
{
    int i;

    for (i = 0; i < 96; i++) {
        object_odir[i].next = (ushort)(i + 1);
    }
    object_odir[95].next = ODIR_END;
    for (i = 0; i < 25; i++) {
        object_odir_hash[i] = ODIR_END;
    }
    for (i = 0; i < 128; i++) {
        bound_sphere_free[i] = (uchar)(i + 1);
    }
    bound_sphere_free_count = 127;
    object_odir_free = 0;
    even_frame_inst_count = odd_frame_inst_count = 0;

    simple_blocks = gsys_malloc(96 * sizeof(object_simple_inst), 0);
    if (simple_blocks == NULL) {
        _assert("simple_blocks != NULL", OBJECT_C_FILE, 135);
    }
    for (i = 0; i < 96; i++) {
        simple_free[i] = (uchar)i;
    }
    simple_free_count = 96;
    simple_used_count = 0;
}

/* Frees the loaded HOB files and empties the 25 hash chains. The entries do not go back to the
   directory's free list: object_Init builds that again. */
void __cdecl object_FreePackages(void)
{
    int bucket;
    int entry;

    for (bucket = 0; bucket < 25; bucket++) {
        while ((entry = object_odir_hash[bucket]) != ODIR_END) {
            if (object_odir[entry].opkg != NULL) {
                gsys_free(object_odir[entry].opkg);
            }
            object_odir_hash[bucket] = object_odir[entry].next;
        }
    }
}

/* Calls hal_Cache on every mesh of the node, its following siblings and all their children, except
   the object's named meshes, those listed in snodes; an entry without a mesh ends that list. */
void __cdecl object_CacheNodeMeshes(hal_node *node, hob_snode *snodes)
{
    hal_mesh *mesh;
    int i;

    for (; node != NULL; node = node->next) {
        if (node->meshes != NULL) {
            for (mesh = node->meshes; mesh != NULL; mesh = mesh->next) {
                for (i = 0; snodes[i].fn != NULL; i++) {
                    if (mesh == snodes[i].fn) {
                        break;
                    }
                }
                if (snodes[i].fn == NULL) {
                    hal_Cache(mesh, NULL, NULL);
                }
            }
        }
        if (node->child != NULL) {
            object_CacheNodeMeshes(node->child, snodes);
        }
    }
}

/* Loads "<name>_HMT", creates its materials and frees it, then loads "<name>_HOB", turns the file
   offsets in it into pointers and enters each of its objects in the object directory. When
   opkg_variant is above 0, the files whose last path part starts with that digit in place of its
   first letter are taken, if there is such an _HMT. Bit 1 of flags halves the textures, bit 2 with
   it halves them once more. Unless scale is NULL (or name is "koelsch"), the face colours are
   multiplied by its three factors; set_bits are set in the format of every mesh. An _HMT without
   materials ends the load: the _HOB is not read then. */
void __cdecl object_LoadHMTAndHOB(char *name, float *scale, ushort flags, uint set_bits)
{
    char res_name[80];
    hmt_file *omat;
    hmt_textures *textures = NULL;
    hob_file *opkg;
    hob_file *packed;
    hob_object *obj;
    hob_part_table *part_table;
    hob_mesh_list *mesh_list;
    hob_snode *snodes;
    ushort *mat_list;
    char *base_name;
    int variant = opkg_variant;
    int saved_file = game_resource_file;
    bool cache = false; /* note: never set, so the caching below does not run */
    uint len;
    int handle;
    int base;
    int data_base;
    int i;
    int j;
    int k;
    int n;

    sprintf(res_name, "%s_HMT", name);
    if (variant > 0) {
        base_name = res_name;
        for (i = 0; res_name[i] != '\0'; i++) {
            if (res_name[i] == '/') {
                base_name = &res_name[i + 1];
            }
        }
        *base_name = (char)(variant + '0');
        if (gsys_ProbeResource(game_resource_file, res_name) != 1) {
            sprintf(res_name, "%s_HMT", name);
            variant = 0;
        }
    }
    if (strstr(res_name, "koelsch") != NULL || strstr(res_name, "kolsch") != NULL) {
        game_resource_file = 1;
    }

    len = gsys_GetResourceLength(game_resource_file, res_name);
    omat = gsys_malloc(len, 0);
    if (omat == NULL) {
        _assert("omat != NULL", OBJECT_C_FILE, 276);
    }
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, len, omat);
    gsys_UnloadResource(game_thread_id, handle);

    if (strcmp(name, "koelsch") == 0) {
        scale = NULL;
    }

    if (omat->textures != NULL) {
        textures = (void *)((int)omat + (int)omat->textures);
        omat->textures = textures;
        for (i = 0; i < textures->count; i++) {
            if (textures->tex[i].data[8] != NULL) {
                textures->tex[i].data[8] = (void *)((int)textures->tex[i].data[8] + (int)omat);
            }
            if (textures->tex[i].name != NULL) {
                textures->tex[i].name = (void *)((int)textures->tex[i].name + (int)omat);
            }
            for (n = 0; n < 8; n++) {
                if (textures->tex[i].data[n] != NULL) {
                    textures->tex[i].data[n] = (void *)((int)textures->tex[i].data[n] + (int)omat);
                }
            }
            if (flags & 0x2) {
                downscale_HalveTexture(&textures->tex[i]);
                if (flags & 0x4) {
                    downscale_HalveTexture(&textures->tex[i]);
                }
            }
        }
    }

    if (omat->material_count <= 0) {
        /* note: omat is not freed here */
        game_resource_file = saved_file;
        return;
    }

    mat_list = gsys_malloc(omat->material_count * sizeof(ushort), 0);
    if (mat_list == NULL) {
        _assert("mat_list != NULL", OBJECT_C_FILE, 335);
    }
    for (i = 0; i < omat->material_count; i++) {
        if (omat->materials[i].flags & HAL_MATERIAL_TEXTURED) {
            mat_list[i] = hal_CreateMaterial(&omat->materials[i],
                                             &textures->tex[omat->materials[i].tex_id], false);
        } else {
            mat_list[i] = hal_CreateMaterial(&omat->materials[i], NULL, false);
        }
    }
    gsys_free(omat);

    sprintf(res_name, "%s_HOB", name);
    if (variant > 0) {
        /* it was above 0 at the start too, where base_name was set */
        *base_name = (char)(variant + '0');
    }
    len = gsys_GetResourceLength(game_resource_file, res_name);
    opkg = gsys_malloc(len, cache ? 0x104 : 0x100);
    if (opkg == NULL) {
        opkg = gsys_malloc(len, 0x100);
    }
    if (opkg == NULL) {
        _assert("opkg != NULL", OBJECT_C_FILE, 367);
    }
    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, handle, 0, len, opkg);
    gsys_UnloadResource(game_thread_id, handle);

    data_base = (int)opkg;
    base = data_base;
    if (cache) {
        /* only the part in front of the mesh data is kept, which has the named meshes' data in it;
           the other meshes' data stay in the block freed at the end */
        packed = opkg;
        opkg = gsys_malloc(packed->mesh_data_offset + 4, 0x100);
        if (opkg == NULL) {
            _assert("opkg != NULL", OBJECT_C_FILE, 381);
        }
        gsys_memcpy(opkg, packed, packed->mesh_data_offset + 4);
        data_base = base;
        base = (int)opkg;
    }

    for (i = 0; i < opkg->object_count; i++) {
        obj = &opkg->objects[i];
        obj->flags = HOB_OBJECT_SIMPLE;
        obj->ref_count = 0;
        obj->format_frame = game_frame_count;
        obj->part_names = (void *)((int)obj->part_names + base);
        snodes = (void *)((int)obj->snodes + base);
        obj->snodes = snodes;
        for (k = 0; snodes[k].fn != NULL; k++) {
            snodes[k].fn = (void *)((int)snodes[k].fn + base);
        }
        obj->points = (void *)((int)obj->points + base);
        obj->collide_shapes = (void *)((int)obj->collide_shapes + base);
        if (obj->root != NULL) {
            obj->root = (void *)((int)obj->root + base);
        }
        if (obj->part_table != NULL) {
            part_table = (void *)((int)obj->part_table + base);
            obj->part_table = part_table;
            for (j = 0; j < part_table->part_count; j++) {
                part_table->parts[j].part = (void *)((int)part_table->parts[j].part + base);
            }
            if (part_table->part_count != 1 || part_table->mesh_count != 1) {
                obj->flags &= ~HOB_OBJECT_SIMPLE;
            }
        }

        /* list 0 holds the meshes of the node tree, which object_RelocateNodes relocates */
        for (k = 0; k < 4; k++) {
            if (obj->mesh_lists[k] != NULL) {
                mesh_list = (void *)((int)obj->mesh_lists[k] + base);
                obj->mesh_lists[k] = mesh_list;
                for (n = j = 0; n < mesh_list->part_count; n++, j++) {
                    for (; mesh_list->meshes[j] != NULL; j++) {
                        mesh_list->meshes[j] = (void *)((int)mesh_list->meshes[j] + base);
                        if (k > 0) {
                            mesh_list->meshes[j]->next = NULL;
                            object_RelocateMeshes(mesh_list->meshes[j], base, data_base, mat_list,
                                                  snodes);
                            if (scale != NULL) {
                                object_ScaleFaceColors(mesh_list->meshes[j], scale);
                            }
                            if (set_bits != 0) {
                                object_SetMeshListFormat(mesh_list->meshes[j], set_bits, 0);
                            }
                        }
                    }
                }
            }
        }
        object_RelocateNodes((hob_tnode *)obj->root, base, data_base, mat_list, snodes);
        if (set_bits != 0) {
            object_SetNodeMeshFormat(obj->root, set_bits, 0);
        }
        if (scale != NULL) {
            object_ScaleNodeFaceColors(obj->root, scale);
        }

        if (cache) {
            object_CacheNodeMeshes(obj->root, snodes);
            for (k = 1; k < 4; k++) {
                if (obj->mesh_lists[k] != NULL) {
                    mesh_list = obj->mesh_lists[k];
                    for (n = j = 0; n < mesh_list->part_count; n++, j++) {
                        for (; mesh_list->meshes[j] != NULL; j++) {
                            hal_Cache(mesh_list->meshes[j], NULL, NULL);
                        }
                    }
                }
            }
            obj->ref_count = 1;
            obj->flags |= HOB_OBJECT_CACHED;
        }

        n = 0;
        for (j = 0; j < 16 && obj->name[j] != '\0'; j++) {
            n += obj->name[j];
        }
        n %= 25;
        j = object_odir_free;
        if (j == ODIR_END) {
            _assert("j != ODIR_END", OBJECT_C_FILE, 501);
        }
        object_odir_free = object_odir[j].next;
        object_odir[j].next = object_odir_hash[n];
        object_odir_hash[n] = (ushort)j;
        object_odir[j].obj = obj;
        object_odir[j].opkg = i ? NULL : opkg; /* the file's first object holds the block to free */
    }

    if (cache) {
        gsys_free(packed);
    }
    gsys_free(mat_list);
    game_resource_file = saved_file;
}

/* Returns whether the object directory has an object of that name. */
bool __cdecl object_IsLoaded(char *name)
{
    char *obj_name;
    int i;
    int j;

    j = 0;
    for (i = 0; name[i] != '\0'; i++) {
        j += name[i];
    }
    for (i = object_odir_hash[j % 25]; i != ODIR_END; i = object_odir[i].next) {
        obj_name = object_odir[i].obj->name;
        for (j = 0; j < 16 && name[j] != '\0' && name[j] == obj_name[j]; j++) {
        }
        /* note: after 16 equal characters this compares the 17th, past the object's name */
        if (name[j] == obj_name[j]) {
            break;
        }
    }
    return i != ODIR_END;
}

/* Creates an instance of the named object, with nodes for all of its parts and mesh headers that
   refer to the meshes of its first list, and counts a reference on the object. A simple object
   takes a block of the simple pool while there is one, any other instance a block of its own;
   object_FreeInstance releases both. Returns NULL when no object of that name is loaded. */
object_inst *__cdecl object_CreateInstance(char *name)
{
    object_inst *inst;
    hob_part_table *part_table;
    hob_tnode *part;
    hal_node *parts;
    hal_mesh **list;
    hal_mesh *mesh;
    hal_mesh *prev;
    char *obj_name;
    uint links;
    int i;
    int j;

    j = 0;
    for (i = 0; name[i] != '\0'; i++) {
        j += name[i];
    }
    for (i = object_odir_hash[j % 25]; i != ODIR_END; i = object_odir[i].next) {
        obj_name = object_odir[i].obj->name;
        for (j = 0; j < 16 && name[j] != '\0' && name[j] == obj_name[j]; j++) {
        }
        if (name[j] == obj_name[j]) {
            break;
        }
    }
    if (i == ODIR_END) {
        return NULL;
    }

    part_table = object_odir[i].obj->part_table;
    list = object_odir[i].obj->mesh_lists[0]->meshes;
    if ((object_odir[i].obj->flags & HOB_OBJECT_SIMPLE) && simple_free_count > 0) {
        simple_free_count--;
        inst = &simple_blocks[simple_free[simple_free_count]].inst;
        inst->flags = OBJECT_INST_POOLED;
        simple_used_count++;
    } else {
        inst = gsys_malloc(sizeof(object_inst) - sizeof(hal_node)
                               + part_table->part_count * sizeof(hal_node)
                               + part_table->mesh_count * sizeof(hal_mesh),
                           0);
        if (inst == NULL) {
            _assert("inst != NULL", OBJECT_C_FILE, 598);
        }
        inst->flags = 0;
    }
    parts = inst->parts;
    object_odir[i].obj->ref_count++;
    inst->obj = object_odir[i].obj;
    inst->lod_dists = NULL;
    inst->lod = 0;
    inst->slot = 0;

    /* the mesh headers follow the part nodes */
    mesh = (hal_mesh *)(parts + part_table->part_count);
    for (i = 0; i < part_table->mesh_count; i++) {
        mesh[i].format = HAL_MESH_INSTANCE;
        hal_InitMesh(&mesh[i]);
    }

    for (j = 0; j < part_table->part_count; j++, list++) {
        /* four part numbers of 6 bits, counted from 1, 0 for none */
        links = part_table->parts[j].links;
        parts[j].next = (links & 0x3f000000) ? &parts[((links >> 24) & 0x3f) - 1] : NULL;
        parts[j].prev = (links & 0xfc0000) ? &parts[((links >> 18) & 0x3f) - 1] : NULL;
        parts[j].parent = (links & 0x3f000) ? &parts[((links >> 12) & 0x3f) - 1] : NULL;
        parts[j].child = (links & 0xfc0) ? &parts[((links >> 6) & 0x3f) - 1] : NULL;
        part = part_table->parts[j].part;
        parts[j].field_0x14 = part->node.field_0x14;
        parts[j].sfx_flags = part->node.sfx_flags;
        gsys_memcpy(&parts[j].matrix, &part->node.matrix, sizeof(hal_matrix));
        if (*list != NULL) {
            parts[j].meshes = mesh;
            prev = NULL;
            do {
                mesh->next = list[1] != NULL ? mesh + 1 : NULL;
                mesh->prev = prev;
                mesh->instance_of = *list;
                mesh->format = HAL_MESH_INSTANCE;
                prev = mesh;
                mesh++;
                list++;
            } while (*list != NULL);
        } else {
            parts[j].meshes = NULL;
        }
    }
    return inst;
}

/* Makes inst a one-part instance of obj that draws the first mesh of its first list, and counts a
   reference on obj. A NULL inst has a block allocated for it, which object_FreeInstance does not
   free. The part's matrix is left as it is. */
object_simple_inst *__cdecl object_InitSimpleInstance(hob_object *obj, object_simple_inst *inst)
{
    object_simple_inst *in = inst;

    if (in == NULL) {
        in = gsys_malloc(sizeof(object_simple_inst), 0);
        if (in == NULL) {
            _assert("in != NULL", OBJECT_C_FILE, 680);
        }
    }
    in->inst.obj = obj;
    obj->ref_count++;
    in->inst.lod_dists = NULL;
    in->inst.flags = OBJECT_INST_EXTERNAL;
    in->inst.lod = 0;
    in->inst.slot = 0;
    in->inst.parts[0].child = NULL;
    in->inst.parts[0].parent = NULL;
    in->inst.parts[0].next = NULL;
    in->inst.parts[0].prev = NULL;
    in->inst.parts[0].meshes = &in->mesh;
    in->inst.parts[0].field_0x14 = 0;
    in->mesh.prev = NULL;
    in->mesh.next = NULL;
    in->mesh.instance_of = obj->mesh_lists[0]->meshes[0];
    in->mesh.format = HAL_MESH_INSTANCE;
    hal_InitMesh(&in->mesh);
    return in;
}

/* Creates a one-part instance of the named object that has a copy of the first mesh of its first
   list, faces included, so that it can be changed alone (object_TintInstance). Only the first prim
   group's pointers are moved to the copy; the part's matrix is not set, and the object's reference
   count stays as it is. Returns NULL when no object of that name is loaded. */
object_simple_inst *__cdecl object_CreateInstanceCopy(char *name)
{
    object_simple_inst *in;
    hal_mesh *src;
    char *obj_name;
    int i;
    int j;

    j = 0;
    for (i = 0; name[i] != '\0'; i++) {
        j += name[i];
    }
    for (i = object_odir_hash[j % 25]; i != ODIR_END; i = object_odir[i].next) {
        obj_name = object_odir[i].obj->name;
        for (j = 0; j < 16 && name[j] != '\0' && name[j] == obj_name[j]; j++) {
        }
        if (name[j] == obj_name[j]) {
            break;
        }
    }
    if (i == ODIR_END) {
        return NULL;
    }

    /* the dword in front of a mesh is the size of the mesh with its data */
    src = object_odir[i].obj->mesh_lists[0]->meshes[0];
    in = gsys_malloc(sizeof(object_inst) + ((uint *)src)[-1], 0);
    if (in == NULL) {
        _assert("in != NULL", OBJECT_C_FILE, 734);
    }
    gsys_memcpy(&in->mesh, src, ((uint *)src)[-1]);
    in->inst.obj = object_odir[i].obj;
    in->inst.lod_dists = NULL;
    in->inst.flags = OBJECT_INST_OWN_MESH | OBJECT_INST_EXTERNAL;
    in->inst.lod = 0;
    in->inst.slot = 0;
    in->inst.parts[0].child = NULL;
    in->inst.parts[0].parent = NULL;
    in->inst.parts[0].next = NULL;
    in->inst.parts[0].prev = NULL;
    in->inst.parts[0].meshes = &in->mesh;
    in->inst.parts[0].field_0x14 = 0;
    in->mesh.prev = NULL;
    in->mesh.next = NULL;
    in->mesh.format &= ~HAL_MESH_CACHE;
    in->mesh.list.face = (void *)((int)&in->mesh + ((int)in->mesh.list.face - (int)src));
    in->mesh.list.face->faces =
        (void *)((int)&in->mesh + ((int)in->mesh.list.face->faces - (int)src));
    hal_InitMesh(&in->mesh);
    return in;
}

/* Colours the first prim group of an instance made by object_CreateInstanceCopy: each face colour
   of the object's own mesh, multiplied by the tint, channel by channel (255 leaves one as
   it is), is stored in the instance's mesh. */
void __cdecl object_TintInstance(object_inst *inst, hal_rgba *rgba)
{
    int r = (rgba->r << 8) / 255;
    int g = (rgba->g << 8) / 255;
    int b = (rgba->b << 8) / 255;
    int a = (rgba->a << 8) / 255;
    uint *dst = inst->parts[0].meshes->list.face->faces;
    uint *src = inst->obj->root->meshes->list.face->faces;
    hal_rgba *dst_color;
    hal_rgba *src_color;
    uint offs;
    int n;

    for (n = inst->parts[0].meshes->list.face->face_num; n > 0; n--) {
        /* a face's second dword holds, in dwords, where its colours start and how long it is */
        offs = (dst[1] & HAL_FACE_MODE_COLORS) >> 10;
        dst_color = (void *)((uchar *)dst + offs);
        src_color = (void *)((uchar *)src + offs);
        dst_color[0].r = (uchar)((src_color[0].r * r) >> 8);
        dst_color[0].g = (uchar)((src_color[0].g * g) >> 8);
        dst_color[0].b = (uchar)((src_color[0].b * b) >> 8);
        dst_color[0].a = (uchar)((src_color[0].a * a) >> 8);
        if (dst[0] & HAL_FACE_VERTEX_COLORS) {
            dst_color[1].r = (uchar)((src_color[1].r * r) >> 8);
            dst_color[1].g = (uchar)((src_color[1].g * g) >> 8);
            dst_color[1].b = (uchar)((src_color[1].b * b) >> 8);
            dst_color[1].a = (uchar)((src_color[1].a * a) >> 8);
            dst_color[2].r = (uchar)((src_color[2].r * r) >> 8);
            dst_color[2].g = (uchar)((src_color[2].g * g) >> 8);
            dst_color[2].b = (uchar)((src_color[2].b * b) >> 8);
            dst_color[2].a = (uchar)((src_color[2].a * a) >> 8);
            if (dst[0] & HAL_FACE_QUAD) {
                /* note: the fourth corner takes the first corner's colour, not its own */
                dst_color[3].r = (uchar)((src_color[0].r * r) >> 8);
                dst_color[3].g = (uchar)((src_color[0].g * g) >> 8);
                dst_color[3].b = (uchar)((src_color[0].b * b) >> 8);
                dst_color[3].a = (uchar)((src_color[0].a * a) >> 8);
            }
        }
        offs = (dst[1] & HAL_FACE_MODE_SIZE) >> 22;
        dst = (void *)((uchar *)dst + offs);
        src = (void *)((uchar *)src + offs);
    }
}

/* Releases an instance: drops its reference on the object (one with its own mesh has none) and
   uncaches the object's meshes with the last one, gives its bound-sphere slot back, takes it out of
   the even- or odd-frame count, and returns its block to the simple pool or frees it. A block set
   up by object_InitSimpleInstance stays the caller's. */
void __cdecl object_FreeInstance(object_inst *inst)
{
    hob_object *obj = inst->obj;

    if (!(inst->flags & OBJECT_INST_OWN_MESH)) {
        obj->ref_count--;
        if (obj->ref_count == 0) {
            object_UncacheMeshLists(obj);
        }
    }
    if (inst->slot != 0) {
        bound_sphere_free_count++;
        bound_sphere_free[bound_sphere_free_count] = inst->slot;
    }
    if (inst->flags & OBJECT_INST_EVEN_FRAMES) {
        even_frame_inst_count--;
    }
    if (inst->flags & OBJECT_INST_ODD_FRAMES) {
        odd_frame_inst_count--;
    }
    if (inst->flags & OBJECT_INST_POOLED) {
        simple_free[simple_free_count] =
            (uchar)(((uint)inst - (uint)simple_blocks) / sizeof(object_simple_inst));
        simple_free_count++;
        simple_used_count--;
    } else if (!(inst->flags & OBJECT_INST_EXTERNAL) || (inst->flags & OBJECT_INST_OWN_MESH)) {
        gsys_free(inst);
    }
}

/* Uncaches every cached mesh in the object's mesh lists, up to the first list it does not have, and
   marks each to be cached again when it is next drawn. */
void __cdecl object_UncacheMeshLists(hob_object *obj)
{
    hal_mesh **cur;
    hal_mesh *mesh;
    int i;
    int n;

    for (i = 0; i < 4; i++) {
        if (obj->mesh_lists[i] == NULL) {
            break;
        }
        cur = obj->mesh_lists[i]->meshes;
        for (n = obj->mesh_lists[i]->part_count; n > 0; n--, cur++) {
            while ((mesh = *cur) != NULL) {
                if (mesh->format & HAL_MESH_CACHED) {
                    hal_Uncache(mesh);
                    mesh->format |= HAL_MESH_CACHE;
                }
                cur++;
            }
        }
    }
}

/* Uncaches the mesh lists of the instance's object or, when inst is NULL, of every object in the
   directory but those whose meshes were cached when they were loaded. */
void __cdecl object_UncacheObjects(object_inst *inst)
{
    int bucket;
    int entry;

    if (inst == NULL) {
        for (bucket = 0; bucket < 25; bucket++) {
            for (entry = object_odir_hash[bucket]; entry != ODIR_END;
                 entry = object_odir[entry].next) {
                if (!(object_odir[entry].obj->flags & HOB_OBJECT_CACHED)) {
                    object_UncacheMeshLists(object_odir[entry].obj);
                }
            }
        }
    } else {
        object_UncacheMeshLists(inst->obj);
    }
}

/* Returns the loaded object of that name when it is a simple one (one part, one mesh), as
   object_InitSimpleInstance needs it; NULL for any other object or when none has the name. */
hob_object *__cdecl object_FindObject(char *name)
{
    char *obj_name;
    int i;
    int j;

    j = 0;
    for (i = 0; name[i] != '\0'; i++) {
        j += name[i];
    }
    for (i = object_odir_hash[j % 25]; i != ODIR_END; i = object_odir[i].next) {
        obj_name = object_odir[i].obj->name;
        for (j = 0; j < 16 && name[j] != '\0' && name[j] == obj_name[j]; j++) {
        }
        if (name[j] == obj_name[j]) {
            break;
        }
    }
    if (i != ODIR_END && (object_odir[i].obj->flags & HOB_OBJECT_SIMPLE)) {
        return object_odir[i].obj;
    }
    return NULL;
}

/* Makes the instance draw the object's mesh list `lod`: links its mesh headers, which follow its
   part nodes, into one chain per part, each referring to a mesh of that list, and records the
   level. Nothing happens when the object has no such list or the list has more meshes than the
   part table says, which is how many headers the instance has. */
void __cdecl object_SetInstanceLod(object_inst *inst, int lod)
{
    hob_object *obj = inst->obj;
    hob_mesh_list *mesh_list = obj->mesh_lists[lod];
    hal_mesh **list;
    hal_mesh *mesh;
    hal_mesh *prev;
    hal_node *part;
    int part_count;
    int i;

    if (mesh_list == NULL || mesh_list->mesh_count > obj->part_table->mesh_count) {
        return;
    }
    mesh = (hal_mesh *)(inst->parts + obj->part_table->part_count);
    part = inst->parts;
    part_count = obj->part_table->part_count;
    list = mesh_list->meshes;
    for (i = 0; i < part_count; i++, part++, list++) {
        if (*list != NULL) {
            part->meshes = mesh;
            prev = NULL;
            do {
                mesh->next = list[1] != NULL ? mesh + 1 : NULL;
                mesh->prev = prev;
                mesh->instance_of = *list;
                prev = mesh;
                mesh++;
                list++;
            } while (*list != NULL);
        } else {
            part->meshes = NULL;
        }
    }
    inst->lod = (uchar)lod;
}

/* the face after this one: faces differ in size */
#define NEXT_FACE(face) ((hal_quad *)((char *)(face) + (((face)->mode & HAL_FACE_MODE_SIZE) >> 22)))

/* the point group after this one, which starts where this one's points end */
#define NEXT_POINT_GROUP(group) ((hob_point_group *)&(group)->points[(group)->count])

#define CLAMP_COLOR(value) ((value) < 0.0f ? 0.0f : (value) >= 256.0f ? 255.0f : (value))

/* Not in the original, which takes the distances as they are. Returns by how much the distances at which a model changes
   to a coarser one are multiplied: the screen's height in units of 480 lines, so that a model changes at the same number
   of pixels at every size. The coarsest models have no textures and look flat on a large screen. */
float __cdecl object_GetLodDistScale(void)
{
    return hal_display_height > 480 ? hal_display_height / 480.0f : 1.0f;
}

/* Links the instance's first node into the view's render list when the sphere around center is in
   the view, and returns whether it did. Each instance is tested on every other frame only, in the
   set of the even or of the odd frames, which are filled evenly, and keeps the result in between;
   a test that passes also picks the level of detail from the depth. While a cutscene plays it is
   tested on every frame, and the level stays. Gives the bounding-sphere slot back first, unless
   the instance keeps it. */
int __cdecl object_DrawInstance(hal_view *view, object_inst *inst, hal_vec3 *center, float radius)
{
    int lod;
    float *lod_dist_tab;
    float depth; /* set by each test that makes lod 0, and read only then */
    hob_object *obj;

    lod = -1;
    obj = inst->obj;
    if (inst->slot != 0 && (inst->flags & OBJECT_INST_KEEP_SPHERE) == 0) {
        bound_sphere_free_count++;
        bound_sphere_free[bound_sphere_free_count] = inst->slot;
        inst->slot = 0;
    }

    if (!cutscene_playing) {
        if ((game_frame_count & 1) != 0 && (inst->flags & OBJECT_INST_EVEN_FRAMES) == 0) {
            if ((inst->flags & (OBJECT_INST_EVEN_FRAMES | OBJECT_INST_ODD_FRAMES)) == 0) {
                if (even_frame_inst_count < odd_frame_inst_count) {
                    inst->flags |= OBJECT_INST_EVEN_FRAMES;
                    even_frame_inst_count++;
                } else {
                    inst->flags |= OBJECT_INST_ODD_FRAMES;
                    odd_frame_inst_count++;
                }
            }
            if (!hal_IsSphereVisible(view, NULL, center, radius, &depth)) {
                inst->flags &= ~OBJECT_INST_VISIBLE;
                return 0;
            }
            inst->flags |= OBJECT_INST_VISIBLE;
            lod = 0;
        } else if ((game_frame_count & 1) == 0 && (inst->flags & OBJECT_INST_ODD_FRAMES) == 0) {
            if ((inst->flags & (OBJECT_INST_EVEN_FRAMES | OBJECT_INST_ODD_FRAMES)) == 0) {
                if (even_frame_inst_count < odd_frame_inst_count) {
                    inst->flags |= OBJECT_INST_EVEN_FRAMES;
                    even_frame_inst_count++;
                } else {
                    inst->flags |= OBJECT_INST_ODD_FRAMES;
                    odd_frame_inst_count++;
                }
            }
            if (!hal_IsSphereVisible(view, NULL, center, radius, &depth)) {
                inst->flags &= ~OBJECT_INST_VISIBLE;
                return 0;
            }
            inst->flags |= OBJECT_INST_VISIBLE;
            lod = 0;
        }
    } else {
        if (hal_IsSphereVisible(view, NULL, center, radius, &depth))
            inst->flags |= OBJECT_INST_VISIBLE;
        else
            inst->flags &= ~OBJECT_INST_VISIBLE;
    }

    if ((inst->flags & OBJECT_INST_VISIBLE) == 0)
        return 0;

    if (obj->mesh_lists[1] != NULL && lod == 0) {
        lod_dist_tab = inst->lod_dists;
        if (lod_dist_tab == NULL)
            lod_dist_tab = lod_dists;
        /* note: at lod 3 the test reads mesh_lists[4], one past the array, which is part_names */
        for (lod = 0; lod < 4; lod++) {
            if (obj->mesh_lists[lod + 1] == NULL)
                break;
            if (lod_dist_tab[lod] * object_GetLodDistScale() > depth) /* the original does not scale it */
                break;
        }
        if (lod != inst->lod)
            object_SetInstanceLod(inst, lod);
    }

    if ((inst->flags & OBJECT_INST_ALTERNATE_FORMAT) != 0 && inst->lod == 0 && obj->format_frame <= game_frame_count) {
        obj->format_frame = game_frame_count + 1;
        obj->flags ^= HOB_OBJECT_FORMAT_PHASE;
        if ((obj->flags & HOB_OBJECT_FORMAT_PHASE) != 0)
            object_SetNodeMeshFormat(obj->root, HAL_MESH_DYNAMIC | 0x100, HAL_MESH_UNLIT);
        else
            object_SetNodeMeshFormat(obj->root, HAL_MESH_DYNAMIC | 0x80, HAL_MESH_UNLIT);
    }

    inst->parts[0].next = view->nodes;
    if (inst->parts[0].next != NULL)
        inst->parts[0].next->prev = &inst->parts[0];
    inst->parts[0].prev = NULL;
    view->nodes = &inst->parts[0];
    return 1;
}

/* Returns whether a sphere of the given center and radius is in the view. The instance is not
   read. */
int __cdecl object_IsInstanceVisible(hal_view *view, object_inst *inst, hal_vec3 *center, float radius)
{
    float depth;

    return hal_IsSphereVisible(view, NULL, center, radius, &depth);
}

/* Draws an instance at common's position and directions and at a scale that grows with the
   distance: by grow times the depth's share of the far clip distance, all of grow from there on.
   Links the instance's first node into the view's render list and returns 1 when the sphere of the
   object's radius at scale + grow is in the view; if not, it sets the matrix at the plain scale and
   returns 0. It is tested on every frame. */
int __cdecl object_DrawInstanceScaled(hal_view *view, object_inst *inst, obj_common *common, float scale, float grow)
{
    int lod;
    float *lod_dist_tab;
    float depth;
    hob_object *obj;

    lod = -1;
    obj = inst->obj;
    if (inst->slot != 0 && (inst->flags & OBJECT_INST_KEEP_SPHERE) == 0) {
        bound_sphere_free_count++;
        bound_sphere_free[bound_sphere_free_count] = inst->slot;
        inst->slot = 0;
    }

    if (hal_IsSphereVisible(view, NULL, &common->pos, (scale + grow) * obj->radius, &depth)) {
        if (obj->mesh_lists[1] != NULL) {
            lod_dist_tab = inst->lod_dists;
            if (lod_dist_tab == NULL)
                lod_dist_tab = lod_dists;
            /* note: at lod 3 the test reads mesh_lists[4], one past the array, which is part_names */
            for (lod = 0; lod < 4; lod++) {
                if (obj->mesh_lists[lod + 1] == NULL)
                    break;
                if (lod_dist_tab[lod] * object_GetLodDistScale() > depth) /* the original does not scale it */
                    break;
            }
            if (lod != inst->lod)
                object_SetInstanceLod(inst, lod);
        }

        if ((inst->flags & OBJECT_INST_ALTERNATE_FORMAT) != 0 && inst->lod == 0 && obj->format_frame <= game_frame_count) {
            obj->format_frame = game_frame_count + 1;
            obj->flags ^= HOB_OBJECT_FORMAT_PHASE;
            if ((obj->flags & HOB_OBJECT_FORMAT_PHASE) != 0)
                object_SetNodeMeshFormat(obj->root, HAL_MESH_DYNAMIC | 0x100, HAL_MESH_UNLIT);
            else
                object_SetNodeMeshFormat(obj->root, HAL_MESH_DYNAMIC | 0x80, HAL_MESH_UNLIT);
        }

        depth /= view->far_clip;
        if (depth > 1.0f)
            depth = grow;
        else
            depth *= grow;
        obj_common_MakeMatrix(&inst->parts[0].matrix, common, scale + depth);

        inst->parts[0].next = view->nodes;
        if (inst->parts[0].next != NULL)
            inst->parts[0].next->prev = &inst->parts[0];
        inst->parts[0].prev = NULL;
        view->nodes = &inst->parts[0];
        return 1;
    }

    obj_common_MakeMatrix(&inst->parts[0].matrix, common, scale);
    return 0;
}

/* Gives the instance's bounding-sphere slot back, if it has one and does not keep it, so that the
   next reader of the sphere works it out again. */
void __cdecl object_FreeBoundSphereSlot(object_inst *inst)
{
    if (inst->slot != 0 && (inst->flags & OBJECT_INST_KEEP_SPHERE) == 0) {
        bound_sphere_free_count++;
        bound_sphere_free[bound_sphere_free_count] = inst->slot;
        inst->slot = 0;
    }
}

/* Finds a part by its name, of up to 8 characters. Returns the instance's own node of the part and,
   when node is not NULL, stores the object's template node there. Returns NULL, and stores nothing,
   when the object has no part of the name. */
hal_node *__cdecl object_FindTNode(object_inst *inst, char *name, hob_tnode **node)
{
    hob_part_name *part_name;
    int i;

    part_name = inst->obj->part_names;
    if (part_name == NULL)
        return NULL;

    for (; part_name->name[0] != '\0'; part_name++) {
        for (i = 0; i < 9 && part_name->name[i] == name[i]; i++) {
            if (name[i] == '\0') {
                if (node != NULL)
                    *node = inst->obj->part_table->parts[part_name->index].part;
                return &inst->parts[part_name->index];
            }
        }
    }
    return NULL;
}

/* Finds the object's named mesh of the name, of up to 6 characters; returns its entry, or NULL. */
hob_snode *__cdecl object_FindSNode(object_inst *inst, char *name)
{
    hob_snode *snode;
    uint i;

    snode = inst->obj->snodes;
    if (snode == NULL)
        return NULL;

    for (; snode->fn != NULL; snode++) {
        for (i = 0; i < 7 && snode->name[i] == name[i]; i++) {
            if (name[i] == '\0')
                return snode;
        }
    }
    return NULL;
}

/* Returns the scale member of the instance's object. Nothing calls it. */
float __cdecl object_GetScale(object_inst *inst)
{
    return inst->obj->scale;
}

/* Clears and then sets bits of the format of every mesh under the root node of the instance's
   object, which its other instances share, or, when inst is NULL, of the meshes in the list
   meshes. */
void __cdecl object_SetMeshFormat(object_inst *inst, hal_mesh *meshes, uint set_bits, uint clear_bits)
{
    if (inst != NULL)
        object_SetNodeMeshFormat(inst->obj->root, set_bits, clear_bits);
    else
        object_SetMeshListFormat(meshes, set_bits, clear_bits);
}

/* Gives every face of the mesh that has the material old_mat, or every face when old_mat is
   OBJECT_ANY_MATERIAL, the material new_mat. */
void __cdecl object_ReplaceFaceMaterial(hal_mesh *mesh, ushort old_mat, ushort new_mat)
{
    hal_prim_group *group;
    int n;
    hal_quad *face;

    for (group = mesh->list.face; group != NULL; group = group->next) {
        face = group->faces;
        for (n = group->face_num; n > 0; n--) {
            if (old_mat == OBJECT_ANY_MATERIAL || face->material >> 16 == old_mat)
                face->material = (face->material & 0xffff) | ((uint)new_mat << 16);
            face = NEXT_FACE(face);
        }
    }
}

/* Returns the number of points in the object's point group of the name and, when group is not NULL,
   stores the group's number there. Returns 0, and stores nothing, when no group has the name. The
   object must have a table of point groups. */
int __cdecl object_GetPointCount(object_inst *inst, char *name, int *group)
{
    int group_num;
    hob_point_group *grp;
    int i;

    grp = inst->obj->points;
    group_num = 0;
    while (grp->name[0] != '\0') {
        for (i = 0; i < 6; i++) {
            if (grp->name[i] != name[i] || name[i] == '\0')
                break;
        }
        /* note: after six equal characters this compares name[6] with the group's part */
        if (grp->name[i] == name[i] && name[i] == '\0') {
            if (group != NULL)
                *group = group_num;
            return grp->count;
        }
        grp = NEXT_POINT_GROUP(grp);
        group_num++;
    }
    return 0;
}

/* Transforms point index of the object's point group of the name, or the group's last point when
   index is past it, and stores its position and its two directions, normalized, in out->pos, dir
   and down; out->vel is left alone. The transform is that of the instance's node for the group's
   part under all of the node's parents. It is stored in matrix when that is not NULL; with
   matrix_valid set, matrix already holds it and is only read. Returns 1, or 0 when no group has the
   name. The object must have a table of point groups. */
int __cdecl object_GetPoint(object_inst *inst, char *name, int index, obj_common *out, hal_matrix *matrix, int matrix_valid)
{
    hal_matrix mtx_buf[2];
    hob_point_group *group;
    int i;
    hal_matrix *prev_mtx;
    hal_matrix *world_mtx;
    hal_node *part;
    hob_point *point;

    group = inst->obj->points;
    while (group->name[0] != '\0') {
        for (i = 0; i < 6; i++) {
            if (group->name[i] != name[i] || name[i] == '\0')
                break;
        }
        /* note: after six equal characters this compares name[6] with the group's part */
        if (group->name[i] == name[i] && name[i] == '\0') {
            if (index < group->count)
                point = &group->points[index];
            else
                point = &group->points[group->count - 1];

            if (matrix != NULL && matrix_valid != 0) {
                world_mtx = matrix;
            } else {
                part = &inst->parts[group->part];
                if (part->parent == NULL) {
                    if (matrix != NULL) {
                        world_mtx = matrix;
                        gsys_memcpy(world_mtx, &part->matrix, sizeof(hal_matrix));
                    } else {
                        world_mtx = &part->matrix;
                    }
                } else {
                    /* the part has a parent, so the loop runs at least once and sets world_mtx */
                    prev_mtx = &part->matrix;
                    while ((part = part->parent) != NULL) {
                        /* the last product goes to matrix unless that is NULL, all others to the two buffers in turn */
                        world_mtx = part->parent == NULL && matrix != NULL ? matrix : &mtx_buf[++i & 1];
                        hal_mtx_Multiply(&part->matrix, prev_mtx, world_mtx);
                        prev_mtx = world_mtx;
                    }
                }
            }

            hal_mtx_TransformPoint(world_mtx, &point->pos, &out->pos);
            hal_mtx_TransformVector(world_mtx, &point->dir, &out->dir);
            hal_vec_Normalize(&out->dir);
            hal_mtx_TransformVector(world_mtx, &point->down, &out->down);
            hal_vec_Normalize(&out->down);
            return 1;
        }
        group = NEXT_POINT_GROUP(group);
    }
    return 0;
}

/* Does what object_GetPoint does, for the point group of the name, whose number it stores in
   *group, or for group number *group when name is NULL; that number is not checked. Returns 1, or 0
   when no group has the name. */
int __cdecl object_GetGroupPoint(object_inst *inst, char *name, int index, int *group, obj_common *out, hal_matrix *matrix,
                                 int matrix_valid)
{
    int group_num;
    hal_matrix mtx_buf[2];
    hob_point_group *grp;
    int i; /* note: not set when name is NULL; only its lowest bit counts then, and either value will do */
    hal_matrix *prev_mtx;
    hal_matrix *world_mtx;
    hal_node *part;
    hob_point *point;

    grp = inst->obj->points;
    group_num = 0;
    if (name == NULL) {
        for (group_num = *group; group_num > 0; group_num--)
            grp = NEXT_POINT_GROUP(grp);
    } else {
        for (;;) {
            if (grp->name[0] == '\0')
                return 0;
            for (i = 0; i < 6; i++) {
                if (grp->name[i] != name[i] || name[i] == '\0')
                    break;
            }
            /* note: after six equal characters this compares name[6] with the group's part */
            if (grp->name[i] == name[i] && name[i] == '\0')
                break;
            grp = NEXT_POINT_GROUP(grp);
            group_num++;
        }
    }

    if (index < grp->count)
        point = &grp->points[index];
    else
        point = &grp->points[grp->count - 1];

    if (matrix != NULL && matrix_valid != 0) {
        world_mtx = matrix;
    } else {
        part = &inst->parts[grp->part];
        if (part->parent == NULL) {
            if (matrix != NULL) {
                world_mtx = matrix;
                gsys_memcpy(world_mtx, &part->matrix, sizeof(hal_matrix));
            } else {
                world_mtx = &part->matrix;
            }
        } else {
            /* the part has a parent, so the loop runs at least once and sets world_mtx */
            prev_mtx = &part->matrix;
            while ((part = part->parent) != NULL) {
                /* the last product goes to matrix unless that is NULL, all others to the two buffers in turn */
                world_mtx = part->parent == NULL && matrix != NULL ? matrix : &mtx_buf[++i & 1];
                hal_mtx_Multiply(&part->matrix, prev_mtx, world_mtx);
                prev_mtx = world_mtx;
            }
        }
    }

    hal_mtx_TransformPoint(world_mtx, &point->pos, &out->pos);
    hal_mtx_TransformVector(world_mtx, &point->dir, &out->dir);
    hal_vec_Normalize(&out->dir);
    hal_mtx_TransformVector(world_mtx, &point->down, &out->down);
    hal_vec_Normalize(&out->down);
    if (name != NULL)
        *group = group_num;
    return 1;
}

/* Returns point index, which is not checked, of the object's point group of the name, or NULL when
   no group has the name. Nothing calls it. */
hob_point *__cdecl object_FindPoint(object_inst *inst, char *name, int index)
{
    hob_point_group *group;
    int i;

    group = inst->obj->points;
    while (group->name[0] != '\0') {
        for (i = 0; i < 6; i++) {
            if (group->name[i] != name[i] || name[i] == '\0')
                break;
        }
        /* note: after six equal characters this compares name[6] with the group's part */
        if (group->name[i] == name[i] && name[i] == '\0')
            return &group->points[index];
        group = NEXT_POINT_GROUP(group);
    }
    return NULL;
}

/* Starts a walk over the object's point groups: stores the first one's name and number of points
   in iter, and where the next one starts. Returns false, with iter cleared, when the object has
   none. */
bool __cdecl object_GetFirstPointGroup(object_inst *inst, object_point_iter *iter)
{
    hob_point_group *group;

    iter->next = NULL;
    iter->name[0] = '\0';
    iter->count = 0;
    group = inst->obj->points;
    if (group != NULL && group->name[0] != '\0') {
        strcpy(iter->name, group->name);
        iter->count = group->count;
        iter->next = NEXT_POINT_GROUP(group);
        return true;
    }
    return false;
}

/* Goes on to the next point group of a walk that object_GetFirstPointGroup started. Returns false,
   with iter cleared, when there is none. */
bool __cdecl object_GetNextPointGroup(object_point_iter *iter)
{
    hob_point_group *group;

    group = iter->next;
    if (group != NULL && group->name[0] != '\0') {
        strcpy(iter->name, group->name);
        iter->count = group->count;
        iter->next = NEXT_POINT_GROUP(group);
        return true;
    }
    iter->next = NULL;
    iter->name[0] = '\0';
    iter->count = 0;
    return false;
}

/* Clears and then sets bits of the format of every mesh in the list. */
void __cdecl object_SetMeshListFormat(hal_mesh *meshes, uint set_bits, uint clear_bits)
{
    hal_mesh *mesh;

    for (mesh = meshes; mesh != NULL; mesh = mesh->next)
        mesh->format = (mesh->format & ~clear_bits) | set_bits;
}

/* Clears and then sets bits of the format of every mesh of the node, of the nodes after it and of
   all their children. */
void __cdecl object_SetNodeMeshFormat(hal_node *node, uint set_bits, uint clear_bits)
{
    hal_node *cur;

    for (cur = node; cur != NULL; cur = cur->next) {
        if (cur->meshes != NULL)
            object_SetMeshListFormat(cur->meshes, set_bits, clear_bits);
        if (cur->child != NULL)
            object_SetNodeMeshFormat(cur->child, set_bits, clear_bits);
    }
}

/* Turns the offsets in a list of meshes just loaded from a file into pointers and marks the meshes
   unlit and to be cached. The meshes themselves lie from base on; their groups, faces, vertices and
   normals from data_base on, but from base on for the object's named meshes. snodes is the object's
   table of those; its mesh pointers are relocated already and an entry without a mesh ends it. mat_map
   gives the material for each material number of the file; without it the faces are left alone, their
   pointer too. */
void __cdecl object_RelocateMeshes(hal_mesh *meshes, int base, int data_base, ushort *mat_map, hob_snode *snodes)
{
    uint j;
    hal_quad *face;
    hal_prim_group *group;
    int mesh_base;
    hal_mesh *mesh;
    int i;

    for (mesh = meshes; mesh != NULL; mesh = mesh->next) {
        mesh_base = data_base;
        for (i = 0; snodes[i].fn != NULL; i++) {
            if (mesh == snodes[i].fn) {
                mesh_base = base;
                break;
            }
        }

        /* the dword before the mesh is the file offset where its data ends: make it the size of the
           mesh with its data, as object_CreateInstanceCopy reads it */
        ((int *)mesh)[-1] -= (int)mesh - base;
        mesh->format |= HAL_MESH_UNLIT | HAL_MESH_CACHE;
        if (mesh->next != NULL)
            mesh->next = (hal_mesh *)((int)mesh->next + base);
        if (mesh->prev != NULL)
            mesh->prev = (hal_mesh *)((int)mesh->prev + base);

        if (mesh->list.face != NULL) {
            mesh->list.face = (hal_prim_group *)((int)mesh->list.face + mesh_base);
            for (group = mesh->list.face; group != NULL; group = group->next) {
                if (group->next != NULL)
                    group->next = (hal_prim_group *)((int)group->next + mesh_base);
                if (group->prev != NULL)
                    group->prev = (hal_prim_group *)((int)group->prev + mesh_base);
                if (group->faces != NULL && mat_map != NULL) {
                    group->faces = (void *)((int)group->faces + mesh_base);
                    for (j = 0, face = group->faces; j < group->face_num; j++) {
                        face->material = (uint)mat_map[face->material >> 16] << 16;
                        face = NEXT_FACE(face);
                    }
                }
            }
        }

        if (mesh->vertices != NULL)
            mesh->vertices = (void *)((int)mesh->vertices + mesh_base);
        if (mesh->normals != NULL)
            mesh->normals = (void *)((int)mesh->normals + mesh_base);
    }
}

/* Turns the offsets in a tree of template nodes just loaded from a file into pointers, for the node,
   the nodes after it and all their children, relocates their meshes with object_RelocateMeshes, and
   builds each node's matrix from its template transform: scale and rotation about the pivot, then
   the offset. */
void __cdecl object_RelocateNodes(hob_tnode *node, int base, int data_base, ushort *mat_map, hob_snode *snodes)
{
    for (; node != NULL; node = (hob_tnode *)node->node.next) {
        if (node->node.next != NULL)
            node->node.next = (hal_node *)((int)node->node.next + base);
        if (node->node.prev != NULL)
            node->node.prev = (hal_node *)((int)node->node.prev + base);
        if (node->node.parent != NULL)
            node->node.parent = (hal_node *)((int)node->node.parent + base);
        if (node->node.child != NULL)
            node->node.child = (hal_node *)((int)node->node.child + base);
        if (node->node.meshes != NULL) {
            node->node.meshes = (hal_mesh *)((int)node->node.meshes + base);
            object_RelocateMeshes(node->node.meshes, base, data_base, mat_map, snodes);
        }
        if (node->node.child != NULL)
            object_RelocateNodes((hob_tnode *)node->node.child, base, data_base, mat_map, snodes);

        hal_mtx_SetIdentity(&node->node.matrix);
        if ((node->flags & HOB_TNODE_PIVOT) != 0)
            hal_mtx_Translate(&node->node.matrix, -node->pivot.x, -node->pivot.y, -node->pivot.z);
        if ((node->flags & HOB_TNODE_SCALE) != 0)
            hal_mtx_Scale(&node->node.matrix, node->scale.x, node->scale.y, node->scale.z);
        if ((node->flags & HOB_TNODE_ROTATION) != 0)
            hal_mtx_RotateQuat(&node->node.matrix, &node->rot);
        if ((node->flags & HOB_TNODE_OFFSET) != 0 && (node->flags & HOB_TNODE_PIVOT) != 0)
            hal_mtx_Translate(&node->node.matrix, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                              node->offset.z + node->pivot.z);
        else if ((node->flags & HOB_TNODE_OFFSET) != 0 && (node->flags & HOB_TNODE_PIVOT) == 0)
            hal_mtx_Translate(&node->node.matrix, node->offset.x, node->offset.y, node->offset.z);
        else if ((node->flags & HOB_TNODE_PIVOT) != 0)
            hal_mtx_Translate(&node->node.matrix, node->pivot.x, node->pivot.y, node->pivot.z);
    }
}

/* multiplies one color of a face by the three factors in scale */
#define SCALE_COLOR(color)                      \
    scaled = (color).r * scale[0];              \
    (color).r = (uchar)(int)CLAMP_COLOR(scaled); \
    scaled = (color).g * scale[1];              \
    (color).g = (uchar)(int)CLAMP_COLOR(scaled); \
    scaled = (color).b * scale[2];              \
    (color).b = (uchar)(int)CLAMP_COLOR(scaled)

/* Multiplies the red, green and blue of every face color in a list of meshes by scale[0], scale[1]
   and scale[2], limited to 0 to 255. A face has one color, or one for each of its three or four
   vertices. */
void __cdecl object_ScaleFaceColors(hal_mesh *meshes, float *scale)
{
    hal_mesh *mesh;
    hal_prim_group *group;
    hal_rgba *colors;
    uint i;
    hal_quad *face;
    float scaled;

    for (mesh = meshes; mesh != NULL; mesh = mesh->next) {
        if (mesh->list.face != NULL) {
            for (group = mesh->list.face; group != NULL; group = group->next) {
                if (group->faces != NULL) {
                    for (i = 0, face = group->faces; i < group->face_num; i++) {
                        colors = (hal_rgba *)((char *)face + ((face->mode & HAL_FACE_MODE_COLORS) >> 10));
                        if ((face->flags & HAL_FACE_VERTEX_COLORS) != 0) {
                            SCALE_COLOR(colors[0]);
                            SCALE_COLOR(colors[1]);
                            SCALE_COLOR(colors[2]);
                            if ((face->flags & HAL_FACE_QUAD) != 0) {
                                SCALE_COLOR(colors[3]);
                            }
                        } else {
                            SCALE_COLOR(colors[0]);
                        }
                        face = NEXT_FACE(face);
                    }
                }
            }
        }
    }
}

/* Scales the face colors, as object_ScaleFaceColors does, of every mesh of the node, of the nodes
   after it and of all their children. */
void __cdecl object_ScaleNodeFaceColors(hal_node *node, float *scale)
{
    for (; node != NULL; node = node->next) {
        if (node->meshes != NULL)
            object_ScaleFaceColors(node->meshes, scale);
        if (node->child != NULL)
            object_ScaleNodeFaceColors(node->child, scale);
    }
}

/* Drops the cached display lists of the meshes under the root node of the instance's object, which
   its other instances share. */
void __cdecl object_UncacheInstance(object_inst *inst)
{
    object_UncacheNodeMeshes(inst->obj->root);
}

/* Drops the cached display list of every mesh that has one, of the node, of the nodes after it and
   of all their children; such a mesh is marked to be cached again. */
void __cdecl object_UncacheNodeMeshes(hal_node *node)
{
    hal_mesh *mesh;
    hal_node *cur;

    for (cur = node; cur != NULL; cur = cur->next) {
        if (cur->meshes != NULL) {
            for (mesh = cur->meshes; mesh != NULL; mesh = mesh->next) {
                if ((mesh->format & HAL_MESH_CACHED) != 0) {
                    hal_Uncache(mesh);
                    mesh->format |= HAL_MESH_CACHE;
                }
            }
        }
        if (cur->child != NULL)
            object_UncacheNodeMeshes(cur->child);
    }
}
