// Shared types used throughout the game

#ifndef HEADERS_TYPES_COMMON_H_
#define HEADERS_TYPES_COMMON_H_

#include "enums.h"
#include "util.h"
#include "../dungeon_mode/dungeon_mode_common.h"
#include "../dungeon_mode/enums.h"
#include "file_io.h"
#include "graphics.h"
#include "sound.h"
#include "../files/wan.h"
#include "window.h"

// Parameters used by the NitroSDK to read the ROM.
struct start_module_params {
    void* autoload_list;
    void* autoload_list_end;
    void* autoload_start;
    void* static_bss_start;
    void* static_bss_end;
    uint32_t compressed_static_end;
    uint32_t version_id;
    uint32_t nitrocode_be;
    uint32_t nitrocode_le;
};
ASSERT_SIZE(struct start_module_params, 36);

// Program position info (basically stack trace info) for debug logging.
struct prog_pos_info {
    char* file; // file name
    int line;   // line number
};
ASSERT_SIZE(struct prog_pos_info, 8);

// Metadata describing a single memory block. A block is a chunk of dynamically allocated memory.
// It can contain nothing, an allocated object, or a memory arena that itself contains blocks.
struct mem_block {
    // 0x0: The type of content in this block (see enum memory_alloc_flag).
    uint32_t f_in_use : 1; // Block is reserved and cannot be split to accomodate new allocations
    uint32_t f_object : 1; // Block contains a normal object
    uint32_t f_arena : 1;  // Block contains a memory arena
    uint32_t content_flags_unused : 29;

    // 0x4: Flags passed internally to the memory allocator when this block was allocated
    // (see enum memory_alloc_flag).
    uint32_t f_alloc_in_use : 1; // Block was reserved when allocated
    uint32_t f_alloc_object : 1; // Block was allocated as an object
    // Block was allocated as a memory arena.
    // f_alloc_arena is always used in tandem with f_alloc_in_use, and influences how the
    // allocator tries to locate a free block of memory to allocate. However, the arena will
    // be for private use only, and will be viewed as in use by the allocator until the arena
    // is freed.
    uint32_t f_alloc_arena : 1;
    // Block was allocated as a subarena.
    // An allocation with f_alloc_subarena is used when creating a new global memory arena,
    // and guarantees that f_arena will be set and that f_in_use will NOT be set, which allows
    // blocks to be carved out when the allocator needs memory.
    uint32_t f_alloc_subarena : 1;
    uint32_t allocator_flags_unused : 28;

    // 0x8: Flags passed by the user to the memory allocator API functions when this block was
    // allocated. The least significant byte is reserved for specifying the memory arena to use,
    // and have functionality determined by the arena locator function currently in use by the
    // game. The upper bytes are the same as the internal memory allocator flags
    // (just left-shifted by 8).
    uint32_t user_flags : 8;
    uint32_t f_user_alloc_in_use : 1;   // See f_alloc_in_use
    uint32_t f_user_alloc_object : 1;   // See f_alloc_object
    uint32_t f_user_alloc_arena : 1;    // See f_alloc_arena
    uint32_t f_user_alloc_subarena : 1; // See f_alloc_subarena
    uint32_t user_flags_unused : 20;

    void* data;         // 0xC: Pointer to the start of the memory block
    uint32_t available; // 0x10: Number of free bytes in the memory block. Always a multiple of 4.
    uint32_t used;      // 0x14: Number of used bytes in the memory block. Always a multiple of 4.
};
ASSERT_SIZE(struct mem_block, 24);

// Metadata for a memory arena. A memory arena is a large, contiguous region of memory that can
// be carved up into chunks by the memory allocator as needed (when dynamic allocations are
// requested). An arena starts with one large, vacant block, which gradually gets subdivided as
// allocations are made within the arena.
struct mem_arena {
    // 0x0: The type of content in this arena, as a bitfield (see enum memory_alloc_flag).
    // Always seems to be 2 (corresponding to MEM_OBJECT), which makes sense since an arena
    // is by definition a region where objects can be allocated.
    uint32_t content_flags;
    // 0x4: Pointer to the parent arena if this is a subarena, or null otherwise.
    struct mem_arena* parent;
    struct mem_block* blocks; // 0x8: Array of memory blocks in the arena
    uint32_t n_blocks;        // 0xC: Number of memory blocks in the arena
    uint32_t max_blocks;      // 0x10: Maximum number of memory blocks the arena can hold
    void* data;               // 0x14: Pointer to the start of the memory arena
    uint32_t len;             // 0x18: Total length of the memory arena. Always a multiple of 4.
};
ASSERT_SIZE(struct mem_arena, 28);

// Global table of all heap allocations
struct mem_alloc_table {
    uint32_t n_arenas;              // 0x0: Number of global memory arenas (including subarenas)
    struct mem_arena default_arena; // 0x4: The default memory arena for allocations
    // Not actually sure how long this array is, but has at least 4 elements, and can't have
    // more than 8 because it would overlap with default_arena.data
    // The 4 known arenas are:
    // - The default arena (used for most things, including dungeon mode)
    // - Two ground mode arenas (used in some cases, but not all)
    // - The sound data arena (used by the DSE sound engine)
    struct mem_arena* arenas[8]; // 0x20: Array of global memory arenas
};
ASSERT_SIZE(struct mem_alloc_table, 64);

// Functions to get the desired memory arena for (de)allocation, or null if there's no preference.
// flags has the same meaning as the flags passed to MemAlloc.
typedef struct mem_arena* (*get_alloc_arena_fn_t)(struct mem_arena* arena, uint32_t flags);
typedef struct mem_arena* (*get_free_arena_fn_t)(struct mem_arena* arena, void* ptr);

struct mem_arena_getters {
    get_alloc_arena_fn_t get_alloc_arena; // Arena to be used by MemAlloc and friends
    get_free_arena_fn_t get_free_arena;   // Arena to be used by MemFree
};
ASSERT_SIZE(struct mem_arena_getters, 8);

typedef bool (*menu_entry_fn_t)(void);
typedef void (*menu_exit_fn_t)(void);
typedef int (*menu_update_fn_t)(void);

struct menu_load_entry {
    enum overlay_group_id group;   // 0x0
    menu_entry_fn_t entrypoint;    // 0x4
    menu_exit_fn_t destructor;     // 0x8
    menu_update_fn_t frame_update; // 0xC
};
ASSERT_SIZE(struct menu_load_entry, 16);

// Struct containing information about an overlay. The entries are copied from y9.bin.
struct overlay_info_entry {
    int overlay_id;                // 0x0
    int ram_address;               // 0x4
    int size;                      // 0x8
    int bss_size;                  // 0xC: Size of BSS data region
    int static_init_start_address; // 0x10
    int static_init_end_address;   // 0x14
    int file_id;                   // 0x18: File ID of this overlay in the ROM's FAT
    int unused;                    // 0x1C: Always zero
};
ASSERT_SIZE(struct overlay_info_entry, 32);

// This seems to be a simple structure used with utility functions related to managing items
// in bulk, such as in the player's bag, storage, and Kecleon shops.
struct bulk_item {
    struct item_id_16 id;
    uint16_t quantity; // Definitely in some contexts, but not verified in all
};
ASSERT_SIZE(struct bulk_item, 4);

// Type matchup table, not including TYPE_NEUTRAL.
// Note that Ghost's immunities seem to be hard-coded elsewhere. In this table, both Normal and
// Fighting are encoded as neutral against Ghost.
//
// Row index corresponds to the attack type and the column index corresponds to the defender type.
// C-style access: type_matchup_table[attack_type][target_type] or
// *(&type_matchup_table[0][0] + attack_type*18 + target_type)
struct type_matchup_table {
    struct type_matchup_16 matchups[18][18];
};
ASSERT_SIZE(struct type_matchup_table, 648);

// Type matchup combinator table, for combining two type matchups into one.
// This table is symmetric, and maps (type_matchup, type_matchup) -> type_matchup
struct type_matchup_combinator_table {
    enum type_matchup combination[4][4];
};
ASSERT_SIZE(struct type_matchup_combinator_table, 64);

// In the move data, the target and range are encoded together in the first byte of a single
// two-byte field. The target is the lower half, and the range is the upper half.
#pragma pack(push, 2)
struct move_target_and_range {
    enum move_target target : 4;
    enum move_range range : 4;
    enum move_ai_condition ai_condition : 4;
    uint16_t unused : 4; // At least I'm pretty sure this is unused...
};
ASSERT_SIZE(struct move_target_and_range, 2);
#pragma pack(pop)

// Data for a single move
struct move_data {
    uint16_t base_power;                          // 0x0
    struct type_id_8 type;                        // 0x2
    struct move_category_8 category;              // 0x3
    struct move_target_and_range target_range;    // 0x4
    struct move_target_and_range ai_target_range; // 0x6: Target/range as seen by the AI
    uint8_t pp;                                   // 0x8
    uint8_t ai_weight; // 0x9: Possibly. Weight for AI's random move selection
    // 0xA: Both accuracy values are used to calculate the move's actual accuracy.
    // See the PMD Info Spreadsheet.
    uint8_t accuracy1;
    uint8_t accuracy2; // 0xB
    // 0xC: If this move has a random chance AI condition (see enum move_ai_condition),
    // this is the chance that the AI will consider a potential target as elegible
    uint8_t ai_condition_random_chance;
    uint8_t strikes;              // 0xD: Number of times the move hits (i.e. for multi-hit moves)
    uint8_t max_ginseng_boost;    // 0xE: Maximum possible Ginseng boost for this move
    uint8_t crit_chance;          // 0xF: The base critical hit chance
    bool reflected_by_magic_coat; // 0x10
    bool can_be_snatched;         // 0x11
    bool fails_while_muzzled;     // 0x12
    // 0x13: Seems to be used by the AI with Status Checker for using moves against frozen monsters
    bool ai_can_use_against_frozen;
    bool usable_while_taunted; // 0x14
    // 0x15: Index in the string files of the range string to be displayed in the move info screen
    uint8_t range_string_idx;
    struct move_id_16 id; // 0x16
    // 0x18: Index in the string files of the message string to be displayed in the dungeon message
    // log when a move is used. E.g., the default (0) is "[User] used [move]!"
    uint16_t message_string_idx;
};
ASSERT_SIZE(struct move_data, 26);

