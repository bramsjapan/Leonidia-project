/* modsdk: the C ABI between the loader and mods.
 *
 * A mod is a DLL in its own folder under the loader's mods folder, with a
 * mod.toml manifest beside it:
 *
 *     id = "hello"               # lowercase letters, digits, '-', '_', '.'
 *     name = "Hello"             # optional, for people
 *     version = "0.1.0"
 *     api = 1                    # the major API version the mod is written for
 *     entry = "hello.dll"        # the DLL, relative to the folder
 *     depends = ["other>=0.2"]   # optional: mods that must load first
 *     games = ["1794606036"]     # optional: game builds (PE timestamps) it supports
 *     enabled = true             # optional: false keeps it off until a player
 *                                #   turns it on in the Mods menu
 *
 * The DLL exports two functions:
 *
 *     MODSDK_DEFINE_API_EXPORT()   // modsdk_mod_api: the API version it was built with
 *     MODSDK_EXPORT int modsdk_mod_load(const modsdk_api* api, modsdk_mod* self);
 *
 * modsdk_mod_load returns 0 when the mod is ready; anything else refuses it.
 * `api` and `self` stay valid for the life of the process.
 *
 * Since API 1.2 a mod may also export
 *
 *     MODSDK_EXPORT int modsdk_mod_unload(const modsdk_api* api, modsdk_mod* self);
 *
 * which lets players turn it off while the game runs (in the game's Mods menu).
 * It stops what the loader cannot see (threads, patched memory, allocations) and
 * returns 0; anything else keeps the mod loaded. Then the loader removes the
 * mod's hooks, keys, draw functions and settings, waits a moment for calls
 * already inside its code to return, and frees its DLL. It may be loaded again
 * later: modsdk_mod_load runs again, with the same `self`. A mod without it is
 * turned off at the next start instead.
 *
 * Natives (API 1.3): the game's script functions, called by their 64-bit hash
 * with arguments and results as 8-byte cells, the way the game's scripts call
 * them. They may only be called on the game's script thread: from a tick
 * function or a script. An entity is two cells; a Vector3 three (x, y, z as
 * floats in the low 32 bits of each). A native that faults returns
 * MODSDK_E_FAULT and the game goes on. Natives run as one of the game's own
 * scripts, so those that would change or end that script are refused, and so
 * are the few whose handler has no body in this game build.
 *
 * The quick menu (API 1.4): a menu drawn over the game like a GTA V trainer's,
 * opened with a key or a controller combination picked on the Mods menu's
 * "Quick menu" page (F5 and LB + RB by default), that the game keeps running
 * under. Each mod with a menu gets a line on its
 * first page; a mod's pages hold actions, toggles, numbers, choices and links
 * to its other pages. Pages are named by ids: NULL or "" is the mod's main
 * page. Players' changes show at once, and the item's function runs at the
 * next script tick on the game's script thread, where it may call natives
 * (on the frame thread when there is no script tick). Menu values are not
 * kept between starts: settings are. A mod's menu goes when it is unloaded.
 *
 * Threads: modsdk_mod_load and modsdk_mod_unload run on a loader thread. Overlay
 * draw functions and key functions run on the thread that presents frames, one
 * at a time. Setting functions run on the game's interface thread, with the
 * game paused in its pause menu: keep them short.
 *
 * Game functions (API 1.5): some of the game's own functions, found by the
 * loader in the game's image and checked before use, for what no native does
 * in this build (spawning a vehicle, ...). Called by name on the script thread,
 * a fault caught.
 *
 * Async natives (API 1.6): natives that return a task the game's scripts poll
 * (creating a ped, ...), whose last cell is a type id that only means something
 * inside one of the game's scripts. A mod asks with async_start; the loader
 * makes the call inside a game script soon after and keeps the result until
 * the mod reads it with async_poll. Only the ones the loader knows in this
 * game build.
 *
 * Logging (API 1.7): two more levels, trace and panic; the mod's config.toml
 * sets the lowest level written (log_level), when mod.log rotates (log_max_size,
 * log_rotate, as logrotate does) and what a panic does (on_panic). modsdk_logf
 * below formats a line; modsdk/log.hpp is the C++ way.
 *
 * Versioning: a new major version may change anything. A new minor version
 * only adds fields at the end of modsdk_api (check `size` before using one).
 * The loader refuses a mod built for another major version, or a newer minor.
 */
