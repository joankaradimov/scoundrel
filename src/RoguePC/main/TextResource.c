#include "rs3d_decls.h"

/* textresource.c: the game's texts in the current language, from resources with a block of strings for each
   language: "game_TXT" or "front_TXT" for what the levels with their cut scenes and the menus show, and
   "voice_TXT" for the subtitles. The strings are encoded, each byte with the running XOR of those before it.
   The texts are decoded when they are loaded, a voice line only when its subtitle starts, into TextSayBuffer
   and in upper case. What the module gives out has gone through the translation table of lngm, which it
   loads and frees along with the texts. */

/* Reads the text file's header and the block of the current language: into TextIndexTab, decoding
   its strings, or for voice into TextSayIndexTab, left encoded. Always returns 1. */
int __cdecl TextResource_Load(char *res_name, bool voice)
{
    int handle;
    bool res;
    uint size;
    uchar *p;
    uchar chain;

    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 1);
    res = gsys_GetData(game_thread_id, NULL, handle, 0, sizeof(textres_header), &text_header);
    if (res) {
        _assert("res == FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\TextResource.c", 51);
    }

    text_count = text_header.num_strings;
    if (current_game.Language >= text_header.num_languages) {
        current_game.Language = 0;
    }

    if (!voice) {
        size = text_header.lang_offsets[current_game.Language + 1]
             - text_header.lang_offsets[current_game.Language];
        TextIndexTab = gsys_malloc(size, 0);
        if (TextIndexTab == NULL) {
            _assert("TextIndexTab != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\TextResource.c", 63);
        }
        res = gsys_GetData(game_thread_id, NULL, handle,
                           text_header.lang_offsets[current_game.Language], size, TextIndexTab);
        if (res) {
            _assert("res == FALSE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\TextResource.c", 65);
        }
        gsys_UnloadResource(game_thread_id, handle);

        /* the strings follow the index table; each byte is masked with the running XOR of the
           decoded bytes before it */
        p = (uchar *)&TextIndexTab[text_count];
        size -= text_count * sizeof(ushort);
        chain = 0xf5;
        for (; size > 0; size--) {
            *p ^= chain;
            chain ^= *p;
            p++;
        }
    } else {
        size = text_header.lang_offsets[current_game.Language + 1]
             - text_header.lang_offsets[current_game.Language];
        TextSayIndexTab = gsys_malloc(size, 0);
        if (TextSayIndexTab == NULL) {
            _assert("TextSayIndexTab != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\TextResource.c", 79);
        }
        res = gsys_GetData(game_thread_id, NULL, handle,
                           text_header.lang_offsets[current_game.Language], size, TextSayIndexTab);
        if (res) {
            _assert("res == FALSE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\TextResource.c", 81);
        }
        gsys_UnloadResource(game_thread_id, handle);
    }

    return 1;
}

/* Loads the translation file "lngm.dat", keeping lngm_Load's result in lngm_loaded, then the text
   resource res_name. */
void __cdecl TextResource_LoadText(char *res_name)
{
    lngm_loaded = lngm_Load("lngm.dat");
    TextResource_Load(res_name, false);
}

/* Loads a voice text resource. */
void __cdecl TextResource_LoadVoice(char *res_name)
{
    TextResource_Load(res_name, true);
}

/* Returns text string id of the current language, translated by lngm_Translate, or NULL when id is
   negative or not below text_count.
   note: text_count is that of the resource loaded last, the voice texts' count once
   TextResource_LoadVoice has run, while the strings are those of the text resource. */
char *__cdecl TextResource_GetText(int id)
{
    if (id >= 0 && id < text_count) {
        /* the index table holds byte offsets from its own start */
        return lngm_Translate((char *)TextIndexTab + TextIndexTab[id]);
    }
    return NULL;
}

/* Copies voice string id to TextSayBuffer and decodes it there in upper case. */
void __cdecl TextResource_DecodeVoiceText(int id)
{
    char *p;
    uchar chain;
    char c;

    gsys_memcpy(TextSayBuffer, (char *)TextSayIndexTab + TextSayIndexTab[id],
                TextSayIndexTab[id + 1] - TextSayIndexTab[id]);

    chain = 0xf5;
    for (p = TextSayBuffer;; p++) {
        c = *p ^ chain;
        chain ^= c;
        if (c >= 'a' && c <= 'z') {
            c -= 'a' - 'A';
        }
        *p = c;
        if (c == '\0') {
            break;
        }
    }
}

/* Returns the translated text of the voice line TextResource_DecodeVoiceText decoded last.
   note: id is not read. */
char *__cdecl TextResource_GetVoiceText(int id)
{
    (void)id;
    return lngm_Translate(TextSayBuffer);
}

/* Frees the translation file, TextIndexTab and TextSayIndexTab. */
void __cdecl TextResource_Free(void)
{
    lngm_Free();
    if (TextIndexTab != NULL) {
        gsys_free(TextIndexTab);
    }
    if (TextSayIndexTab != NULL) {
        gsys_free(TextSayIndexTab);
    }
    TextSayIndexTab = NULL;
    TextIndexTab = NULL;
}