// The move data table, as contained within /BALANCE/waza_p.bin, and when loaded into memory.
struct move_data_table {
    struct move_data entries[559];
};
ASSERT_SIZE(struct move_data_table, 14534);

// Reduced version of dungeon_mode::move that stores less info
// Dungeon mode might also use these entries sometimes
struct ground_move {
    // 0x0: flags: 1-byte bitfield
    // See move::flags0 for details
    bool f_exists : 1;
    bool f_subsequent_in_link_chain : 1;
    bool f_enabled_for_ai : 1;
    bool f_set : 1;
    bool f_last_used : 1; // unconfirmed, but probably the same as struct move
    bool f_disabled : 1;
    uint8_t flags_unk6 : 2;

    undefined field_0x1;  // Probably padding since it doesn't get initialized
    struct move_id_16 id; // 0x2
    uint8_t ginseng;      // 0x4: Ginseng boost
    undefined field_0x5;  // Probably padding since it doesn't get initialized
};
ASSERT_SIZE(struct ground_move, 6);

// Used to store monster data in ground mode
// (Team members in the assembly, guest pokémon, etc.)
// Dungeon mode might also use these entries sometimes
struct ground_monster {
    // 0x0: flags: 1-byte bitfield
    bool f_is_valid : 1; // True if the entry is valid
    // Seems to be true for all new monsters recruited during the current play session,
    // until the player ends the session by returning to the top menu (for example, by
    // saving and returning to the top menu from a save point, by saving and then
    // manually restarting the console, or by quicksaving within a dungeon). It's
    // probably not saved in the save file?
    bool f_recruited_this_session : 1;
    uint8_t flags_unk2 : 6;
    int8_t level;                  // 0x1: Monster level
    struct dungeon_id_8 joined_at; // 0x2
    uint8_t joined_at_floor;       // 0x3: See struct monster::joined_at_floor
    struct monster_id_16 id;       // 0x4: Monster ID
    int8_t level_at_first_evo;     // 0x6: Level upon first evolution, or 0 if not applicable
    int8_t level_at_second_evo;    // 0x7: Level upon second evolution, or 0 if not applicable
    uint16_t iq;                   // 0x8
    uint16_t max_hp;               // 0xA
    uint8_t offensive_stats[2];    // 0xC: {atk, sp_atk}
    uint8_t defensive_stats[2];    // 0xE: {def, sp_def}
    int exp;                       // 0x10
    // 0x14: Bitvector that keeps track of which IQ skills the monster has enabled.
    // See enum iq_skill_id for the meaning of each bit.
    uint32_t iq_skill_flags[3];
    struct tactic_id_8 tactic; // 0x20
    undefined field_0x21;
    struct ground_move moves[4]; // 0x22
    char name[10];               // 0x3A: Display name of the monster
};
ASSERT_SIZE(struct ground_monster, 68);

// Stores information about active team members, including those from special episodes.
// A lot of the fields seem to be analogous to fields on struct monster.
struct team_member {
    // 0x0: flags: 1-byte bitfield
    bool f_is_valid : 1;
    bool f_is_valid_ground_mode_npc : 1;
    uint8_t flags_unk1 : 6;

    bool is_leader;                // 0x1
    uint8_t level;                 // 0x2
    struct dungeon_id_8 joined_at; // 0x3
    uint8_t joined_at_floor;       // 0x4
    undefined field_0x5;
    uint16_t iq;          // 0x6
    int16_t member_index; // 0x8: Index in the list of all team members (not just the active ones)
    int16_t team_index;   // 0xA: In order by team lineup
    struct monster_id_16 id;    // 0xC
    uint16_t current_hp;        // 0xE
    uint16_t max_hp;            // 0x10
    uint8_t offensive_stats[2]; // 0x12: {atk, sp_atk}
    uint8_t defensive_stats[2]; // 0x14: {def, sp_def}
    undefined field_0x16;
    undefined field_0x17;
    int exp;              // 0x18
    struct move moves[4]; // 0x1C
    undefined field_0x3C;
    undefined field_0x3D;
    struct item held_item;         // 0x3E
    int16_t belly;                 // 0x44: Integer part
    int16_t belly_thousandths;     // 0x46
    int16_t max_belly;             // 0x48: Integer part
    int16_t max_belly_thousandths; // 0x4A
    // 0x4C: Bitvector that keeps track of which IQ skills the monster has enabled.
    // See enum iq_skill_id for the meaning of each bit.
    uint32_t iq_skill_flags[3];
    struct tactic_id_8 tactic; // 0x58
    undefined field_0x59;
    int16_t hidden_power_base_power;    // 0x5A
    struct type_id_8 hidden_power_type; // 0x5C
    undefined field_0x5D;               // Gets copied to monster->field_0x47.
    char name[10];                      // 0x5E: Display name of the monster
};
ASSERT_SIZE(struct team_member, 104);

// Table with information about all team members, which are active, and on which teams
struct team_member_table {
    // 0x0: List of all recruited team members. Appears to be in chronological order of recruitment.
    //
    // The first two entries are fixed to the hero and partner. The next three entries are reserved
    // for special episode main characters, which differ (and will be updated here) depending on the
    // special episode. For example, in SE5, the third entry becomes Grovyle, with the fourth and
    // fifth entries becoming Dusknoir after progressing far enough into the special episode.
    //
    // Subsequent entries are normal recruits. If a member is released, all subsequent members will
    // be shifted up, so there should be no gaps in the list.
    struct ground_monster members[555];
    // 0x936C: Currently active team members for each team, listed in team order. The first index is
    // the team ID (see enum team_id), the second is the roster index within the given team.
    //
    // This struct is updated relatively infrequently. For example, in dungeon mode, it's typically
    // only updated at the start of the floor; refer to DUNGEON_STRUCT instead for live data.
    struct team_member active_team_rosters[3][4];
    // 0x984C: Pointer into active_team_rosters for the currently active team, i.e.,
    // &active_team_rosters[active_team]
    struct team_member* active_roster;
    // 0x9850: Number of active members on TEAM_MAIN
    int16_t number_active_team_members_main;
    // 0x9852: Number of active members on TEAM_SPECIAL_EPISODE
    int16_t number_active_team_members_se;
    // 0x9854: Number of active members on TEAM_RESCUE
    int16_t number_active_team_members_rescue;
    // 0x9856: member indexes (into the members array) for the active rosters of each team
    int16_t active_team_roster_member_idxs[3][4];
    undefined field_0x986e;
    undefined field_0x986f;
    // 0x9870: Pointer into active_team_roster_member_idxs for the currently active team, i.e.,
    // &active_team_roster_member_idxs[active_team]
    int16_t* active_roster_member_idxs;
    undefined field_0x9874;       // Related to TEAM_MAIN (Guess)
    undefined field_0x9875;       // Related to TEAM_SPECIAL_EPISODE
    undefined field_0x9876;       // Related to TEAM_RESCUE
    struct team_id_8 active_team; // 0x9877: Currently active team
    undefined4 field_0x9878;      // Somehow related to explorer maze team.
    undefined4 field_0x987C;      // Somehow related to explorer maze team.
    // 0x9880: language type of explorer maze team
    int8_t explorer_maze_team_native_language;
    undefined field_0x9881; // Somehow related to explorer maze team.
    // 0x9882: Name of the explorer maze team. If the native language of the team doesn't match
    // our native language, use the default team name ("Pokémones" for NA) for the explorer
    // maze team. When initally saving the team name, it will use all 20 bytes, but when
    // copying the name to use in game, it will only use the first 10 bytes.
    char explorer_maze_team_name[20];
    undefined field_0x9896; // Padding?
    undefined field_0x9897; // Padding?
    // 0x9898: The 4 explorer maze monsters from selecting 'Team Trade'.
    struct ground_monster explorer_maze_monsters[4];
};
ASSERT_SIZE(struct team_member_table, 39336);

// Contains information about a monster's level-up data at a certain level
struct level_up_entry {
    uint32_t total_exp; // 0x0: Total EXP required to reach this level
    uint16_t hp;        // 0x4: HP increase
    uint8_t atk;        // 0x6: Atk increase
    uint8_t sp_atk;     // 0x7: Sp. Atk increase
    uint8_t def;        // 0x8: Def increase
    uint8_t sp_def;     // 0x9: Sp. Def increase
    undefined field_0xA;
    undefined field_0xB;
};
ASSERT_SIZE(struct level_up_entry, 12);

// A common structure for pairs of dungeon/floor values
struct dungeon_floor_pair {
    struct dungeon_id_8 dungeon_id;
    uint8_t floor_id;
};
ASSERT_SIZE(struct dungeon_floor_pair, 2);

