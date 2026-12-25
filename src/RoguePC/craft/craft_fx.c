#include "rs3d_decls.h"

/* craft_fx.c: the parts of a craft's model that change as it flies: the reflection on its window, on the
   Naboo starfighter also the one on its chrome, and the flicker of its engine flames, which grows with the
   speed. The reflections are texture coordinates worked out anew from where the camera is; the flames are
   moved vertices, one engine a frame. In a level each player craft creates an object for this
   (craft_fx_Handler); the title, hangar, cut-scene and scroller screens keep a CRAFT_FX_VARS for each model
   and update it themselves. The logos of the title and of the pause menu get their texture coordinates here
   too. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif

/* An index into group_ids: what GameLoop_Run sends MSG_DRAW and no MSG_UPDATE. */
#ifndef GROUP_DRAWN_ONLY
#define GROUP_DRAWN_ONLY 26
#endif
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_FORMAT_WRAP_V
#define HAL_FORMAT_WRAP_V 0x100
#endif
#ifndef HAL_FORMAT_WRAP_U
#define HAL_FORMAT_WRAP_U 0x200
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef OBJECT_ANY_MATERIAL
#define OBJECT_ANY_MATERIAL 0xffff
#endif

/* hal_quad.mode: where the parts of a face lie, each counted in dwords from its start */
#ifndef HAL_FACE_MODE_UV
#define HAL_FACE_MODE_UV 0x3f
#endif
#ifndef HAL_FACE_MODE_NORMALS
#define HAL_FACE_MODE_NORMALS 0xfc0
#endif
#ifndef HAL_FACE_MODE_VERTICES
#define HAL_FACE_MODE_VERTICES 0xfc0000
#endif
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif

/* CRAFT_FX_VARS.craft_type, by the name of the craft's model */
#ifndef CRAFT_FX_NONE
#define CRAFT_FX_NONE (-1)
#endif
#ifndef CRAFT_FX_AWING
#define CRAFT_FX_AWING 0
#endif
#ifndef CRAFT_FX_VWING
#define CRAFT_FX_VWING 1
#endif
#ifndef CRAFT_FX_XWING
#define CRAFT_FX_XWING 2
#endif
#ifndef CRAFT_FX_YWING
#define CRAFT_FX_YWING 3
#endif
#ifndef CRAFT_FX_SNOWSPEEDER
#define CRAFT_FX_SNOWSPEEDER 4
#endif
#ifndef CRAFT_FX_FALCON
#define CRAFT_FX_FALCON 5
#endif
#ifndef CRAFT_FX_TIE_INTER
#define CRAFT_FX_TIE_INTER 6
#endif
#ifndef CRAFT_FX_T16
#define CRAFT_FX_T16 7
#endif
#ifndef CRAFT_FX_KOELSCH
#define CRAFT_FX_KOELSCH 8
#endif

#ifndef CACHE_SIZE
#define CACHE_SIZE 16
#endif
#ifndef NUM_ENGINES
#define NUM_ENGINES 2
#endif
#ifndef ENGINE_VERTS_SIZE
#define ENGINE_VERTS_SIZE 128
#endif
#ifndef VERTEX_SCALE
#define VERTEX_SCALE 256.0f
#endif
#ifndef TEXCOORD_ONE
#define TEXCOORD_ONE 4096.0f
#endif

/* Loads the texture resource called name, makes it a HAL material whose texture repeats in both
   directions, and returns the material's id, which it also keeps in craft_fx_ref_material for the
   crafts' windows. A resource that is not found ends in the assert: its length is 0, and gsys_malloc
   gives NULL for that. */
ushort __cdecl craft_fx_LoadReflectionMap(char *name)
{
    hal_material_desc desc;
    hal_tex_info *tex;
    uint len;
    hal_helper_image *data;
    int res;

    len = gsys_GetResourceLength(game_resource_file, name);
    data = gsys_malloc(len, 0);
    if (data == NULL) {
        _assert("data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\craft_fx.c", 73);
    }
    res = gsys_LoadResource(game_thread_id, NULL, game_resource_file, name, 0);
    gsys_GetData(game_thread_id, NULL, res, 0, len, data);
    gsys_UnloadResource(game_thread_id, res);

    tex = &data->info;
    hal_helper_RelocateTexInfo(tex, (int)tex);
    desc.flags = HAL_MATERIAL_TEXTURED;
    desc.name[0] = '\0'; /* not in the original, which leaves it unset; longer than 16 it ends the program */
    desc.ambient = 0.2f;
    desc.diffuse = 1.0f;
    desc.specular = 0.0f;
    desc.spec_exponent = 1;
    tex->format |= HAL_FORMAT_WRAP_U | HAL_FORMAT_WRAP_V;
    craft_fx_ref_material = hal_CreateMaterial(&desc, tex, true);
    gsys_free(data);
    return craft_fx_ref_material;
}