#ifndef MODSDK_MODSDK_H
#define MODSDK_MODSDK_H

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MODSDK_API_MAJOR 1
#define MODSDK_API_MINOR 7
#define MODSDK_API_VERSION ((uint32_t)((MODSDK_API_MAJOR << 16) | MODSDK_API_MINOR))
/* The SDK's release within this API version (1.7.1: VODKA support). Not part
   of the ABI: mods and the loader only check MAJOR and MINOR. */
#define MODSDK_SDK_PATCH 1

/* The mod's exports, unmangled in C++ too (the loader finds them by name). */
#ifdef __cplusplus
#define MODSDK_EXPORT extern "C" __declspec(dllexport)
#else
#define MODSDK_EXPORT __declspec(dllexport)
#endif

/* One per loaded mod; opaque. */
typedef struct modsdk_mod modsdk_mod;

/* A hook a mod made; opaque. */
typedef struct modsdk_hook modsdk_hook;

/* What API functions return. */
typedef enum modsdk_result {
    MODSDK_OK = 0,
    MODSDK_E_ARGUMENT = 1,      /* a null or unknown argument */
    MODSDK_E_EXISTS = 2,        /* this mod already hooks that function, or the key is taken */
    MODSDK_E_UNSUPPORTED = 3,   /* the function cannot be hooked */
    MODSDK_E_MEMORY = 4,
    MODSDK_E_NOT_FOUND = 5,     /* the hook was removed already */
    MODSDK_E_NOT_OWNER = 6,     /* another mod's hook */
    MODSDK_E_RESERVED = 7,      /* the host uses that key itself */
    MODSDK_E_THREAD = 8,        /* not on the game's script thread (natives) */
    MODSDK_E_FAULT = 9,         /* the native faulted; the fault was caught (see the mod's log) */
    MODSDK_E_REFUSED = 10       /* the loader does not call that native (see the mod's log) */
} modsdk_result;

/* Modifier bits for keys. */
#define MODSDK_KEY_CTRL 1u
#define MODSDK_KEY_SHIFT 2u
#define MODSDK_KEY_ALT 4u

/* Called when a claimed key is pressed (not on auto-repeat). */
typedef void (*modsdk_key_fn)(void* user, uint32_t vk, uint32_t modifiers);

/* Called once per frame inside the overlay's Dear ImGui frame. Draw with the
   modsdk\imgui.dll the loader ships (link its import library). */
typedef void (*modsdk_draw_fn)(void* user);

/* An async native call (API 1.6); 0 is none. */
typedef uint64_t modsdk_async;
enum {
    MODSDK_ASYNC_WAITING = 0, /* not made yet: waiting for a game script */
    MODSDK_ASYNC_RUNNING = 1, /* made; the game is working on it */
    MODSDK_ASYNC_DONE = 2,    /* finished; the result was copied */
    MODSDK_ASYNC_FAILED = 3   /* faulted, refused, no game script came, or the game failed it */
};

/* Called once per script tick on the game's script thread (API 1.3). */
typedef void (*modsdk_tick_fn)(void* user);

/* A script: runs on a fiber of its own on the game's script thread; it may call
   `wait` and carry on later (API 1.3). Returning ends it. */
typedef void (*modsdk_script_fn)(void* user);

/* A quick menu item's function (API 1.4): `value` is a toggle's 0 / 1, a
   number's value, a choice's index, 0 for an action or a page being opened. */
typedef void (*modsdk_menu_fn)(void* user, const char* page, const char* key, double value);

/* Called when a player changes a setting (`value` as setting_get gives it), or
   picks an action (`value` 0). */
typedef void (*modsdk_setting_fn)(void* user, const char* key, int64_t value);

/* From the least to the most severe: trace, debug, info, warn, error, panic.
   TRACE and PANIC came with API 1.7 (an older loader writes them as info);
   their numbers keep the first four as they were.
   - A line below the mod's log_level (config.toml: "trace", "debug", "info",
     "warn", "error"; "debug" when not set) is not written.
   - A panic is a line at the highest level; what follows comes from on_panic:
     "log" (carry on) or "stop" (the loader turns the mod off once its current
     call returns: its ticks, scripts, menu pages, settings, keys, hooks and
     draw functions go; its DLL stays until the next start). The mod's
     config.toml decides, else its mod.toml, else the loader's own setting
     (the pause menu's Mods settings: "When a mod panics"), which is "log"
     unless changed. */