// Unknown struct included in the dungeon_init struct (see below)
struct unk_dungeon_init {
    undefined field_0x0;
    undefined field_0x1;
    undefined field_0x2;
    undefined field_0x3;
    undefined field_0x4;
    undefined field_0x5;
    undefined field_0x6;
    undefined field_0x7;
    undefined field_0x8;
    undefined field_0x9;
    undefined field_0xA;
    undefined field_0xB;
    undefined field_0xC;
    undefined field_0xD;
    undefined field_0xE;
    undefined field_0xF;
    undefined field_0x10;
    undefined field_0x11;
    undefined field_0x12;
    undefined field_0x13;
    undefined field_0x14;
    undefined field_0x15;
    undefined field_0x16;
    undefined field_0x17;
    undefined field_0x18;
    undefined field_0x19;
    undefined field_0x1A;
    undefined field_0x1B;
    undefined field_0x1C;
    undefined field_0x1D;
    undefined field_0x1E;
    undefined field_0x1F;
    undefined field_0x20;
    undefined field_0x21;
    undefined field_0x22;
    undefined field_0x23;
    undefined field_0x24;
    undefined field_0x25;
    undefined field_0x26;
    undefined field_0x27;
    undefined field_0x28;
    undefined field_0x29;
    undefined field_0x2A;
    undefined field_0x2B;
    undefined field_0x2C;
    undefined field_0x2D;
    undefined field_0x2E;
    undefined field_0x2F;
    undefined field_0x30;
    undefined field_0x31;
    undefined field_0x32;
    undefined field_0x33;
    undefined field_0x34;
    undefined field_0x35;
    undefined field_0x36;
    undefined field_0x37;
    undefined field_0x38;
    undefined field_0x39;
    undefined field_0x3A;
    undefined field_0x3B;
    undefined field_0x3C;
    undefined field_0x3D;
    undefined field_0x3E;
    undefined field_0x3F;
    undefined field_0x40;
    undefined field_0x41;
    undefined field_0x42;
    undefined field_0x43;
    undefined field_0x44;
    undefined field_0x45;
    undefined field_0x46;
    undefined field_0x47;
    undefined field_0x48;
    undefined field_0x49;
    undefined field_0x4A;
    undefined field_0x4B;
    undefined field_0x4C;
    undefined field_0x4D;
    undefined field_0x4E;
    undefined field_0x4F;
    undefined field_0x50;
    undefined field_0x51;
    undefined field_0x52;
    undefined field_0x53;
    undefined field_0x54;
    undefined field_0x55;
    undefined field_0x56;
    undefined field_0x57;
    undefined field_0x58;
    undefined field_0x59;
    undefined field_0x5A;
    undefined field_0x5B;
    undefined field_0x5C;
    undefined field_0x5D;
    undefined field_0x5E;
    undefined field_0x5F;
    undefined field_0x60;
    undefined field_0x61;
    undefined field_0x62;
    undefined field_0x63;
    undefined field_0x64;
    undefined field_0x65;
    undefined field_0x66;
    undefined field_0x67;
    undefined field_0x68;
    undefined field_0x69;
    undefined field_0x6A;
    undefined field_0x6B;
    undefined field_0x6C;
    undefined field_0x6D;
    undefined field_0x6E;
    undefined field_0x6F;
    undefined field_0x70;
    undefined field_0x71;
    undefined field_0x72;
    undefined field_0x73;
    undefined field_0x74;
    undefined field_0x75;
    undefined field_0x76;
    undefined field_0x77;
    undefined field_0x78;
    undefined field_0x79;
    undefined field_0x7A;
    undefined field_0x7B;
    undefined field_0x7C;
    undefined field_0x7D;
    undefined field_0x7E;
    undefined field_0x7F;
    undefined field_0x80;
    undefined field_0x81;
    undefined field_0x82;
    undefined field_0x83;
    undefined field_0x84;
    undefined field_0x85;
    undefined field_0x86;
    undefined field_0x87;
    undefined field_0x88;
    undefined field_0x89;
    undefined field_0x8A;
    undefined field_0x8B;
    undefined field_0x8C;
    undefined field_0x8D;
    undefined field_0x8E;
    undefined field_0x8F;
    undefined field_0x90;
    undefined field_0x91;
    undefined field_0x92;
    undefined field_0x93;
    undefined field_0x94;
    undefined field_0x95;
    undefined field_0x96;
    undefined field_0x97;
    undefined field_0x98;
    undefined field_0x99;
    undefined field_0x9A;
    undefined field_0x9B;
    undefined field_0x9C;
    undefined field_0x9D;
    undefined field_0x9E;
    undefined field_0x9F;
    undefined field_0xA0;
    undefined field_0xA1;
    undefined field_0xA2;
    undefined field_0xA3;
    undefined field_0xA4;
    undefined field_0xA5;
    undefined field_0xA6;
    undefined field_0xA7;
    undefined field_0xA8;
    undefined field_0xA9;
    undefined field_0xAA;
    undefined field_0xAB;
    undefined field_0xAC;
    undefined field_0xAD;
    undefined field_0xAE;
    undefined field_0xAF;
    undefined field_0xB0;
    undefined field_0xB1;
    undefined field_0xB2;
    undefined field_0xB3;
    undefined field_0xB4;
    undefined field_0xB5;
    undefined field_0xB6;
    undefined field_0xB7;
    undefined field_0xB8;
    undefined field_0xB9;
    undefined field_0xBA;
    undefined field_0xBB;
    undefined field_0xBC;
    undefined field_0xBD;
    undefined field_0xBE;
    undefined field_0xBF;
    undefined field_0xC0;
    undefined field_0xC1;
    undefined field_0xC2;
    undefined field_0xC3;
    undefined field_0xC4;
    undefined field_0xC5;
    undefined field_0xC6;
    undefined field_0xC7;
    undefined field_0xC8;
    undefined field_0xC9;
    undefined field_0xCA;
    undefined field_0xCB;
    undefined field_0xCC;
    undefined field_0xCD;
    undefined field_0xCE;
    undefined field_0xCF;
    undefined field_0xD0;
    undefined field_0xD1;
    undefined field_0xD2;
    undefined field_0xD3;
    undefined field_0xD4;
    undefined field_0xD5;
    undefined field_0xD6;
    undefined field_0xD7;
    undefined field_0xD8;
    undefined field_0xD9;
    undefined field_0xDA;
    undefined field_0xDB;
    undefined field_0xDC;
    undefined field_0xDD;
    undefined field_0xDE;
    undefined field_0xDF;
    undefined field_0xE0;
    undefined field_0xE1;
    undefined field_0xE2;
    undefined field_0xE3;
    undefined field_0xE4;
    undefined field_0xE5;
    undefined field_0xE6;
    undefined field_0xE7;
};
ASSERT_SIZE(struct unk_dungeon_init, 232);

struct dungeon_init_main {
    struct dungeon_id_8 id; // 0x0: Copied into dungeon::id
    uint8_t floor;          // 0x1: Copied into dungeon::floor
    // 0x2 index of the dungeon. Indexes are mapped to IDs in DUNGEON_SWAP_ID_TABLE
    // Copied into dungeon::field_0x74C, might be related to the dungeon being conquered or
    // the fixed room overrides.
    uint16_t dungeon_idx;
    undefined field_0x4;
    bool nonstory_flag;      // 0x5: Copied into dungeon::nonstory_flag
    bool recruiting_enabled; // 0x6: Copied into dungeon::recruiting_enabled
    // 0x7: If true, dungeon::recruiting_enabled gets set to false. Overrides recruiting_enabled.
    bool force_disable_recruiting;
    // 0x8 Pokemon show up in potential recruits, (inferred by assignment from performance progress
    // flag 6) Copied into dungeon::field_0x75A
    bool show_potential_recruits; // Copied into dungeon::field_0x75A
    // 0x9: Whether team name is shown, (inferred by assignment from performance progress flag 1)
    // Copied into dungeon::field_0x75B, but the value is immediately overwritten with TRUE.
    bool show_team_name;
    bool send_home_disabled;        // 0xA: Copied into dungeon::send_home_disabled
    bool hidden_land_flag;          // 0xB: Copied into dungeon::hidden_land_flag
    bool skip_faint_animation_flag; // 0xC: Copied into dungeon::skip_faint_animation_flag
    // 0xD: Copied into dungeon::dungeon_objective. Read as a signed byte (?).
    struct dungeon_objective_8 dungeon_objective;
    int8_t field_0xE;
    bool has_guest_pokemon; // 0xF: If true, a guest pokémon will be added to your team
    bool send_help_item;    // 0x10: If true, you recive an item at the start of the dungeon
    bool show_rescues_left; // 0x11: If true, you get a message saying how many rescue chances you
                            // have left
    int8_t field_0x12;
    undefined field_0x13;
    // 0x14
    // [EU]0x22DF920 loads this as a word
    // [EU]0x22DFBAC loads this as a signed byte
    // ???
    undefined4 field_0x14; // Copied into dungeon::field_0x750
    // 0x18: The dungeon PRNG preseed? Copied into dungeon::prng_preseed_23_bit and
    // dungeon::rescue_prng_preseed_23_bit.
    uint32_t prng_preseed_23_bit;
    // 0x1C: Array containing the list of quest pokémon that will join the team in the dungeon
    // (max 2)
    struct ground_monster guest_pokemon[2];
    // 0xA4: Used as a base address at [EU]0x22E0354 and [EU]0x22E03AC.
    // It's probably a separate struct.
    undefined field_0xA4;
    undefined field_0xA5;
    undefined field_0xA6;
    undefined field_0xA7;
    // 0xA8: ID of the item to give to the player if send_help_item is true
    struct item_id_16 help_item;
    undefined field_0xAA;
    undefined field_0xAB;
    // 0xAC: Controls which version of the dungeon to load. Gets copied into
    // dungeon::dungeon_game_version_id. Uncertain when the game decides to load the
    // Time/Darkness version of dungeons.
    enum game_id dungeon_game_version_id;
};
ASSERT_SIZE(struct dungeon_init_main, 176);