/* Sets the texture coordinates of every corner of the mesh's first group of faces from the direction
   eye to vertex, the vertex transformed by m: (1 - x) * 4 and (1 - z) * 4 times the texture. The
   directions are cached by the vertex index's low four bits. */
void __cdecl craft_fx_SetViewCoords(hal_mesh *mesh, hal_matrix *m, hal_vec3 *eye)
{
    hal_quad *face;
    hal_vec3s *normal;
    hal_vec3s *vertex;
    ushort *normal_idx;
    ushort *vertex_idx;
    hal_vec3 *nrm;
    hal_vec3 *dir;
    hal_vec3 vec;
    short *uv;
    int faces_left;
    int corner;
    int i;

    for (i = 0; i < CACHE_SIZE; i++) {
        craft_fx_vertex_keys[i] = 0xffff;
        craft_fx_normal_keys[i] = 0xffff;
    }
    face = mesh->list.face->faces;
    normal = mesh->normals;
    for (faces_left = mesh->list.face->face_num; faces_left > 0; faces_left--) {
        normal_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_NORMALS) >> 4));
        vertex_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_VERTICES) >> 16));
        uv = (short *)((uint *)face + (face->mode & HAL_FACE_MODE_UV));
        for (corner = ((face->flags & HAL_FACE_QUAD) != 0) + 2; corner >= 0; corner--) {
            /* note: the transformed normals are worked out and cached, and nothing uses them */
            i = *normal_idx;
            nrm = &craft_fx_normal_cache[i & (CACHE_SIZE - 1)];
            normal_idx++;
            if (craft_fx_normal_keys[i & (CACHE_SIZE - 1)] != i) {
                craft_fx_normal_keys[i & (CACHE_SIZE - 1)] = (ushort)i;
                normal = (hal_vec3s *)mesh->normals + i;
                vec.x = normal->x;
                vec.y = normal->y;
                vec.z = normal->z;
                hal_mtx_TransformVector(m, &vec, nrm);
                hal_vec_Normalize(nrm);
            }

            i = *vertex_idx;
            dir = &craft_fx_dir_cache[i & (CACHE_SIZE - 1)];
            vertex_idx++;
            if (craft_fx_vertex_keys[i & (CACHE_SIZE - 1)] != i) {
                craft_fx_vertex_keys[i & (CACHE_SIZE - 1)] = (ushort)i;
                vertex = (hal_vec3s *)mesh->vertices + i;
                vec.x = vertex->x / VERTEX_SCALE;
                vec.y = vertex->y / VERTEX_SCALE;
                vec.z = vertex->z / VERTEX_SCALE;
                hal_mtx_TransformPoint(m, &vec, dir);
                dir->x -= eye->x;
                dir->y -= eye->y;
                dir->z -= eye->z;
                hal_vec_Normalize(dir);
            }

            uv[0] = (short)((1.0f - dir->x) * 4.0f * TEXCOORD_ONE);
            uv[1] = (short)((1.0f - dir->z) * 4.0f * TEXCOORD_ONE);
            uv += 2;
        }
        face = (hal_quad *)((char *)face + ((face->mode & HAL_FACE_MODE_SIZE) >> 22));
    }
}

/* Sets the texture coordinates of every corner of the mesh's first group of faces from the direction
   eye to vertex, the vertex transformed by m, mirrored about the vertex's normal: its x and z, -1 to 1
   times the texture. The normal is used as the mesh has it, not turned by m. */