typedef enum modsdk_log_level {
    MODSDK_LOG_DEBUG = 0,
    MODSDK_LOG_INFO = 1,
    MODSDK_LOG_WARN = 2,
    MODSDK_LOG_ERROR = 3,
    MODSDK_LOG_TRACE = 4,
    MODSDK_LOG_PANIC = 5
} modsdk_log_level;

/* The game the loader runs in. Strings are UTF-8. */
typedef struct modsdk_game {
    uint32_t size;          /* sizeof(modsdk_game) of the loader */
    const char* exe_name;   /* original file name, e.g. "game_scarlett_master.exe" */
    const char* build;      /* the build id mods name in `games`: the exe's PE timestamp, in decimal */
    void* base;             /* where the exe is mapped */
    uint64_t image_size;
    const char* host;       /* what loaded the game: "darner", "larp" or "vodka" (a larp fork; 1.7.1) */
} modsdk_game;

typedef struct modsdk_api {
    uint32_t size;          /* sizeof(modsdk_api) of the loader */
    uint16_t major;
    uint16_t minor;

    /* A line in the mod's own log (mod.log in its folder). */
    void (*log)(modsdk_mod* self, modsdk_log_level level, const char* message);

    /* A value of the mod's config.toml (in its folder) as text, or `fallback`
       when the key is missing. The text stays valid for the life of the process. */
    const char* (*config_get)(modsdk_mod* self, const char* key, const char* fallback);

    /* The game, or NULL when the loader runs without one. */
    const modsdk_game* (*game)(void);

    const char* (*mod_id)(modsdk_mod* self);
    const char* (*mod_dir)(modsdk_mod* self);

    /* ---- API 1.1 ---- */

    /* Hooks the function at `target` with `detour`. `*original` gets a function
       that calls the rest of the chain: other mods' hooks on the same function,
       then the function itself. Several mods may hook one function; the newest
       runs first. `*original` stays valid for the life of the process. */
    int (*hook_create)(modsdk_mod* self, void* target, void* detour, void** original, modsdk_hook** out);
    /* A disabled hook is skipped. Only the mod that made a hook may change it. */
    int (*hook_enable)(modsdk_mod* self, modsdk_hook* hook, int enable);
    int (*hook_remove)(modsdk_mod* self, modsdk_hook* hook);

    /* Claims a key (a Windows virtual-key code plus MODSDK_KEY_* modifiers):
       `on_press` runs when it is pressed, and the game does not see the key while
       those modifiers are held. One mod per key; keys the host uses are refused. */
    int (*key_claim)(modsdk_mod* self, uint32_t vk, uint32_t modifiers, modsdk_key_fn on_press, void* user);

    /* Adds a draw function to the overlay. */
    int (*overlay_add)(modsdk_mod* self, modsdk_draw_fn draw, void* user);
    /* While any mod captures input (e.g. its panel is open), the overlay gets the
       keyboard, mouse and controller, and the game gets none of them. */
    void (*overlay_capture_input)(modsdk_mod* self, int capture);
    /* 1 once the overlay draws in the game's frames. */
    int (*overlay_ready)(void);

    /* ---- API 1.2 ---- */

    /* Settings players change in the game's pause menu (Mods, then the mod's
       name). Add them from modsdk_mod_load; they are listed in that order.
       `key` (letters, digits, '_', '-'; unique per mod) names the value in the
       mod's settings.toml, where the loader keeps it between starts: a setting
       starts at its kept value when it has one, else at the one given here.
       Read it with setting_get; `on_change` (may be NULL) runs when a player
       changes it. Labels are UTF-8. Return MODSDK_OK, MODSDK_E_EXISTS (the key
       is taken) or MODSDK_E_ARGUMENT. */
    /* Off / On; its value is 0 or 1. */
    int (*setting_toggle)(modsdk_mod* self, const char* key, const char* label, int on, modsdk_setting_fn on_change,
                          void* user);
    /* One of `count` labels (2 to 101); its value is the label's index. */
    int (*setting_choice)(modsdk_mod* self, const char* key, const char* label, const char* const* choices,
                          uint32_t count, uint32_t index, modsdk_setting_fn on_change, void* user);
    /* min, min + step, ... up to max (at most 101 values); its value is the number. */
    int (*setting_number)(modsdk_mod* self, const char* key, const char* label, int64_t min, int64_t max, int64_t step,
                          int64_t value, modsdk_setting_fn on_change, void* user);
    /* An entry that runs `on_select` when picked; it has no value. */
    int (*setting_action)(modsdk_mod* self, const char* key, const char* label, modsdk_setting_fn on_select,
                          void* user);
    /* A setting's value now, or `fallback` when the mod has no such setting. */
    int64_t (*setting_get)(modsdk_mod* self, const char* key, int64_t fallback);

    /* ---- API 1.3 ---- */

    /* `fn` runs once per script tick on the game's script thread. */
    int (*tick_add)(modsdk_mod* self, modsdk_tick_fn fn, void* user);
    /* Starts a script on the game's script thread, from its next tick. */
    int (*script_start)(modsdk_mod* self, modsdk_script_fn fn, void* user);
    /* Inside a script: lets the game run, and comes back `ms` milliseconds
       later (0: the next tick). Returns 0, or MODSDK_E_THREAD outside a script. */
    int (*wait)(uint32_t ms);
    /* Calls the native `hash` with `arg_count` argument cells; up to
       `ret_count` result cells are written to `ret` (may be NULL when 0).
       MODSDK_OK, MODSDK_E_NOT_FOUND (no such native in this game build),
       MODSDK_E_THREAD, MODSDK_E_ARGUMENT (too many cells), MODSDK_E_FAULT or
       MODSDK_E_REFUSED. */
    int (*native_call)(modsdk_mod* self, uint64_t hash, const uint64_t* args, uint32_t arg_count, uint64_t* ret,
                       uint32_t ret_count);
    /* A native's hash by its name (e.g. "GET_ENTITY_COORDS"), or 0. */
    uint64_t (*native_hash)(const char* name);
    /* What a native takes and gives, in cells; 0 when it is not known. */
    int (*native_cells)(uint64_t hash, uint32_t* arg_count, uint32_t* ret_count);

    /* ---- API 1.4 ---- */

    /* The quick menu. `page` ids and item keys use letters, digits, '_', '-'
       and '.'; keys are unique per page. A page is made by the first call
       naming it. Return MODSDK_OK, MODSDK_E_EXISTS (the key is taken in that
       page), MODSDK_E_NOT_FOUND (no such page or item) or MODSDK_E_ARGUMENT.
       They may be called from any thread, functions included. */
    /* Names a page: the title above its items (for the main page, the mod's
       line on the first page; the mod's name when not set). */
    int (*menu_page)(modsdk_mod* self, const char* page, const char* title);
    /* A line that opens another page of the mod. */
    int (*menu_submenu)(modsdk_mod* self, const char* page, const char* key, const char* label, const char* target);
    /* Runs `fn` when selected; with `fn` NULL a line of text (change it with
       menu_set_label). */
    int (*menu_action)(modsdk_mod* self, const char* page, const char* key, const char* label, modsdk_menu_fn fn,
                       void* user);
    /* On / off; `fn` gets 1 or 0 when a player flips it. */
    int (*menu_toggle)(modsdk_mod* self, const char* page, const char* key, const char* label, int on, modsdk_menu_fn fn,
                       void* user);
    /* min to max by step (at most 256 steps; left / right), shown with
       `decimals` digits after the point; `fn` gets the value when it changes,
       and again when the line is selected. */
    int (*menu_number)(modsdk_mod* self, const char* page, const char* key, const char* label, double min, double max,
                       double step, double value, int decimals, modsdk_menu_fn fn, void* user);
    /* One of `count` labels (1 to 256; left / right); `fn` gets the index
       when it changes, and again when the line is selected. */
    int (*menu_choice)(modsdk_mod* self, const char* page, const char* key, const char* label,
                       const char* const* choices, uint32_t count, uint32_t index, modsdk_menu_fn fn, void* user);
    int (*menu_set_label)(modsdk_mod* self, const char* page, const char* key, const char* label);
    /* Sets a toggle, number or choice without calling its function (to show
       the game's state). */
    int (*menu_set_value)(modsdk_mod* self, const char* page, const char* key, double value);
    double (*menu_get_value)(modsdk_mod* self, const char* page, const char* key, double fallback);
    /* Removes a page's items, to fill it again (e.g. a list of what is near). */
    int (*menu_clear)(modsdk_mod* self, const char* page);
    /* `fn` runs (key "", value 0) each time a player opens the page, on the
       script thread like the items' functions: to fill or refresh it. */
    int (*menu_on_open)(modsdk_mod* self, const char* page, modsdk_menu_fn fn, void* user);
    /* Opens the quick menu at one of the mod's pages, or closes it (open 0). */
    int (*menu_show)(modsdk_mod* self, const char* page, int open);

    /* ---- API 1.5 ---- */

    /* A function of the game's own by name (e.g. "VehicleSpawn"): its address
       when the loader found it in this game build and its code checked out,
       else NULL. For hooks and reading; call it with game_call. The names and
       what each takes are in the SDK's modsdk/function.hpp. */
    void* (*game_function)(const char* name);
    /* Calls a game function with `arg_count` 8-byte cells (at most 12), on the
       game's script thread only. Each cell goes in both the integer and the
       float register (or the stack slot) of its position, so floats are passed
       as their bits, as natives take them. ret[0] gets rax, ret[1] the low 64
       bits of xmm0. A fault is caught. After a fault near address 0 (something
       gone or not there yet) the function stays usable; after any other, it
       is not called for 1 s, then 10 s, then 60 s if it keeps faulting (it
       gives MODSDK_E_FAULT meanwhile). MODSDK_OK, MODSDK_E_NOT_FOUND, MODSDK_E_THREAD,
       MODSDK_E_ARGUMENT or MODSDK_E_FAULT. */
    int (*game_call)(modsdk_mod* self, const char* name, const uint64_t* args, uint32_t arg_count, uint64_t ret[2]);

    /* ---- API 1.6 ---- */

    /* Asks for async native `hash` (creating a ped, loading text, ...) with
       `arg_count` cells (at most 30): its arguments without the last two, the
       cancellation token and the type id, which the loader adds. The call is
       made soon after (usually the same frame) inside one of the game's
       scripts, where the type id means something. Script thread only. *out
       gets its handle. MODSDK_OK, MODSDK_E_NOT_FOUND (not an async native the
       loader knows in this game build), MODSDK_E_THREAD, MODSDK_E_ARGUMENT or
       MODSDK_E_MEMORY (32 at once per mod). */
    int (*async_start)(modsdk_mod* self, uint64_t hash, const uint64_t* args, uint32_t arg_count,
                       modsdk_async* out);
    /* Where the call is: *state gets a MODSDK_ASYNC_* value. DONE copies up to
       `ret_count` result cells (at most 4; a ped or vehicle is two) to `ret`.
       After DONE or FAILED the handle is freed (the mod's log says why it
       failed). Any thread. MODSDK_OK, or MODSDK_E_NOT_FOUND for a handle that
       is not the mod's or was freed. */
    int (*async_poll)(modsdk_mod* self, modsdk_async call, int* state, uint64_t* ret, uint32_t ret_count);
    /* Drops it: a call not made yet is not made; a result that comes later is
       thrown away. MODSDK_OK or MODSDK_E_NOT_FOUND. */
    int (*async_cancel)(modsdk_mod* self, modsdk_async call);

    /* ---- API 1.7 ---- */

    /* 1 when a line at `level` goes to the mod's log (its log_level lets it
       through), 0 when it would be dropped: skip building it. Any thread. */
    int (*log_enabled)(modsdk_mod* self, modsdk_log_level level);
} modsdk_api;