// A struct used to init certain values in the dungeon struct when entering dungeon mode.
// Gets initialized in ground mode.
struct dungeon_init {
    struct dungeon_init_main main; // 0x0
    undefined4 field_0xB0;
    undefined field_0xB4; // Gets set to dungeon::id during dungeon init
    undefined field_0xB5; // Gets set to dungeon::floor during dungeon init
    undefined field_0xB6;
    undefined field_0xB7;
    // 0xB8: Used as a base address at [EU]0x22E0ABC.
    // It's probably a separate struct.
    undefined field_0xB8; // Gets set to dungeon::id during dungeon init
    undefined field_0xB9; // Gets set to dungeon::floor during dungeon init
    undefined field_0xBA;
    undefined field_0xBB;
    undefined4 field_0xBC;
    // 0xC0: Used as a base address at [EU]0x22E0A4C
    struct unk_dungeon_init field_0xC0;
    undefined field_0x1A8;
    // Probably padding, these bytes aren't accessed by the funtion that inits this struct
    undefined field_0x1A9;
    undefined field_0x1AA;
    undefined field_0x1AB;
};
ASSERT_SIZE(struct dungeon_init, 428);

// Unverified, ported from Irdkwia's notes
struct dungeon_unlock_entry {
    struct dungeon_id_8 dungeon_id;
    uint8_t scenario_balance_min;
};
ASSERT_SIZE(struct dungeon_unlock_entry, 2);

// Unverified, ported from Irdkwia's notes
struct dungeon_return_status {
    bool flag;
    uint8_t _padding;
    int16_t string_id;
};
ASSERT_SIZE(struct dungeon_return_status, 4);

// Structure describing various player progress milestones?
// Ported directly from Irdkwia's notes. The only confirmed thing is the struct size.
struct global_progress {
    undefined unk_pokemon_flags1[148];        // 0x0: unused
    undefined field_0x94[4];                  // 0x94
    undefined unk_pokemon_flags2[148];        // 0x98: used
    undefined exclusive_pokemon_flags[23];    // 0x12C: partially used, only for Time/Darkness
    undefined dungeon_max_reached_floor[180]; // 0x143: used
    undefined field_0x1f7;                    // unused
    undefined4 nb_adventures;                 // 0x1F8: used
    undefined field_0x1fc[16];                // unknown/unused
};
ASSERT_SIZE(struct global_progress, 524);

// The adventure log structure.
struct adventure_log {
    uint32_t completion_flags[4];            // 0x0
    uint32_t nb_dungeons_cleared;            // 0x10
    uint32_t nb_friend_rescues;              // 0x14
    uint32_t nb_evolutions;                  // 0x18
    uint32_t nb_eggs_hatched;                // 0x1C
    uint32_t successful_steals;              // 0x20: Unused in Sky
    uint32_t nb_faints;                      // 0x24
    uint32_t nb_victories_on_one_floor;      // 0x28
    uint32_t pokemon_joined_counter;         // 0x2C
    uint32_t pokemon_battled_counter;        // 0x30
    uint32_t moves_learned_counter;          // 0x34
    uint32_t nb_big_treasure_wins;           // 0x38
    uint32_t nb_recycled;                    // 0x3C
    uint32_t nb_gifts_sent;                  // 0x40
    uint32_t pokemon_joined_flags[37];       // 0x44
    uint32_t pokemon_battled_flags[37];      // 0xD8
    uint32_t moves_learned_flags[17];        // 0x16C
    uint32_t items_acquired_flags[44];       // 0x1B0
    uint32_t special_challenge_flags;        // 0x260
    uint32_t sentry_duty_game_points[5];     // 0x264
    struct dungeon_floor_pair current_floor; // 0x278
    uint16_t padding;                        // 0x27A
};
ASSERT_SIZE(struct adventure_log, 636);

struct monster_synth_data {
    // 0x0: Number of Exclusive Items Checked
    int32_t num_items_looped;
    // 0x4: Sum of all num_to_trade in stored templates
    int32_t total_num_to_trade;
    // 0x8: synth_templates with exclusive items applicable to the species
    struct synth_template* applicable_templates[5];
};
ASSERT_SIZE(struct monster_synth_data, 28);

struct type_synth_data {
    // 0x0: A list of which pokemon types can have exclusive items.
    // For determining applicability of type-specific exclusive items.
    // Croagunk doesn't sell these, because no templates for type-specific items are present.
    bool type_is_available[20];
};
ASSERT_SIZE(struct type_synth_data, 20);

struct baby_exclusive_item_pair {
    struct item_id_16 exc_item_id;
    struct monster_id_16 baby_monster;
};
ASSERT_SIZE(struct baby_exclusive_item_pair, 4);

struct synth_template {
    // 0x0: Item ID of the exclusive item.
    struct item_id_16 exc_item_id;
    // 0x2: Weight for that item to appear in the swap shop.
    int16_t item_weight;
    // 0x4: Number of items required to trade for that item in the shop. Seems to match even for
    // items with specific requirements.
    int16_t num_to_trade;
    // 0x6: Minimum $SCENARIO_BALANCE_FLAG value for it to spawn.
    // Only used for the Water Float (6) and the Phione/Manaphy items (7).
    int16_t min_balance_flag;
};
ASSERT_SIZE(struct synth_template, 8);

// Structure of SYNTH/synth.bin file, which is used for the Croagunk Swap Shop.
struct synth_file {
    // The last 4 templates appear to be empty, with 0 weight.
    struct synth_template synth_templates[784];
};
ASSERT_SIZE(struct synth_file, 6272);

struct exclusive_item_stat_boost_entry {
    int8_t atk;
    int8_t def;
    int8_t sp_atk;
    int8_t sp_def;
};
ASSERT_SIZE(struct exclusive_item_stat_boost_entry, 4);

struct exclusive_item_effect_entry {
    struct exclusive_item_effect_id_8 effect_id;
    uint8_t foreign_idx; // Index into other tables
};
ASSERT_SIZE(struct exclusive_item_effect_entry, 2);

struct rankup_table_entry {
    undefined field_0x0;
    undefined field_0x1;
    undefined field_0x2;
    undefined field_0x3;
    int field_0x4;
    int field_0x8;
    int16_t field_0xc;
    undefined field_0xe;
    undefined field_0xf;
};
ASSERT_SIZE(struct rankup_table_entry, 16);

// Contains the data for a single mission
struct mission {
    struct mission_status_8 status; // 0x0
    struct mission_type_8 type;     // 0x1
    union mission_subtype subtype;  // 0x2
    undefined field_0x3;
    struct dungeon_id_8 dungeon_id; // 0x4
    uint8_t floor;                  // 0x5
    undefined field_0x6;            // Likely padding
    undefined field_0x7;            // Likely padding
    // 0x8: A random value determined by FUN_0205146C [EU], which is used to
    // randomly generate the mission title and description.
    int description_id;
    uint8_t unique_map_id; // 0xC: for challenges/treasure hunts/certain outlaws
    undefined field_0xd;
    struct monster_id_16 client; // 0xE: For challenge letter missions, stores the leader
    // 0x10: For non-legendary challenge letter missions, stores the second team member
    struct monster_id_16 target;
    // 0x12: For non-legendary challenge letter missions, stores the third team member
    struct monster_id_16 outlaw_backup_species;
    struct item_id_16 item_wanted;            // 0x14
    struct mission_reward_type_8 reward_type; // 0x16
    undefined field_0x17;
    struct item_id_16 item_reward;                      // 0x18
    struct mission_restriction_type_8 restriction_type; // 0x1A
    undefined field_0x1b;
    union mission_restriction restriction; // 0x1C
    undefined field_0x1e;
    undefined field_0x1f;
};
ASSERT_SIZE(struct mission, 32);

struct mission_floors_forbidden {
    uint8_t field_0x0;
    uint8_t field_0x1;
};
ASSERT_SIZE(struct mission_floors_forbidden, 2);

// Information about a valid mission; a list of these structs is stored in and directly loaded from
// RESCUE/rescue.bin at 0x20, where 481 of these structs exist. These are used to select a string
// from MISSION_STRING_IDS at random, to provide variance to mission flavor text.
struct rescue_str_variant_group {
    // 0x0: Index of MISSION_STRING_IDS the group starts from.
    uint16_t starting_index;
    // 0x2: Number of other MISSION_STRING_IDS entries the group contains. A random int on the range
    // [0, group_size) is added to starting_index to produce the final MISSION_STRING_ID entry.
    // This final index is reused to select an index in rescue_str_continuity_table
    uint16_t group_size;
};
ASSERT_SIZE(struct rescue_str_variant_group, 4);

// Information about a valid mission; a list of these structs is stored in and directly loaded from
// RESCUE/rescue.bin at 0x7C0, where 964 of these structs exist. These correspond to each string in
// MISSION_STRING_IDS, and determines whether other strings should be appended to them.
struct rescue_str_continuity {
    /* This field is interpreted as follows:
     * If 0xFFFF, there is no next string.
     * If 0x1NNN, index 0xNNN is for a summary string, NOT a title string.
     * If 0x0NNN, index 0xNNN is for a title string, NOT a summary string.
     */
    uint16_t next_variant_table_id;
};
ASSERT_SIZE(struct rescue_str_continuity, 2);