void __cdecl craft_fx_SetReflectCoords(hal_mesh *mesh, hal_matrix *m, hal_vec3 *eye)
{
    hal_quad *face;
    hal_vec3s *normal;
    hal_vec3s *vertex;
    ushort *normal_idx;
    ushort *vertex_idx;
    hal_vec3 vec;
    hal_vec3 view;
    hal_vec3 nrm;
    hal_vec3 reflect;
    short *uv;
    float dot;
    int faces_left;
    int corner;
    int i;

    /* note: the caches are cleared, but this function does not use them */
    for (i = 0; i < CACHE_SIZE; i++) {
        craft_fx_vertex_keys[i] = 0xffff;
        craft_fx_normal_keys[i] = 0xffff;
    }
    face = mesh->list.face->faces;
    normal = mesh->normals;
    for (faces_left = mesh->list.face->face_num; faces_left > 0; faces_left--) {
        normal_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_NORMALS) >> 4));
        vertex_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_VERTICES) >> 16));
        uv = (short *)((uint *)face + (face->mode & HAL_FACE_MODE_UV));
        for (corner = ((face->flags & HAL_FACE_QUAD) != 0) + 2; corner >= 0; corner--) {
            vertex = (hal_vec3s *)mesh->vertices + *vertex_idx;
            normal = (hal_vec3s *)mesh->normals + *normal_idx;

            vec.x = vertex->x / VERTEX_SCALE;
            vec.y = vertex->y / VERTEX_SCALE;
            vec.z = vertex->z / VERTEX_SCALE;
            hal_mtx_TransformPoint(m, &vec, &view);
            view.x -= eye->x;
            view.y -= eye->y;
            view.z -= eye->z;
            hal_vec_Normalize(&view);

            vec.x = normal->x;
            vec.y = normal->y;
            vec.z = normal->z;
            hal_vec_NormalizeCopy(&nrm, &vec);

            dot = (nrm.x * view.x + nrm.y * view.y + nrm.z * view.z) * 2.0f;
            reflect.x = view.x - dot * nrm.x;
            reflect.y = view.y - dot * nrm.y;
            reflect.z = view.z - dot * nrm.z;
            hal_vec_Normalize(&reflect);

            uv[0] = (short)(reflect.x * TEXCOORD_ONE);
            uv[1] = (short)(reflect.z * TEXCOORD_ONE);
            vertex_idx++;
            normal_idx++;
            uv += 2;
        }
        face = (hal_quad *)((char *)face + ((face->mode & HAL_FACE_MODE_SIZE) >> 22));
    }
}

/* Makes an engine flame flicker: sets the z of the mesh's leading vertices to the one in ref, the
   untouched copy, less a random amount below glow (which must not be 0). It stops at the first vertex
   whose z in ref is 16 or more above the first one's. */
void __cdecl craft_fx_SetEngineGlow(hal_vec3s *verts, hal_vec3s *ref, ushort glow)
{
    short z;
    int i;

    /* note: no count bounds the loop; a mesh without such a vertex is written past its end */
    for (i = 0; z = ref[i].z, z - ref[0].z < 16; i++) {
        verts[i].z = (short)(z - rand() % glow);
    }
}

#define IS_MODEL(model_name) (name = (model_name), strcmp(model->name, name) == 0)

/* Fills var for a craft's model instance: the craft type by the model's name, the window mesh, which
   gets the reflection map as its material, for the koelsch the two chrome meshes, copies of the two
   engine meshes' vertices, and the two speeds the engine flame's flicker is scaled by. The meshes it
   finds are taken out of the display-list cache, since their vertices or texture coordinates change.
   For a model it does not know it stores CRAFT_FX_NONE as the type and nothing else. owner is not
   read. */