/* A printf-style line in the mod's log (at most 1023 bytes; longer is cut).
   With a loader older than API 1.7, trace is written as debug and panic as
   error, and every line is formatted. */
static inline void modsdk_logf(const modsdk_api* api, modsdk_mod* self, modsdk_log_level level, const char* format,
                               ...) {
    char line[1024];
    va_list args;
    int is_new = api->minor >= 7 && api->size > (uint32_t)((const char*)&api->log_enabled - (const char*)api);
    if (!is_new) {
        if (level == MODSDK_LOG_TRACE) level = MODSDK_LOG_DEBUG;
        if (level == MODSDK_LOG_PANIC) level = MODSDK_LOG_ERROR;
    } else if (!api->log_enabled(self, level)) {
        return;
    }
    va_start(args, format);
    vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    api->log(self, level, line);
}

typedef uint32_t (*modsdk_mod_api_fn)(void);
typedef int (*modsdk_mod_load_fn)(const modsdk_api* api, modsdk_mod* self);
typedef int (*modsdk_mod_unload_fn)(const modsdk_api* api, modsdk_mod* self);

#define MODSDK_DEFINE_API_EXPORT() \
    MODSDK_EXPORT uint32_t modsdk_mod_api(void) { return MODSDK_API_VERSION; }

#ifdef __cplusplus
}
#endif

#endif /* MODSDK_MODSDK_H */