// Information about a valid mission; a list of these structs is stored in and directly loaded from
// RESCUE/rescue.bin at 0x1560, where 600 of these structs exist. These are templates for mission
// generation, which are categorized by mission_weighted_category above.
struct mission_template {
    // 0x0: Points to an index for mission_title_groups and mission_summary_groups
    // These structs contain data for an appropriate range of titles/summaries
    // for the mission template from MISSION_STRING_IDS.
    uint16_t text_string_offset;
    // 0x2: Called in a switch case at 0x0205DED4 [EU] during mission generation
    // which affect how the template_item_data are interpreted
    struct mission_template_item_case_16 item_case;
    // 0x4: Ignored if mission_template_item_case is not "0x2".
    // If not ignored, stores a table index.
    union mission_template_item_data template_item_data_1;
    // 0x6: Ignored if mission_template_item_case is "0x4".
    // Usually stores the item_id of an item used in the mission.
    // Can instead store a table index.
    union mission_template_item_data template_item_data_2;
    // 0x8: Called in a switch case at 0x0205DED4 [EU] during mission generation
    // For legendary challenge missions, is also used as a boolean to indicate whether or not
    // accepting the mission unlocks its dungeon.
    struct mission_template_dungeon_case_16 dungeon_case;
    // 0xA: Always Zero in the template, not referenced during mission generation.
    undefined field_0xa;
    // 0xB: Always Zero in the template, not referenced during mission generation.
    undefined field_0xb;
    // 0xC: Dungeon this mission is restricted to, or 0xFF if none.
    // Use is governed by mission_template_dungeon_case
    int16_t restricted_dungeon;
    // 0xE: Called in a switch case at 0x0205D8C4 [EU] during mission generation
    struct mission_template_client_case_16 client_case;
    // 0x10: Ignored if mission_template_client_case is not "0x2"
    // If not ignored, stores a table index.
    union mission_template_client_data template_client_data_1;
    // 0x12: Ignored if mission_template_client_case is "0x4"
    // For challenge letter missions, stores the leader (who is ALSO the client)
    // Usually stores a monster_id, but could instead store a table index.
    union mission_template_client_data template_client_data_2;
    // 0x14: Called in a looped switch case at 0x0205DBEC[EU] during mission generation
    struct mission_template_target_case_16 target_case;
    // 0x16: Ignored if mission_template_target_case (at 0x14) is not "0x2"
    union mission_template_target_data template_target_data_1;
    // 0x18: Ignored if mission_template_target_case (at 0x14) is "0x4" or "0x6"
    // For non-legendary challenge letter missions, stores the second team member
    union mission_template_target_data template_target_data_2;
    // 0x1A: Called in the same looped switch case at 0x0205DBEC[EU] during mission generation
    struct mission_template_target_case_16 target_backup_case;
    // 0x1C: Ignored if mission_template_target_case (at 0x1A) is not "0x2"
    union mission_template_target_data target_backup_data_1;
    // 0x1E: Ignored if mission_template_target_case (at 0x1A) is "0x4" or "0x6"
    // For non-legendary challenge letter missions, stores the third team member
    union mission_template_target_data target_backup_data_2;
    struct mission_type_8 type;    // 0x20
    union mission_subtype subtype; // 0x21
};
ASSERT_SIZE(struct mission_template, 34);

// Information valid mission; a list of these structs is stored in and directly loaded from
// RESCUE/rescue.bin at 0x6520, where 40 of these structs exist. One of these categories is picked
// at random during mission generation, after which a template is chosen from within that category.
struct mission_weighted_category {
    // 0x0: Weight for this category to appear on the Job Board
    uint16_t job_board_weight;
    // 0x2: Weight for this category to appear on the Outlaw Board
    uint16_t outlaw_board_weight;
    // 0x4: Weight for this category to appear from a client in Spinda's Cafe
    uint16_t cafe_weight;
    // 0x6: Weight for this category to appear in a bottle on the beach
    uint16_t bottle_weight;
    // 0x8: Minimum Guild Rank required for this category to be considered
    uint8_t minimum_rank;
    // 0x9: Minimum SCENARIO_BALANCE_FLAG required for this category to be considered.
    // Is 0x2 for the gabite scale mission category, and 0x0 for all other categories.
    uint8_t min_scenario_balance;
    // 0xA: Boolean for whether Secret Rank is required for this mission.
    uint16_t secret_rank_needed;
    // 0xC: Number of mission_template structs within this category
    uint16_t number_of_templates;
    // 0xE: Index of the first mission_template struct within this category
    uint16_t first_template_index;
};
ASSERT_SIZE(struct mission_weighted_category, 16);

// Unverified, ported from Irdkwia's notes
struct quiz_answer_points_entry {
    undefined field_0x0;
    undefined field_0x1;
    undefined field_0x2;
    undefined field_0x3;
    undefined field_0x4;
    undefined field_0x5;
    undefined field_0x6;
    undefined field_0x7;
    undefined field_0x8;
    undefined field_0x9;
    undefined field_0xa;
    undefined field_0xb;
    undefined field_0xc;
    undefined field_0xd;
    undefined field_0xe;
    undefined field_0xf;
};
ASSERT_SIZE(struct quiz_answer_points_entry, 16);

// Unverified, ported from Irdkwia's notes
struct status_description {
    int16_t name_str_id;
    int16_t desc_str_id;
};
ASSERT_SIZE(struct status_description, 4);

// Unverified, ported from Irdkwia's notes
struct forbidden_forgot_move_entry {
    struct monster_id_16 monster_id;
    struct dungeon_id_16 origin_id;
    struct move_id_16 move_id;
};
ASSERT_SIZE(struct forbidden_forgot_move_entry, 6);

struct version_exclusive_monster {
    struct monster_id_16 id;
    bool in_eot; // In Explorers of Time
    bool in_eod; // In Explorers of Darkness
};
ASSERT_SIZE(struct version_exclusive_monster, 4);

// An entry correspond to sprite loaded in memory and ready to be displayed
struct wan_table_entry {
    char path[32];                  // 0x0: Needs to be null-terminated. Only used for direct file.
    bool file_externally_allocated; // 0x20: True if the iov_base shouldn’t be freed by this struct.
    struct wan_source_type_8 source_type; // 0x21: 1 = direct file, 2 = pack file
    int16_t pack_id;                      // 0x22: for wan in pack file
    int16_t file_index;                   // 0x24: for wan in pack file
    undefined field5_0x26;
    undefined field6_0x27;
    uint32_t iov_len;
    // 0x2C: When removing a reference, if it reaches 0, the entry is removed (unless
    // file_externally_allocated is true, as it is always removed even if there are remaining
    // references)
    int16_t reference_counter;
    undefined field9_0x2e;
    undefined field10_0x2f;
    // 0x30: pointer to the beginning of the data section of iov_base.
    struct wan_header* sprite_start;
    void* iov_base; // 0x34: points to a sirO
};
ASSERT_SIZE(struct wan_table_entry, 56);

// Global structure used to deduplicate loading of wan sprites. Loaded sprites are
// reference-counted.
struct wan_table {
    struct wan_table_entry sprites[96]; // 0x0
    void* at_decompress_scratch_space;  // 0x1500
    undefined field2_0x1504;
    undefined field3_0x1505;
    undefined field4_0x1506;
    undefined field5_0x1507;
    int16_t total_nb_of_entries;  // 0x1508: The total number of entries. Should be equal to 0x60.
    int16_t next_alloc_start_pos; // 0x150A
    int16_t field8_0x150c;
    undefined field9_0x150e;
    undefined field10_0x150f;
};
ASSERT_SIZE(struct wan_table, 5392);

// Store one boolean per vram bank
struct vram_banks_set {
    bool vram_A : 1;
    bool vram_B : 1;
    bool vram_C : 1;
    bool vram_D : 1;
    bool vram_E : 1;
    bool vram_F : 1;
    bool vram_G : 1;
    bool vram_H : 1;
    bool vram_I : 1;
    uint8_t _unused : 7;
};
ASSERT_SIZE(struct vram_banks_set, 2);

// TODO: Add more data file structures, as convenient or needed, especially if the load address
// or pointers to the load address are known.

// State of the screen fade in all other modes except dungeon mode
struct screen_fade {
    undefined field0_0x0;
    undefined field1_0x1;
    undefined field2_0x2;
    undefined field3_0x3;
    enum fade_status status; // 0x4
    int remaining_frames;    // 0x8
    // 0xC: Initial duration of the fade in frames
    int duration;
    // 0x10: What brightness the fade ends at. 256 means fade to white, -256 means fade to black
    int16_t target_delta_brightness;
    // 0x12: Max absolute value of the brightness during the fade. 256 means a full fade
    int16_t max_brightness;
    // 0x14: Current brightness of the fade. Positive numbers turn the screen white, negative to
    // black
    int16_t delta_brightness;
    int16_t _padding;
};
ASSERT_SIZE(struct screen_fade, 24);

// The file timer. Counts every frame spent on the file, except loading, lag, saving and being
// in the main menu.
struct play_time {
    uint32_t seconds; // 0x0
    uint8_t frames;   // 0x4
    uint8_t _padding[3];
};
ASSERT_SIZE(struct play_time, 8);

// Represents a position in the touchscreen, in pixels from the top left corner
struct touchscreen_position {
    // 0x0: X position in pixels. Ranges from 1 (left border) to 254 (right border). Can also have
    // a value of -1 to represent the lack of a position.
    int x_pos;
    // 0x4: Y position in pixels. Ranges from 1 (top border) to 190 (bottom border). Can also have
    // a value of -1 to represent the lack of a position.
    int y_pos;
    // 0x8: 1 if the position represented by this struct is valid, 0 otherwise.
    // If 0, both x_pos and y_pos will have a value of -1.
    int is_valid;
};
ASSERT_SIZE(struct touchscreen_position, 12);