void __cdecl craft_fx_InitVars(object_inst *inst, CRAFT_FX_VARS *var, ushort owner)
{
    hob_object *model = inst->obj;
    char *name;
    char node_name[16];
    void *verts;
    int i;

    var->craft_type = IS_MODEL("awing") ? CRAFT_FX_AWING
                    : IS_MODEL("vwing") ? CRAFT_FX_VWING
                    : IS_MODEL("xwing") ? CRAFT_FX_XWING
                    : IS_MODEL("ywing") ? CRAFT_FX_YWING
                    : IS_MODEL("snowspeeder") ? CRAFT_FX_SNOWSPEEDER
                    : IS_MODEL("falcon") ? CRAFT_FX_FALCON
                    : IS_MODEL("tie_inter") ? CRAFT_FX_TIE_INTER
                    : IS_MODEL("koelsch") ? CRAFT_FX_KOELSCH
                    : IS_MODEL("t16") ? CRAFT_FX_T16
                    : CRAFT_FX_NONE;
    if (var->craft_type < 0) {
        return;
    }

    var->inst = inst;
    var->wnd_a = object_FindSNode(inst, "wnd_a");
    if (var->wnd_a != NULL) {
        var->wnd_a->fn->format &= ~HAL_MESH_CACHE;
        object_ReplaceFaceMaterial(var->wnd_a->fn, OBJECT_ANY_MATERIAL, craft_fx_ref_material);
    }
    var->crm_a = NULL;
    var->crm_b = NULL;

    for (i = 0; i < NUM_ENGINES; i++) {
        var->eng_vert[i] = gsys_malloc(ENGINE_VERTS_SIZE, 0);
        if (var->eng_vert[i] == NULL) {
            _assert("var->eng_vert[i] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\craft_fx.c", 274);
        }
        sprintf(node_name, "eng_%c", 'a' + i);
        var->eng[i] = object_FindSNode(inst, node_name);
        if (var->eng[i] != NULL) {
            var->eng[i]->fn->format &= ~HAL_MESH_CACHE;
            verts = var->eng[i]->fn->vertices;
            /* note: always 16 vertices, however many the mesh has */
            gsys_memcpy(var->eng_vert[i], verts, ENGINE_VERTS_SIZE);
            var->field_0x24[i] = 0;
        } else {
            var->field_0x24[i] = 0;
        }
    }

    switch (var->craft_type) {
    case CRAFT_FX_AWING:
        var->speed_min = 3.0f;
        var->speed_max = 5.625f;
        break;
    case CRAFT_FX_VWING:
        var->speed_min = 3.0f;
        var->speed_max = 4.5f;
        break;
    case CRAFT_FX_XWING:
        var->speed_min = 1.875f;
        var->speed_max = 3.75f;
        break;
    case CRAFT_FX_YWING:
        var->speed_min = 2.25f;
        var->speed_max = 3.375f;
        break;
    case CRAFT_FX_SNOWSPEEDER:
        var->speed_min = 2.625f;
        var->speed_max = 3.5625f;
        break;
    case CRAFT_FX_FALCON:
        var->speed_min = 2.25f;
        var->speed_max = 5.625f;
        break;
    case CRAFT_FX_TIE_INTER:
        var->speed_min = 2.625f;
        var->speed_max = 4.5f;
        break;
    case CRAFT_FX_T16:
        var->speed_min = 2.25f;
        var->speed_max = 6.0f;
        break;
    case CRAFT_FX_KOELSCH:
        var->crm_a = object_FindSNode(inst, "crm_a");
        if (var->crm_a != NULL) {
            var->crm_a->fn->format &= ~HAL_MESH_CACHE;
        }
        var->crm_b = object_FindSNode(inst, "crm_b");
        if (var->crm_b != NULL) {
            var->crm_b->fn->format &= ~HAL_MESH_CACHE;
        }
        var->speed_min = 2.25f;
        var->speed_max = 6.0f;
        break;
    }
}

/* Frees the two copies of the engine vertices, not var itself. craft_fx_InitVars makes them only where
   it knows the craft; that is not tested here. */
void __cdecl craft_fx_FreeVars(CRAFT_FX_VARS *var)
{
    int i;

    for (i = 0; i < NUM_ENGINES; i++) {
        gsys_free(var->eng_vert[i]);
    }
}

/* Updates a craft's effects for one frame: the window's and the chrome's texture coordinates as seen
   from eye, and the flame of one engine, eng_a in odd frames and eng_b in even ones, which flickers
   the more the further speed lies above fx->speed_min. In the frontend the chrome is seen from a
   point 0.7 of the way from the craft to eye. */