// Keeps track of touchscreen-related data
struct touchscreen_status {
    // 0x0: Screen position currently being pressed. Invalid (-1, -1, 0) if the touchscreen
    // is not being pressed.
    struct touchscreen_position current_position;
    undefined field_0xC;
    undefined field_0xD;
    undefined field_0xE;
    undefined field_0xF;
    // 0x10: How many frames the screen has been pressed for. 0 if it's not currently being pressed.
    int pressed_frames;
    // 0x14: How many frames the screen has been unpressed for. 0 if it's currently being pressed.
    int unpressed_frames;
    int x_pos_mirror; // 0x18: Seemingly a mirror of current_position::x_pos.
    int y_pos_mirror; // 0x1C: Seemingly a mirror of current_position::y_pos.
    // 0x20: Last X position that was pressed. Its value remains unchanged even after the screen
    // stops being pressed.
    int last_x_pos;
    // 0x24: Last Y position that was pressed. Its value remains unchanged even after the screen
    // stops being pressed.
    int last_y_pos;
    // 0x28: First X position that was pressed. Its value remains unchanged even after the screen
    // stops being pressed. Only reset when the screen starts being pressed again.
    int first_x_pos;
    // 0x2C: First Y position that was pressed. Its value remains unchanged even after the screen
    // stops being pressed. Only reset when the screen starts being pressed again.
    int first_y_pos;
    undefined field_0x30;
    undefined field_0x31;
    undefined field_0x32;
    undefined field_0x33;
    undefined field_0x34;
    undefined field_0x35;
    undefined field_0x36;
    undefined field_0x37;
    // 0x38: Seemingly a mirror of current_position.
    struct touchscreen_position current_position_mirror;
    // 0x44: Seemingly a mirror of current_position. Seems to be updated with a small delay
    // (1 frame?)
    struct touchscreen_position current_position_mirror_1;
    // 0x50: Seemingly a mirror of current_position. Seems to be updated with a small delay
    // (2 frames?)
    struct touchscreen_position current_position_mirror_2;
    // 0x5C: Seemingly a mirror of current_position. Seems to be updated with a small delay
    // (3 frames?)
    struct touchscreen_position current_position_mirror_3;
};
ASSERT_SIZE(struct touchscreen_status, 104);

// Contains information about the sprite size and sprite file size of a monster
struct monster_sprite_data_entry {
    uint8_t sprite_size;      // 0x0
    uint8_t sprite_file_size; // 0x1
};
ASSERT_SIZE(struct monster_sprite_data_entry, 2);

// Holds basic information about a monster.
struct monster_data_table_entry {
    uint16_t entity_id; // 0x0: A entity-unique ID to identify the entity in both of its 2 entries.
                        // Seems to match pokedex number.
    uint16_t
        unk_0x2; // 0x2: Unknown. Pokemon with the same category string have the same value in here.
    uint16_t pokedex_number; // 0x4: The national Pokedex number, as displayed in Chimecho Assembly.
    uint16_t base_movement_speed;           // 0x6: The base movement speed in dungeons.
    struct monster_id_16 pre_evolution_idx; // 0x8: The pre-evolution of the monster.
    uint16_t evolution_method; // 0xA: The evolution method required to evolve to this Pokemon from
                               // the pre-evo specified in PreEvoIndex. Null if unused.
    uint16_t
        evolution_param_1; // 0xC: The first parameter for the evolution method. Null if unused.
    uint16_t
        evolution_param_2; // 0xE: The second parameter for the evolution method. Null if unused.
    uint16_t sprite_index; // 0x10: The index of the entity's sprite. It's the index inside the
                           // three Pokemon sprite files inside the "/MONSTER/" directory!
    struct monster_gender_8 gender; // 0x12: Gender of this particular entity entry.
    uint8_t body_size; // 0x13: The body size of the Pokemon. Used when determining how many Pokemon
                       // fits in the party.
    struct type_id_8 types[2];             // 0x14: The Pokémon's types.
    struct mobility_type_8 movement_type;  // 0x16: This decides what terrains the entity can move
                                           // over, and whether its hovering or not.
    struct iq_group_id_8 iq_group;         // 0x17: The IQ group the Pokemon belongs to.
    struct ability_id_8 primary_ability;   // 0x18: The Pokemon's primary ability's ID.
    struct ability_id_8 secondary_ability; // 0x19: The Pokemon's secondary ability's ID.
    // 0x1A: A bitfield. Most likely used to store bitflags.
    uint16_t unk_flags_0 : 4; // Bits 0-3: Unknown.
    bool f_can_move : 1; // Bit 4: If false, the Pokemon can't move inside dungeons (used for some
                         // species like Cascoon.)
    bool f_can_throw_items : 1; // Bit 5: If false, the Pokemon will not be able to throw items..
    bool f_can_evolve : 1; // Bit 6: If false, the Pokemon will not be allowed to evolve at Luminous
                           // Spring, even if it has an evolution.
    bool f_item_required_to_spawn : 1; // Bit 7: True if the Pokemon needs a special item to spawn.
    uint16_t unk_flags_8 : 8;          // Bits 8-15: Unknown.
    uint16_t exp_yield;                // 0x1C: The Exp yield.
    int16_t recruit_rate_1;     // 0x1E: Another recruit rate, this one is usually closer to 0 when
                                // RecruitRate1 and RecruitRate2 are different!
    int16_t base_hp;            // 0x20: The HP the Pokemon has at lvl 1.
    int16_t recruit_rate_2;     // 0x22: Recruit rate.
    int8_t base_atk;            // 0x24: The attack stat of the Pokemon at lvl 1.
    int8_t base_sp_atk;         // 0x25: The special attack stat of the Pokemon at lvl 1.
    int8_t base_def;            // 0x26: The defense stat of the pokemon at lvl 1.
    int8_t base_sp_def;         // 0x27: The base special defense of the pokemon at lvl 1.
    int16_t weight;             // 0x28: The weight tier for weight based damages.
    int16_t size;               // 0x2A: The size tier for size based damages.
    int8_t unk_0x2c;            // 0x2C: Unknown. Most of the time 0xA.
    int8_t unk_0x2d;            // 0x2D: Unknown. Most of the time 0xA.
    int8_t shadow_size;         // 0x2E: The size of the Pokemon's shadow.
    int8_t spawn_asleep_chance; // 0x2F: The percent chance that a Pokemon will spawn asleep. Most
                                // of the 0x8.
    uint8_t hp_regeneration;    // 0x30: The rate at which a Pokemon regenerates HP. Always 0x64.
    int8_t unk_0x31;            // 0x31: Unknown.
    struct monster_id_16 base_form_idx; // 0x32: The base evolutionary stage of the Pokemon. Seems
                                        // to always be between 0 and 600.
    struct item_id_16
        exclusive_item_1; // 0x34: The first 1-star exclusive item for this Pokemon. Null if NA.
                          // The first 1-star exclusive item for this Pokemon. Null if NA.
    struct item_id_16 exclusive_item_2; // 0x36:
    struct item_id_16
        exclusive_item_3; // 0x38: The 2-star exclusive item for this Pokemon. Null if NA.
    struct item_id_16
        exclusive_item_4; // 0x3A: The 3-star exclusive item for this Pokemon. Null if NA.
    int16_t unk_0x3c;     // 0x3C: Unknown.
    int16_t unk_0x3e;     // 0x3E: Unknown. Often 0xF.
    int16_t unk_0x40;     // 0x40: Unknown.
    int16_t unk_0x42;     // 0x42: Unknown.
};
ASSERT_SIZE(struct monster_data_table_entry, 68);

// The monster.md file without the header. This is what MONSTER_DATA_TABLE_PTR points to, though the
// full monster_file_contents struct is loaded in RAM.
struct monster_data_table {
    struct monster_data_table_entry entries[1155];
};
ASSERT_SIZE(struct monster_data_table, 78540);

// Format of the monster.md file.
struct monster_file_contents {
    char magic_number[4];            // 0x0: The string "MD\0\0".
    uint32_t nb_entries;             // 0x4: The number of entries in the body of the table.
    struct monster_data_table table; // 0x8: The main contents of the data table.
};
ASSERT_SIZE(struct monster_file_contents, 78548);

// Master struct for controlling the game's menus.
struct menu_control {
    // 0x0: A menu_load_entry with all zeroes. Doesn't seem to be used for anything.
    struct menu_load_entry null_entry;
    // 0x10: Whether to load a new menu on the next call of HandleMenus
    bool load_new_menu;
    undefined field_0x11;
    undefined field_0x12;
    undefined field_0x13;
    // 0x14: The incoming entry which is set in InitMenu.
    // When loading a new menu, it is copied to active_entry and then zeroed out.
    struct menu_load_entry incoming_entry;
    // 0x24: Whether there is a window_extra_info struct for CopyMenuControlWindowExtraInfo
    int has_window_extra_info;
    struct window_extra_info window_extra_info; // 0x28
    undefined field_0xc0;
    undefined field_0xc1;
    undefined field_0xc2;
    undefined field_0xc3;
    struct menu_load_entry active_entry; // 0xC4: The entry for the currently active menu
    // 0xD4: 0 means no menu active, 1 means menu initializing, 2 means menu active, 3 means ???
    int state;
    // 0xD8: Whether the overlay in active_entry should be unloaded upon calling FreeActiveMenu
    bool should_unload_overlay_on_free;
    undefined field_0xd9;
    undefined field_0xda;
    undefined field_0xdb;
};
ASSERT_SIZE(struct menu_control, 220);

// See also enums with an _option suffix.
struct options {
    uint8_t touch_screen;  // Off = 0, Menu Only = 1, Use Anywhere = 2
    uint8_t bottom_screen; // No map = 0, Clear map = 1, Shaded map = 2
    uint8_t top_screen;    // Controls = 0, Team stats = 1, Text log = 2, Map and team = 3, Job = 4
    bool grids;            // Off = 0, On = 1
    uint8_t speed;         // Regular = 0, Fast = 1
    uint8_t far_off_pals;  // Self = 0, Look = 1
    bool damage_turn;      // No = 0, Yes = 1
    bool d_pad_attack;     // No = 0, Yes = 1
    bool check_direction;  // No = 0, Yes = 1
    uint8_t frame_type;    // Frame type 1 = 0, 2 = 1, 3 = 2, 4 = 3, 5 = 4
};
ASSERT_SIZE(struct options, 10);

// This is the layout of all button bitflags in the input/controller structs.
// Derived from https://problemkaputt.de/gbatek.htm#gbakeypadinput
// as well as https://problemkaputt.de/gbatek.htm#dskeypad for the DS-specific buttons.
// Note that the referenced IO registers represent the flags the opposite way
// to this struct, using 0 to mean pressed and 1 to mean released.
struct buttons {
    bool a : 1;
    bool b : 1;
    bool select : 1;
    bool start : 1;
    bool right : 1;
    bool left : 1;
    bool up : 1;
    bool down : 1;
    bool r : 1;
    bool l : 1;
    bool x : 1;
    bool y : 1;
    bool unk12 : 1;
    bool debug : 1;
    bool unk14 : 1;
    bool unk15 : 1;
};
ASSERT_SIZE(struct buttons, 2);

struct bitstream {
    char* ptr;        // 0x0: Current byte
    undefined4 end;   // 0x4: End of the region the bitstream can read from / write to. Doesn't seem
                      // to do anything with this information?
    uint32_t bit_idx; // 0x8: Bit position in current byte
    uint32_t bit_count; // 0xC: Total bits this stream has used
};
ASSERT_SIZE(struct bitstream, 16);

struct kec_shop_1 {
    struct bulk_item items[8];
};
ASSERT_SIZE(struct kec_shop_1, 32);

struct kec_shop_2 {
    struct bulk_item items[4];
};
ASSERT_SIZE(struct kec_shop_2, 16);

struct item_storage {
    struct item_id_16 ids[1000];
    int16_t quantities[1000];
};
ASSERT_SIZE(struct item_storage, 4000);

struct item_bag {
    struct item bag_items[50];
};
ASSERT_SIZE(struct item_bag, 300);

struct game_state_values {
    struct item_bag bag_items[3];
    struct item_bag* current_bag_ptr;
    int8_t team_id;
    undefined field3_0x389; // Likely padding. Not copied to save file.
    struct item_storage storage_items;
    int8_t active_kec_shops;
    undefined field6_0x132b; // Likely padding. Not copied to save file.
    struct bulk_item* active_kec_shop_1_ptr;
    struct kec_shop_1 kec_shop_1_items[2]; // One inventory for main game, one for special episodes
    struct bulk_item* active_kec_shop_2_ptr;
    struct kec_shop_2 kec_shop_2_items[2]; // One inventory for main game, one for special episodes
    uint32_t carry_gold[3]; // Copies 0x18 bits to save file (in a loop with bank_gold)
    uint32_t bank_gold; // Copies 0x18 bits to save file (twice! once inside and once more outside
                        // the loop!)
    struct monster_id_16 egg_species; // Copies 0xC bits to save file
    undefined2 field14_0x13a6; // Copies 0xC bits to save file, read and written to by functions
                               // used in overlay 24.
    uint16_t egg_hatch_timer;  // Copies 0x8 bits to save file
    struct rank_8 guild_rank;  // Copies 0x8 bits to save file?
    undefined field17_0x13ab;  // Likely padding. Not copied to save file.
    uint32_t recycle_count;    // Copies 0x10 bits to save file
    uint16_t recycle_offer_cooldown;      // Copies 0x10 bits to save file
    struct item_id_16 recycle_shop_offer; // Copies 0x10 bits to save file
};
ASSERT_SIZE(struct game_state_values, 5044);

struct special_episode_pc {
    struct monster_id_16 species;
    struct dungeon_id_8 met_location;
    undefined field2_0x3;
    struct move_id_16 move_ids[4];
    bool moves_fixed;
    undefined field5_0xd;
    int16_t level;
    int16_t iq;
    int16_t fixed_hp;
};
ASSERT_SIZE(struct special_episode_pc, 20);

struct diary_menu_main_menu_data {
    int current_case_1;
    int diary_type;
    int next_case_1;
    undefined field3_0xc;
    undefined field4_0xd;
    undefined field5_0xe;
    undefined field6_0xf;
    int num_options;
    int loop_counter;
    int advanced_menu_result;
    undefined field10_0x1c;
    undefined field11_0x1d;
    undefined field12_0x1e;
    undefined field13_0x1f;
    undefined field14_0x20;
    undefined field15_0x21;
    undefined field16_0x22;
    undefined field17_0x23;
    char title_text_buffer[1024];
    char options_text_buffers[32][64];
    int frame_case_id;
    struct preprocessor_args preprocessor_args;
    undefined field22_0xc78;
    undefined field23_0xc79;
    undefined field24_0xc7a;
    undefined field25_0xc7b;
    int8_t advanced_menu_window_id;
    int8_t dialogue_box_window_id;
    undefined field28_0xc7e;
    undefined field29_0xc7f;
};
ASSERT_SIZE(struct diary_menu_main_menu_data, 3200);

// mission_NPC_2 is misspelled to NCP02 in debug prints
struct mission_result_and_client {
    int16_t mission_result;
    struct monster_id_16 mission_npc_1;
    struct monster_id_16 mission_npc_2;
    // Padding, if these fields even exist.
    undefined field_0x6;
    undefined field_0x7;
};
ASSERT_SIZE(struct mission_result_and_client, 8);

// May actually be a union of several 0x6 byte structs...
struct mission_reward_params {
    int16_t field_0x0;
    int16_t is_egg_or_item; // This seems to determine whether this struct describes an egg or item.
    int16_t item_or_recruit; // monster_id_16 of the recruit, or item_id_16 of the item.
};
ASSERT_SIZE(struct mission_reward_params, 6);

struct mission_substruct_1 {
    struct dungeon_id_8 dungeon_id;
    uint8_t floor;
    undefined field_0x6;
    undefined field_0x7;
    int description_id;
    uint8_t unique_map_id;
    undefined field_0xd;
    struct monster_id_16 client;
    struct monster_id_16 target;
    struct monster_id_16 outlaw_backup_species;
    struct item_id_16 item_wanted;
    struct mission_reward_type_8 reward_type;
    undefined field_0x17;
    struct item_id_16 item_reward;
    struct mission_restriction_type_8 restriction_type;
    undefined field_0x1b;
    union mission_restriction restriction;
    undefined field_0x1e;
    undefined field_0x1f;
};
ASSERT_SIZE(struct mission_substruct_1, 28);

struct mission_reward_data {
    struct monster_id_16 client;
    struct mission_reward_type_8 mission_reward_type;
    undefined field2_0x3;
    int outlaw_leader_level;
    int amount_money;
    int num_items_to_roll;
    struct mission_reward_params item_rewards[4];
    int mission_rank_points;
};
ASSERT_SIZE(struct mission_reward_data, 44);

struct mission_details {
    undefined4 field_0x0;
    undefined4 field_0x4;
    struct mission_substruct_1* mission_substruct_ptr;
    char* temp_buffer_ptr;
    struct monster_id_16 client;
    struct monster_id_16 target;
    struct item_id_16 reward_item;
    struct item_id_16 item_wanted;
    struct mission_reward_data reward_data;
    uint8_t params_1;
    uint8_t params_2;
    uint8_t objective;
    undefined related_to_menu_str_index;
    int8_t menu_str_index;
    struct mission_restriction_type_8 mission_restriction_kind;
    union mission_restriction mission_restriction;
    int8_t mission_restriction_type_id;
    undefined field_0x4d;
    undefined field_0x4e;
    undefined field_0x4f;
    undefined field_0x50;
    undefined field_0x51;
    undefined field_0x52;
    undefined field_0x53;
    undefined field_0x54;
    undefined field_0x55;
    undefined field_0x56;
    undefined field_0x57;
    undefined field_0x58;
    undefined field_0x59;
    undefined field_0x5a;
    undefined field_0x5b;
    struct mission* mission_ptr;
    struct mission_template* mission_template;
    int8_t* rescue_mission_kind_ptr;
};
ASSERT_SIZE(struct mission_details, 104);

struct mission_reward_dialogue_sequence {
    int16_t case_id;
    struct preprocessor_flags preprocessor_flags;
    uint16_t text_string_id;
};
ASSERT_SIZE(struct mission_reward_dialogue_sequence, 6);

struct mission_reward_struct_overlay {
    enum mission_reward_frame_update_case case_id;
    int8_t dialogue_box_window_id;
    int8_t portrait_box_window_id;
    undefined2 field_0x6;
    struct preprocessor_args dialogue_box_preprocessor_args;
    int frame_counter;
    int npc_count;
    struct mission_reward_data reward_data;
    int8_t scen_1;
    undefined field_0x8d;
    undefined field_0x8e;
    undefined field_0x8f;
    struct mission* mission_ptr;
    struct mission_reward_dialogue_sequence* mission_dialogue_params_ptr;
    int subtype;
};
ASSERT_SIZE(struct mission_reward_struct_overlay, 156);

struct unk_storage_struct_0x18c0 {
    int field0_0x0;
    int16_t storage_block_indices[1000];
    int8_t collection_menu_window_id;
    int8_t textbox_window_id_1;
    int8_t textbox_window_id_2;
    int8_t field5_0x7d7;
    int8_t field6_0x7d8;
    int8_t field7_0x7d9;
    undefined field8_0x7da;
    undefined field9_0x7db;
    struct window_extra_info window_extra_info;
    undefined field11_0x874[4168];
    undefined4 field4175_0x18bc;
};
ASSERT_SIZE(struct unk_storage_struct_0x18c0, 6336);

struct unk_storage_struct_0x14 {
    int16_t field0_0x0;
    int16_t field1_0x2;
    struct unk_storage_struct_0x18c0* struct_0x18c0_ptr;
    bool* are_selected_items; // Points to bool table of size 1000
    undefined4 field4_0xc;
    undefined4 field5_0x10;
};
ASSERT_SIZE(struct unk_storage_struct_0x14, 20);