void __cdecl craft_fx_Update(CRAFT_FX_VARS *fx, hal_vec3 *eye, float speed)
{
    hal_vec3 ref_eye;
    float speed_frac;
    ushort glow;

    speed_frac = (float)((speed + 0.5 - fx->speed_min) / (fx->speed_max - fx->speed_min));
    if (speed_frac < 0.0f) {
        speed_frac = 0.0f;
    }
    glow = (ushort)(1024.0f * speed_frac + 1.0f);

    if (fx->wnd_a != NULL) {
        craft_fx_SetViewCoords(fx->wnd_a->fn, &fx->inst->parts[0].matrix, eye);
    }
    if (fx->crm_a != NULL) {
        if (main_frontend_running) {
            ref_eye.x = eye->x - fx->inst->parts[0].matrix.pos[0];
            ref_eye.y = eye->y - fx->inst->parts[0].matrix.pos[1];
            ref_eye.z = eye->z - fx->inst->parts[0].matrix.pos[2];
            ref_eye.x = ref_eye.x * 0.7f + fx->inst->parts[0].matrix.pos[0];
            ref_eye.y = ref_eye.y * 0.7f + fx->inst->parts[0].matrix.pos[1];
            ref_eye.z = ref_eye.z * 0.7f + fx->inst->parts[0].matrix.pos[2];
        } else {
            ref_eye = *eye;
        }
        craft_fx_SetReflectCoords(fx->crm_a->fn, &fx->inst->parts[0].matrix, &ref_eye);
        if (fx->crm_b != NULL) {
            craft_fx_SetReflectCoords(fx->crm_b->fn, &fx->inst->parts[0].matrix, &ref_eye);
        }
    }

    if ((game_frame_count & 1) != 0) {
        if (fx->eng[0] != NULL) {
            craft_fx_SetEngineGlow(fx->eng[0]->fn->vertices, fx->eng_vert[0], glow);
        }
    } else {
        if (fx->eng[1] != NULL) {
            craft_fx_SetEngineGlow(fx->eng[1]->fn->vertices, fx->eng_vert[1], glow);
        }
    }
}

/* Allocates a CRAFT_FX_VARS and fills it for the model instance, for the screens that show a craft
   without an object of its own. Returns NULL when there is no memory; for a model craft_fx_InitVars
   does not know the result's craft_type is negative and it must not be updated. */
CRAFT_FX_VARS * __cdecl craft_fx_Create(object_inst *inst)
{
    CRAFT_FX_VARS *var;

    var = gsys_malloc(sizeof(CRAFT_FX_VARS), 0);
    if (var != NULL) {
        craft_fx_InitVars(inst, var, NODE_NIL);
    }
    return var;
}

/* Object handler of a craft's effects; it returns 1 for every message.
   MSG_NEW: data points to the craft's object id. It fills the variables for the craft's instance and
   gives the instance the distances of craft_fx_lod_dists, or deletes itself where there is no instance.
   MSG_DRAW: updates the effects from the first viewport's camera position and the craft's speed.
   MSG_DELETE: frees the copies of the engine vertices. */
int __cdecl craft_fx_Handler(message_obj *obj, ushort msg, void *data)
{
    CRAFT_FX_VARS *fx = obj->data;
    ushort *owner_id;
    object_inst *inst;
    obj_common *common;
    hal_vec3 eye;
    float speed;

    switch (msg) {
    case MSG_NEW:
        owner_id = data;
        fx->owner = *owner_id;
        inst = message_GetObject(fx->owner)->inst;
        if (inst == NULL) {
            /* note: MSG_DELETE then frees two pointers that were never set */
            message_DeleteObject(obj->id);
            return 1;
        }
        craft_fx_InitVars(inst, fx, fx->owner);
        inst->lod_dists = craft_fx_lod_dists;
        message_JoinGroup(group_ids[GROUP_DRAWN_ONLY], obj);
        break;

    case MSG_DELETE:
        craft_fx_FreeVars(fx);
        break;

    case MSG_DRAW:
        inst = message_GetObject(fx->owner)->inst;
        if (inst == NULL) {
            break;
        }
        common = message_GetCommon(fx->owner);
        speed = (float)sqrt(common->vel.x * common->vel.x + common->vel.y * common->vel.y
                            + common->vel.z * common->vel.z);
        eye.x = viewports[0].cam->matrix.pos[0];
        eye.y = viewports[0].cam->matrix.pos[1];
        eye.z = viewports[0].cam->matrix.pos[2];
        craft_fx_Update(fx, &eye, speed);
        break;
    }
    return 1;
}