struct unk_storage_struct_0xc {
    undefined2 field0_0x0;
    undefined field1_0x2;
    undefined field2_0x3;
    struct storage_collection_menu_manager* unk_struct_size_0xa0;
    bool* are_selected_items; // Points to a bool table of size 50
};
ASSERT_SIZE(struct unk_storage_struct_0xc, 12);

struct unk_storage_window_struct_0xc {
    undefined4 field0_0x0;
    undefined field1_0x4;
    undefined field2_0x5;
    undefined2 field3_0x6;
    undefined2 field4_0x8;
    int8_t textbox_window_id;
    undefined field6_0xb;
};
ASSERT_SIZE(struct unk_storage_window_struct_0xc, 12);

struct unk_storage_struct_0x8 {
    undefined4 field0_0x0;
    undefined field1_0x4;
    int8_t textbox_window_id;
    undefined field3_0x6;
    undefined field4_0x7;
};
ASSERT_SIZE(struct unk_storage_struct_0x8, 8);

struct unk_storage_struct_0x410 {
    undefined4 field0_0x0;
    int32_t case_id;
    int32_t next_case;
    undefined field3_0xc;
    undefined field4_0xd;
    undefined field5_0xe;
    undefined field6_0xf;
    undefined field7_0x10;
    undefined field8_0x11;
    undefined field9_0x12;
    undefined field10_0x13;
    int8_t dialogue_box_window_id;
    int8_t window_id_0x15;
    int8_t simple_menu_window_id;
    int8_t scroll_box_window_id;
    undefined4 subcase_id;
    struct preprocessor_args preprocessor_args;
    undefined4 field17_0x6c;
    char unk_buffer_0x70[256];
    undefined4 field271_0x170;
    char unk_buffer_0x174[256];
    undefined4 field528_0x274;
    // The usage of this field is inconsistent with it being a buffer, but it is suspiciously
    // sized...
    undefined field529_0x278[256];
    undefined4 field785_0x378;
    undefined field786_0x37c;
    undefined field787_0x37d;
    undefined field788_0x37e;
    undefined field789_0x37f;
    undefined2 field790_0x380;
    undefined2 field791_0x382;
    undefined2 field792_0x384;
    undefined field793_0x386;
    undefined field794_0x387;
    undefined2 field795_0x388;
    undefined field796_0x38a;
    undefined field797_0x38b;
    undefined4 field798_0x38c;
    char unk_buffer_0x390[128];
};
ASSERT_SIZE(struct unk_storage_struct_0x410, 1040);

struct alarm_callback_info {
    void (*func)(void*);
    void* arg;
    uint8_t id;
    uint8_t pad;
    uint16_t pad2;
};
ASSERT_SIZE(struct alarm_callback_info, 12);

struct effect_animation {
    enum effect_file_type file_type; // 0x0
    uint32_t file_index;             // 0x4: File index in pack 3 (effect.bin)
    uint32_t palette_num;            // 0x8
    // 0xC: Some sort of index into the file. Related animations are grouped together into the same
    // file and indexed with this. Is used as the animation_key parameter in
    // SetAnimationForAnimationControl.
    uint32_t animation_index;
    int se_id;                // 0x10: Sound effect id, passed to PlaySeByIdVolume
    undefined4 field_0x14;    // 0x14: Seemingly always 0
    uint8_t is_screen_effect; // 0x18: Seems to always be 1 for screen effects, unused otherwise
    struct wan_offset_type_8 wan_offset; // 0x19
    uint8_t is_non_blocking;             // 0x1A
    uint8_t repeat; // 0x1B: If non-zero, makes the animation repeat a bunch of times
};
ASSERT_SIZE(struct effect_animation, 28);

struct live_effect_unk_substruct {
    undefined field_0x0[64];
};
ASSERT_SIZE(struct live_effect_unk_substruct, 64);

struct effect_display_info {
    uint32_t effect_id;           // 0x0
    undefined4 field_0x4;         // Seemingly always 0
    enum direction_id effect_dir; // 0x8
    struct vec2_16 pos;           // 0xC: Absolute pixel coordinates of effect
    // 0x10: The wan_offset converted into a pixel offset. Added to pos when displaying.
    // Sometimes this is unused and the offset is pre-added to pos.
    struct vec2_16 pixel_wan_offset;
    struct wan_offset_type_8 wan_offset; // 0x14
    undefined field_0x15;
    undefined field_0x16;
    undefined field_0x17;
    undefined4 field_0x18;
    uint16_t oam_adjustment_info[6]; // 0x1C
    uint32_t some_bitfield;          // 0x28
};
ASSERT_SIZE(struct effect_display_info, 44);

// Represents an effect animation that is currently playing
struct live_effect {
    enum screen screen; // 0x0
    // 0x4: Seemingly always nonzero for all playing effects. In dungeon mode, the only
    // check for a specific value is seemingly for 6 at 0x22C0508 [EU].
    undefined4 field_0x4;
    enum effect_file_type file_type; // 0x8
    int unique_id;                   // 0xC: -1 if no effect playing
    undefined4 field_0x10;
    struct effect_display_info effect_display_info; // 0x14
    enum effect_file_type file_type_copy;           // 0x40: Seemingly a copy of file_type
    int file_index;                                 // 0x44: File index in pack 3 (effect.bin)
    uint32_t palette_num;                           // 0x48
    undefined4 field_0x4c;
    uint32_t animation_index; // 0x50: See struct effect_animation
    undefined4 field_0x54;
    int se_id;               // 0x58
    int frames_until_sfx;    // 0x5C: Seemingly always 0, then set to -1 when the SFX is played
    uint8_t is_non_blocking; // 0x60
    uint8_t repeat;          // 0x61: If non-zero, makes the animation repeat a bunch of times
    undefined2 field_0x62;
    int16_t wan_id; // 0x64: Entry in wan_table
    undefined2 field_0x66;
    struct animation_control anim_ctrl; // 0x68
    undefined2 field_0xe4;
    undefined field_0xe6;
    undefined field_0xe7;
    struct live_effect_unk_substruct field_0xe8;
    undefined2 field_0x128;
    undefined2 field_0x12a;
    undefined2 field_0x12c;
    undefined2 field_0x12e;
    undefined2 field_0x130;
    undefined2 field_0x132;
    undefined2 field_0x134;
    struct vec2_16 delta_pos; // 0x136: Values to add every frame to pos
    undefined field_0x13a;
    undefined field_0x13b;
};
ASSERT_SIZE(struct live_effect, 316);

// Contains information about how effects should be played, and the ones that are currently active.
struct effect_control {
    struct live_effect live_effects[32]; // 0x0
    uint32_t next_unique_id;             // 0x2780
    uint32_t is_ground_mode;             // 0x2784
    // 0x2788: Entry in wan_table for file 1 if ground mode, file 0 if dungeon mode
    uint16_t wan_entry;
    undefined field_0x278a;
    undefined field_0x278b;
    undefined4 field_0x278c;
    undefined2 field_0x2790;
    undefined field_0x2792;
    undefined field_0x2793;
    undefined4 field_0x2794;
    undefined4 field_0x2798;
    undefined2 field_0x279c;
    bool screen_effect_active[2]; // 0x279E: Index 0 is for SCREEN_MAIN, 1 for SCREEN_SUB
    undefined field_0x27a0;
    undefined field_0x27a1;
    undefined field_0x27a2;
    undefined field_0x27a3;
};
ASSERT_SIZE(struct effect_control, 10148);

// Stores a pair of monster_id_16 to move_id_16.
// Used for granting specific starter pokemon an egg move from their line.
struct starter_egg_move {
    // 0x0: The starter whom will learn this move
    struct monster_id_16 starter_id;
    // 0x2: The move to be learned
    struct move_id_16 egg_move_to_grant;
};
ASSERT_SIZE(struct starter_egg_move, 4);

// Used by AllocateTemp1024ByteBufferFromPool, and seemingly nowhere else.
// Size unknown, at least 6 bytes
struct temp_allocated_buffer_controller {
    // 0x0: Unknown, seemingly never used. Might be padding? For some reason?
    undefined4 unk_0x0;
    // 0x4: The index of the most recent of the eight 1024-byte buffers allocated
    uint16_t buffer_num;
    uint16_t padding;
};
ASSERT_SIZE(struct temp_allocated_buffer_controller, 8);

// A struct used for reserving a specific portion of memory for temporary buffers. See:
// AllocateTemp1024ByteBufferFromPool.
struct temporary_string_buffers {
    char allocatable_buffers[8][1024];
};
ASSERT_SIZE(struct temporary_string_buffers, 8192);

struct loc_time_cmpt {
    char cmpt_name[8];
    uint8_t* am_pm;
    uint8_t* date_time_format;
    uint8_t* twelve_hr_format;
    uint8_t* date_format;
    uint8_t* time_format;
    uint8_t* day_names;
    uint8_t* month_names;
    uint8_t* time_zone;
};
ASSERT_SIZE(struct loc_time_cmpt, 40);

struct loc_coll_cmpt {
    char cmpt_name[8];
    int32_t char_start_value;
    int32_t char_coll_tab_size;
    int16_t char_spec_accents;
    undefined2 field_0x12;
    uint16_t* char_coll_table_ptr;
    uint16_t* wchar_coll_seq_ptr;
};
ASSERT_SIZE(struct loc_coll_cmpt, 28);

struct loc_ctype_cmpt {
    char cmpt_name[8];
    uint16_t* ctype_map_ptr;
    uint8_t* upper_map_ptr;
    uint8_t* lower_map_ptr;
};
ASSERT_SIZE(struct loc_ctype_cmpt, 20);

struct locale {
    struct _loc_time_cmpt* time_cmpt_ptr;
    struct _loc_coll_cmpt* coll_cmpt_ptr;
    struct _loc_ctype_cmpt* ctype_cmpt_ptr;
};
ASSERT_SIZE(struct locale, 12);

#endif
