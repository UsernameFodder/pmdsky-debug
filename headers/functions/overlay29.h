#ifndef HEADERS_FUNCTIONS_OVERLAY29_H_
#define HEADERS_FUNCTIONS_OVERLAY29_H_

#include "overlay29/move_effects.h"

struct monster_status_icon_info* GetMonsterStatusIconInfo(int unique_id);
enum status_icon GetStatusIcon(uint32_t current_status_icon1, uint32_t current_status_icon2);
void DisplayStatusIcon(struct monster_status_icon_info* monster_status_icon_info, bool center,
                       struct vec2_16* camera_pixel_pos);
void DisplayBottomScreenStatusIcon(int unique_id, enum status_icon status_icon,
                                   struct vec2_16* monster_pixel_pos,
                                   struct vec2_16* camera_pixel_pos, enum monster_id apparent_id);
void AnimateStatusIconType(enum status_icon_type status_icon_type, undefined param_2);
void LoadStatusIcons(void);
void FillMonsterStatusIconInfo(int unique_id, enum monster_id apparent_id,
                               uint32_t status_icon_flags1, uint32_t status_icon_flags2,
                               bool can_display_on_mon);
void AnimateAndDisplayStatusIcons(struct vec2_16* camera_pixel_pos);
void ClearMonsterStatusIconInfo(int unique_id);
void FillMonsterStatusIconInfoPosFields(int unique_id, struct vec2_16* monster_pixel_pos,
                                        struct vec2_16* pixel_offsets, undefined param_4);
void InitDungeonPaletteStruct(void);
struct rgba* GetWeatherColorTable(enum weather_id);
struct dungeon* DungeonAlloc(void);
struct dungeon* GetDungeonPtrMaster(void);
void DungeonZInit(void);
void DungeonFree(void);
int RunDungeon(struct dungeon_init* dungeon_init_data, struct dungeon* dungeon);
bool EntityIsValid(struct entity* entity);
bool FloorSecondaryTerrainIsChasm(int16_t tileset_id);
enum floor_type GetFloorType(void);
bool TryForcedLoss(bool skip_floor_end_check);
bool IsBossFight(enum fixed_room_id fixed_room_id);
bool IsCurrentFixedRoomBossFight(void);
bool IsMarowakTrainingMaze(void);
bool FixedRoomIsSubstituteRoom(void);
bool StoryRestrictionsEnabled(void);
int GetScenarioBalanceVeneer(void);
void FadeToBlack(void);
void SetDungeonEscapeFields(uint32_t successful_exit_tracker, bool end_floor_no_death_check_flag);
uint32_t GetSuccessfulExitTracker(void);
void GetAndStoreButtonInput(void);
bool CheckTouchscreenArea(int x1, int y1, int x2, int y2);
void* OamTileNumberToVramAddressOv29(short oam_tile_num, enum screen screen);
void ResetDungeonColorPalette(void);
struct trap* GetTrapInfo(struct entity* trap_entity);
struct item* GetItemInfo(struct entity* item_entity);
struct tile* GetTileAtEntity(struct entity* entity);
void DisplayMonstersAndItems(void);
void UpdateEntityPixelPos(struct entity* entity, struct pixel_position* pixel_pos);
void SetEntityPixelPosXY(struct entity* entity, uint32_t x, uint32_t y);
void IncrementEntityPixelPosXY(struct entity* entity, uint32_t x, uint32_t y);
struct entity* CreateEnemyEntity(enum monster_id monster_id);
struct entity* SpawnTrap(enum trap_id trap_id, struct position* position, uint8_t team,
                         uint8_t flags);
struct entity* SpawnItemEntity(struct position* position);
void CreateTemporaryEntity(struct entity* entity);
bool ShouldMinimapDisplayEntity(struct entity* entity);
bool ShouldDisplayEntity(struct entity* entity, undefined param_2);
bool ShouldDisplayEntityWrapper(struct entity* entity);
bool CanSeeTarget(struct entity* user, struct entity* target);
bool CanTargetEntity(struct entity* user, struct entity* target);
bool IsValidTargetEntity(struct entity* user, struct entity* target);
bool CanSeePosition(struct entity* monster, struct position* position);
bool CanTargetPosition(struct entity* monster, struct position* position);
void PopulateActiveMonsterPtrs(void);
int GetTeamMemberIndex(struct entity* monster);
void GetMonsterOrTrapName(char* buffer, struct entity* entity);
void SubstitutePlaceholderStringTags(int string_id, struct entity* entity, undefined4 param_3);
bool IsPositionVisibleAndOnScreen(struct position* position);
bool UpdateMapSurveyorFlag(void);
void PointCameraToMonster(struct entity* entity, bool update_trap_vis_and_map);
void UpdateCamera(undefined param_1);
bool ItemIsActive(struct entity* entity, enum item_id item_id);
int GetVisibilityRange(void);
void RevealWholeFloor(struct entity* entity);
bool IsFloorWithoutDarkness(struct display_data* display_data);
bool DungeonScreenEffectActive(void);
int PlayEffectAnimationEntity(struct entity* entity, int effect_id, bool wait,
                              enum wan_offset_type wan_offset, uint8_t finish_cur_effects_first,
                              bool play_if_two_turn_invisible, enum direction_id effect_dir,
                              uint16_t* custom_oam_adjustment_info);
int PlayEffectAnimationPos(struct position* pos, int effect_id, bool wait);
int PlayEffectAnimationPixelPos(struct pixel_position* pixel_pos, int effect_id, bool wait);
void FinishPlayingEffectAnimations(bool wait_for_non_blocking);
void SplitStatusIconFlags(uint32_t* dst, struct entity* src);
void UpdateStatusIconFlagsAllMonsters(bool set_field_0x156);
void UpdateStatusIconFlags(struct entity* entity);
void PlayQuestionMarkEffect(struct entity* entity);
void PlayExclamationPointEffect(struct entity* entity);
void PlaySleepEffect(struct entity* entity);
void PlayEffectAnimation0x171Full(struct entity* entity);
void PlayEffectAnimation0x171(struct entity* entity);
void PlayJumpSeIfEnabled(struct entity* entity, int param_2);
void PlayConfusionSe(struct entity* entity);
void PlayPetrifiedEffect(struct entity* entity);
void PlayParalysisEffect(struct entity* entity);
void PlayEffectAnimationEntityStandard(struct entity* entity, int effect_id);
void PlaySpeedUpEffect(struct entity* entity);
void PlaySpeedDownEffect(struct entity* entity);
void PlayWhifferSe(struct entity* entity);
void PlayCurseSe(struct entity* entity);
void DisplayStockpileNumbers(struct entity* entity);
void PlayInvisifySeIfShouldDisplayEntity(struct entity* entity);
void PlayCrossEyedEffect(void);
void ShowPpRestoreEffect(struct entity* entity);
void PlayNightmareSe(struct entity* entity);
void PlayNappingSe(struct entity* entity);
void PlayAttractHitEffect(struct entity* entity);
void PlayOffensiveStatDownEffect(struct entity* entity, int stat_index);
void PlayDefensiveStatDownEffect(struct entity* entity, int stat_index);
void PlayOffensiveStatUpEffect(struct entity* entity, int stat_index);
void PlayDefensiveStatUpEffect(struct entity* entity, int stat_index);
void PlayOffensiveStatMultiplierUpEffect(struct entity* entity, int stat_index);
void PlayOffensiveStatMultiplierDownEffect(struct entity* entity, int stat_index);
void PlayDefensiveStatMultiplierUpEffect(struct entity* entity, int stat_index);
void PlayDefensiveStatMultiplierDownEffect(struct entity* entity, int stat_index);
void PlayHitChanceUpEffect(struct entity* entity, int stat_index);
void PlayHitChanceDownEffect(struct entity* entity, int stat_index);
void PlaySeByIdIfShouldDisplayEntity(struct entity* entity, int se_id);
void PlayPositionSe(struct position* pos, uint16_t se_id);
void PlayMeOrEntitySe(struct entity* entity, uint16_t id);
void PlayItemThrowSfx(struct entity* user, enum item_category category);
void PlayMissSfx(struct entity* attacker, struct entity* defender);
void PlayTrapActivationEffect(struct entity* entity, struct position* pos, int trap_id);
void PlayStairsSfx(void);
void PlayFloorTimeoutEffects(int param_1, int param_2);
bool ShouldDisplayEntityAdvanced(struct entity* entity);
void PlayWeatherEffectAnimation(enum weather_id weather_id, bool param_2);
void PlayEffectAnimation0x1A9(struct entity* entity);
void PlayEffectAnimation0x29(struct entity* entity);
void PlayEffectAnimation0x18E(struct entity* entity);
void PlayKeyDoorUnlockEffect(struct entity* entity, bool is_not_treasure_memo);
void PlayEscapeEffect(int effect_id, struct entity* entity, undefined4 param_3);
void PlayStandardEscapeEffect(struct entity* entity);
void PlayEscapeOrbEscapeEffect(struct entity* entity);
void PlayStairSensorArrowEffect(struct entity* entity, enum direction_id arrow_dir);
void InitMonsterMoveEffect(int live_effect_unique_id, struct entity* entity, undefined4 param_3);
void FreeMonsterMoveEffects(void);
void FreeAllMonsterMoveEffects(void);
void UpdateLiveEffectsFromMonsterMoveEffects(struct entity* entity, undefined4 param_2);
void LoadMappaFileAttributes(int quick_saved, bool disable_monsters, undefined* special_process);
enum trap_id GetRandomSpawnTrapId(void);
enum trap_id GetRandomTrapId(void);
enum item_id GetItemIdToSpawn(enum item_list_type item_list);
enum item_id GetRandomBazaarItem(void);
enum item_id GetRandomSecretRoomItem(void);
int CopySpawnEntriesMaster(struct monster_spawn_entry* spawn_entries, int offset);
int MonsterSpawnListPartialCopy(struct monster_spawn_entry* buffer, int current_buffer_entries);
void CopySpawnEntriesOnce(void);
bool IsOnMonsterSpawnList(enum monster_id monster_id);
enum monster_id GetMonsterIdToSpawn(int spawn_weight);
uint8_t GetMonsterLevelToSpawn(enum monster_id monster_id);
void AllocTopScreenStatus(void);
void FreeTopScreenStatus(void);
int InitializeTeamStats(void);
int UpdateTeamStatsWrapper(void);
int FreeTeamStatsWrapper(void);
void DisplayTeamStatsSprite(struct entity* team_member, int actual_idx, int roster_idx);
void InitDungeonControlsMenuWithBg(void);
void FreeDungeonControlsMenuWithBg(void);
void AssignTopScreenHandlers(void** funcs, top_screen_status_fn_t init_func,
                             top_screen_status_fn_t update_func, void* param_4,
                             top_screen_status_fn_t free_func);
void HandleTopScreenFades(void);
int FreeTopScreen(void);
void DungeonChangeTopScreenType(int top_screen_type);
void DrawDungeonControlsText(int window_id);
void InitDungeonControlsMenu(void);
void FreeDungeonControlsMenu(void);
enum direction_id GetDirectionTowardsPosition(struct position* origin, struct position* target);
int GetChebyshevDistance(struct position* position_a, struct position* position_b);
bool IsPositionActuallyInSight(struct position* origin, struct position* target,
                               bool user_has_dropeye);
bool IsPositionInSight(struct position* origin, struct position* target, bool user_has_dropeye);
bool IsPositionWithinTwoTiles(struct position* origin, struct position* target);
bool DisplayThrownItemShadow(int16_t x, int16_t y);
struct entity* GetLeader(void);
struct monster* GetLeaderMonster(void);
bool GetRandomTile(struct position* pos_out, bool exclude_key_doors);
bool FindNearbyUnoccupiedTile(struct position* pos_out, struct position* origin,
                              struct position* search_list, int search_list_len, bool random_room);
bool FindClosestUnoccupiedTileWithin2(struct position* pos_out, struct position* origin,
                                      bool random_room);
bool FindFarthestUnoccupiedTileWithin2(struct position* pos_out, struct position* origin,
                                       bool random_room);
bool FindUnoccupiedTileWithin3(struct position* pos_out, struct position* origin, bool random_room);
uint8_t TickStatusTurnCounter(uint8_t* counter);
void GetCurvedProjectileTargetPos(struct position* target_pos, struct entity* user);
void AdvanceFrame(undefined param_1);
void UnkMapRelatedFunc(int switch_case, undefined4 param_2);
void AnimateWaterShadows(void);
void DisplayAnimatedNumbers(int amount, struct entity* entity, bool display_sign,
                            enum number_color number_color);
void SetDungeonRngPreseed23Bit(uint32_t preseed23);
uint32_t GenerateDungeonRngSeed(void);
uint32_t GetDungeonRngPreseed(void);
void SetDungeonRngPreseed(uint32_t preseed);
void InitDungeonRng(uint32_t seed);
uint32_t DungeonRand16Bit(void);
uint32_t DungeonRandInt(uint32_t n);
int DungeonRandRange(int x, int y);
bool DungeonRandOutcome(int percentage);
int CalcStatusDuration(struct entity* entity, int16_t* turn_range, bool iq_skill_effects);
void DungeonRngUnsetSecondary(void);
void DungeonRngSetSecondary(int i);
void DungeonRngSetPrimary(void);
void PlayLevelUpSound(void);
void PlayDungeonTipSound(void);
void PlayDungeonOpenSound(void);
void PlayPartySound(void);
void PlaySeByIdIfNotSilence(int se_id);
void PlayMeByIdIfNot998(int me_id);
enum music_id MusicTableIdxToMusicId(int music_table_idx);
void InitFloorMusic(void);
void ChangeDungeonMusic(enum music_id music_id);
void SetDungeonMusicAlreadyPlaying(enum music_id music_id);
void FadeOutDungeonAudio(uint16_t fade_out_frames);
enum music_id GetMusicPlaying(void);
bool IsDungeonMusicOverrideEventInactive(void);
uint8_t GetDungeonMusicOverrideEvent(void);
void SetDungeonMusicOverrideEvent(uint8_t value);
void InitDungeonMusicState(enum music_id music_id, bool param_2);
void UpdateDungeonMusic(void);
void TrySwitchPlace(struct entity* user, struct entity* target);
void ResetLeaderActionFields(bool clear_additional_fields);
void SetLeaderActionFields(enum action action_id);
void ClearMonsterActionFields(struct action_data* monster_action);
void SetMonsterActionFields(struct action_data* monster_action, enum action action_id);
void SetActionPassTurnOrWalk(struct action_data* monster_action, enum monster_id monster_id);
struct item* GetItemToUseByIndex(struct entity* entity, union item_index item_index);
struct item* GetItemToUse(struct entity* entity, int param_index, undefined param_3);
enum action GetItemAction(enum item_id item_id);
void RemoveUsedItem(struct entity* entity, int param_index);
void ConvertTmToUsedTm(void);
void AddDungeonSubMenuOption(int action_id, bool enabled);
void DisableDungeonSubMenuOption(int action_id);
void SetActionRegularAttack(struct action_data* monster_action, enum direction_id direction);
void SetActionStruggle(struct action_data* monster_action, enum direction_id direction);
void SetActionUseMovePlayer(struct action_data* monster_action, uint8_t entity_index,
                            uint8_t move_index);
void SetActionUseMoveAi(struct action_data* monster_action, uint8_t move_index,
                        enum direction_id direction);
void RunFractionalTurn(bool is_first_loop);
bool RunLeaderTurn(undefined param_1);
void TrySpawnMonsterAndActivatePlusMinus(void);
bool IsFloorOver(void);
void ShakeScreen(undefined param_1);
void DecrementWindCounter(void);
void CreateMonsterSummaryFromEntityOuter(union damage_source_16 damage_source,
                                         struct entity* entity, struct monster* monster,
                                         int param_4);
bool IsDungeonEndReasonFailure(void);
void SetForcedLossReason(enum forced_loss_reason forced_loss_reason);
enum forced_loss_reason GetForcedLossReason(void);
void GetTrapName(char* buffer, enum trap_id trap_id);
void BindTrapToTile(struct tile* tile, struct entity* trap, bool is_visible);
bool AreLateGameTrapsEnabledWrapper(void);
void SpawnTraps(void);
void SpawnEnemyTrapAtPos(enum trap_id trap_id, int16_t x, int16_t y, uint8_t flags,
                         bool is_visible);
void CreateTrapAndStairsHallucinations(void);
void PrepareTrapperTrap(struct entity* entity, enum trap_id trap_id, uint8_t team);
bool CanLayTrap(struct position* pos);
bool TrySpawnTrap(struct position* pos, enum trap_id trap_id, uint8_t team, bool visible);
bool TrySpawnTrapperTrap(struct entity* entity);
bool TryRemoveTrap(struct position* pos, bool update_trap_visibility);
bool TryRevealAttackedTrap(struct position* pos, bool update_trap_visibility);
void SubstitutePlaceholderTrapTags2(uint8_t tag_id, enum trap_id trap_id);
void SubstitutePlaceholderTrapTags(struct preprocessor_args* preprocessor_args, uint8_t tag_id,
                                   enum trap_id trap_id);
void TryTriggerTrap(struct entity* entity, struct position* pos, undefined param_3,
                    undefined param_4);
void ApplyMudTrapEffect(struct entity* attacker, struct entity* defender);
void ApplyStickyTrapEffect(struct entity* attacker, struct entity* defender);
void ApplyGrimyTrapEffect(struct entity* attacker, struct entity* defender);
void ApplyPitfallTrapEffect(struct entity* attacker, struct entity* defender, struct tile* tile,
                            bool grate_stay_intact);
void ApplySummonTrapEffect(struct entity* monster, struct position* pos);
void ApplyPpZeroTrapEffect(struct entity* attacker, struct entity* defender);
void ApplyPokemonTrapEffect(struct entity* monster, struct position* pos);
void ApplyTripTrapEffect(struct entity* attacker, struct entity* defender);
void ApplyStealthRockTrapEffect(struct entity* attacker, struct entity* defender);
void ApplyToxicSpikesTrapEffect(struct entity* attacker, struct entity* defender);
bool ApplyRandomTrapEffect(struct trap* trap, struct entity* user, struct entity* target,
                           struct tile* tile, struct position* pos);
void ApplyGrudgeTrapEffect(struct entity* monster, struct position* pos);
bool ApplyTrapEffect(struct trap* trap, struct entity* user, struct entity* target,
                     struct tile* tile, struct position* pos, enum trap_id, bool random_trap);
void ChangeTrapOnTile(struct tile* tile, enum trap_id trap_id);
int SpawnMonstersAroundPos(struct entity* monster, struct position* pos, uint8_t num_enemies);
void RevealTrapsNearby(struct entity* monster);
bool RevealTrapAtPos(int x, int y);
void CheckBossFightVictory(struct entity* fainted_entity, enum monster_behavior behavior,
                           bool dont_change_music);
void ChangeTeamAnimationsToIdle(void);
bool IsFloorOver2(void);
bool ShouldRunMonsterAi(struct entity* monster);
bool DebugRecruitingEnabled(void);
void TryActivateIqBooster(void);
bool IsBehaviorLoneOutlaw(enum monster_behavior behavior);
bool IsSecretBazaarNpcBehavior(enum monster_behavior behavior);
void FreezeAnim(struct entity* entity);
void UnfreezeAnim(struct entity* entity);
bool TalkToSecretBazaarNpcStandard(int string_id, struct entity* shopkeeper,
                                   enum portrait_emotion emotion);
bool TalkToSecretBazaarNpcWithYesNoMenu(int string_id, struct entity* shopkeeper,
                                        enum portrait_emotion emotion,
                                        struct simple_menu_id_item* menu_items);
void MakeTargetFaceUserAndIdle(struct entity* target, struct entity* user);
void SubtractMoneyCarriedWithSfx(int amount);
void MakeSecretBazaarNpcsIdleInDirection(enum direction_id dir);
void ReopenMinimap(void);
void GonePebbleGradualPaletteShift(struct rgba* palette, uint32_t param_2);
bool TalkToSecretBazaarNpc(int string_id, struct entity* shopkeeper, enum portrait_emotion emotion,
                           struct simple_menu_id_item* menu_items, bool param_5);
struct action_16* GetLeaderAction(void);
enum action_id GetLeaderActionId(void);
void GetEntityTouchscreenArea(struct entity* entity, struct touchscreen_area* area);
void SetLeaderAction(void);
bool ShouldLeaderKeepRunning(void);
void CheckLeaderTile(void);
void ChangeLeader(void);
enum monster_gender GetPlayerGender(void);
void HandleHeldItemSwaps(struct entity* entity);
void TryPlaceItem(struct entity* user);
void UseSingleUseItemSelf(struct entity* user);
void UseSingleUseItemWrapper(struct entity* user);
void UseSingleUseItem(struct entity* user, struct entity* target);
void UseThrowableItem(struct entity* user);
void TalkToTeamMemberInFront(struct entity* entity);
void PlayerUseMove(struct entity* entity);
void UseRegularAttackOrStruggle(struct entity* entity, enum move_id move_id);
struct entity* GetShopkeeperIfTalkable(struct entity* leader);
void HandleShopTransaction(bool always_transact);
void TrySellToShop(bool param_1);
uint8_t TryBuyFromShop(bool param_1);
void TriggerThiefAlert(void);
void ResetDamageData(struct damage_data* damage);
void FreeLoadedAttackSpriteAndMore(void);
uint16_t SetAndLoadCurrentAttackAnimation(enum pack_file_id pack_id, uint16_t file_index);
void ClearLoadedAttackSprite(void);
uint16_t GetLoadedAttackSpriteId(void);
int DungeonGetTotalSpriteFileSize(enum monster_id monster_id);
void LoadMonsterSprites(void);
void LoadActiveMonsterSprites(void);
uint16_t DungeonGetSpriteIndex(enum monster_id monster_id);
bool JoinedAtRangeCheck2Veneer(struct dungeon_id_8 joined_at);
bool FloorNumberIsEven(void);
enum monster_id GetKecleonIdToSpawnByFloor(void);
void StoreSpriteFileIndexBothGenders(enum monster_id monster_id, int file_id);
void LoadMonsterSpriteInner(enum monster_id monster_id);
void SwapMonsterWanFileIndex(int src_id, int dst_id);
void LoadMonsterSprite(enum monster_id monster_id, undefined param_2);
void DeleteMonsterSpriteFile(enum monster_id monster_id);
void DeleteAllMonsterSpriteFiles(void);
bool MonsterCannotBeAddedToTeam(struct entity* entity);
void EuFaintCheck(bool non_team_member_fainted, bool set_unk_byte);
void HandleFaint(struct entity* fainted_entity, union damage_source damage_source,
                 struct entity* killer);
void MoveMonsterToPos(struct entity* entity, int x_pos, int y_pos, bool reset_prev_pos_fields);
struct entity* GetMonsterInFront(struct entity* entity);
void CreateMonsterSummaryFromEntity(struct monster_summary* monster_summary,
                                    struct entity* monster_entity);
void FillRecruitInfo(struct recruit_info* recruit_info, struct entity* monster);
void UpdateAiTargetPos(struct entity* monster);
void SetMonsterTypeAndAbility(struct entity* target);
void TryActivateSlowStart(void);
void TryActivateArtificialWeatherAbilities(void);
int GetMonsterApparentId(struct entity* target, enum monster_id current_id);
void TryActivateTraceAndColorChange(struct entity* attacker, struct entity* defender,
                                    struct move* move);
bool DefenderAbilityIsActive(struct entity* attacker, struct entity* defender,
                             enum ability_id ability_id, bool attacker_ability_enabled);
bool IsMonster(struct entity* entity);
void TryActivateConversion2(struct entity* attacker, struct entity* defender, struct move* move);
void TryActivateTruant(struct entity* entity);
void TryPointCameraToFarOffTeammate(struct entity* entity);
void TryPointCameraToMonster(struct entity* entity, undefined param_2, bool discover_minimap);
void ReevaluateSnatchMonster(void);
struct entity* GetRandomExplorerMazeMonster(void);
void RestorePpAllMovesSetFlags(struct entity* entity);
bool CheckTeamMemberIdxVeneer(int member_idx);
bool CheckMonsterTeamMemberIdx(struct entity* entity);
bool IsMonsterIdInNormalRangeVeneer(enum monster_id monster_id);
void ActivateTerrainEffects(struct entity* entity);
void BoostIQ(struct entity* entity, int iq_boost, bool suppress_logs);
void MakeMonsterIdleInDirection2(struct entity* entity, enum direction_id direction);
bool ShouldMonsterHeadToStairs(struct entity* entity);
void DisplayLinkedMovesWarnings(struct entity* entity, int move_slot);
bool MewSpawnCheck(enum monster_id monster_id, bool fail_if_mew);
void TryEndStatusWithAbility(struct entity* attacker, struct entity* defender);
void TryActivateNewFloorPpRestoration(bool suppress_logs);
bool ExclusiveItemEffectIsActive(struct entity* entity, enum exclusive_item_effect_id effect_id);
void TryActivateNewFloorHpRestoration(bool log_failure);
void TryActivateStairSensor(bool suppress_logs);
void TryActivateAcuteSniffer(bool suppress_logs);
bool ShouldTreatMonsterAsAlly(struct entity* entity1, struct entity* entity2);
struct entity* GetTeamMemberWithIqSkill(enum iq_skill_id iq_skill);
bool TeamMemberHasEnabledIqSkill(enum iq_skill_id iq_skill);
bool TeamLeaderIqSkillIsEnabled(enum iq_skill_id iq_skill);
int CountMovesOutOfPp(struct entity* entity);
bool HasSuperEffectiveMoveAgainstUser(struct entity* user, struct entity* target,
                                      bool ignore_moves_with_max_ginseng_not_99);
bool TryEatItem(struct entity* user, struct entity* target);
void SetDecoyAiTracker(struct entity* entity);
bool CheckSpawnThreshold(enum monster_id monster_id);
bool HasLowHealth(struct entity* entity);
bool AreEntitiesAdjacent(struct entity* first, struct entity* second);
bool IsHero(struct entity* entity);
int16_t FindMoveOnMonster(struct entity* entity, enum move_id move_id);
bool DoesMonsterHaveMove(struct entity* entity, enum move_id move_id);
bool IsSpecialStoryAllyOrClient(struct entity* entity);
void ResetTriggerFlags(struct entity* entity);
bool IsSpecialStoryAlly(struct monster* monster);
bool IsExperienceLocked(struct monster* monster);
struct entity* FindMonsterWithBehavior(enum monster_behavior monster_behavior);
int CountActiveMonsters(void);
bool IsMonsterLoneOutlaw(struct monster* monster);
bool IsSecretBazaarNpc(struct entity* entity);
bool IsTeamMemberOnFirstTurnInFixedRoom(struct monster* monster);
void InitOtherMonsterData(struct entity* entity, int fixed_room_stats_index, enum direction_id dir);
void InitEnemySpawnStats(void);
void InitEnemyStatsAndMoves(struct move* move_list, int16_t* hp, uint8_t* offensive_stats,
                            uint8_t* defensive_stats);
void InitExplorerMazeMonsterStatsMovesAndIq(struct move* move_list, int16_t* hp,
                                            uint8_t* offensive_stats, uint8_t* defensive_stats,
                                            int16_t* iq, enum monster_behavior behavior);
void SpawnTeam(undefined param_1);
void SpawnInitialMonsters(void);
struct entity* SpawnMonster(struct spawned_monster_data* monster_data, bool cannot_be_asleep);
void InitTeamMember(enum monster_id, int16_t x_position, int16_t y_position,
                    struct team_member* team_member_data, undefined param_5, undefined param_6,
                    undefined param_7, undefined param_8, undefined param_9);
void InitMonster(undefined param_1, struct entity* entity, struct spawned_monster_data* spawn_data,
                 undefined* param_4);
void SubInitMonster(struct monster* monster, bool flag);
void MarkShopkeeperSpawn(int x, int y, enum monster_id monster_id, enum monster_behavior behavior);
void SpawnShopkeepers(void);
uint16_t GetMaxHpAtLevel(enum monster_id monster_id, int level);
uint8_t GetOffensiveStatAtLevel(enum monster_id monster_id, int level, int stat_idx);
uint8_t GetDefensiveStatAtLevel(enum monster_id monster_id, int level, int stat_idx);
void GetOutlawSpawnData(struct spawned_target_data* outlaw);
bool ExecuteMonsterAction(struct entity* monster);
void TryActivateFlashFireOnAllMonsters(void);
bool HasStatusThatPreventsActing(struct entity* monster);
bool HasStatusThatPreventsLeaderActing(struct entity* monster);
enum mobility_type GetMobilityTypeCheckSlip(enum monster_id species, bool walk_on_water);
enum mobility_type GetMobilityTypeCheckSlipAndFloating(struct entity* monster,
                                                       enum monster_id species);
bool IsInvalidSpawnTile(enum monster_id monster_id, struct tile* tile);
bool CannotMoveToTile(struct entity* monster, struct position* tile_pos);
enum mobility_type GetMobilityTypeAfterIqSkills(struct entity* monster,
                                                enum mobility_type mobility_type);
bool CanMoveThroughWalls(struct entity* monster);
bool CannotStandOnTileNoMonsterCheck(struct entity* monster, struct position* tile_pos);
bool CannotStandOnTile(struct entity* monster, struct position* tile_pos);
int CalcSpeedStage(struct entity* entity, int counter_weight);
int CalcSpeedStageWrapper(struct entity* entity);
int GetNumberOfAttacks(struct entity* entity);
enum display_name_type GetMonsterDisplayNameType(struct monster* monster);
void GetMonsterName(char* buffer, struct monster* target_info);
void SetPreprocessorArgsStringToName(struct preprocessor_args* preprocessor_args, uint8_t pos,
                                     struct monster* monster, undefined param_4, uint8_t name_type);
bool IsMonsterDrowsy(struct entity* monster);
bool MonsterHasNonvolatileNonsleepStatus(struct entity* monster);
bool MonsterHasImmobilizingStatus(struct entity* monster);
bool MonsterHasAttackInterferingStatus(struct entity* monster);
bool MonsterHasSkillInterferingStatus(struct entity* monster);
bool MonsterHasLeechSeedStatus(struct entity* monster);
bool MonsterHasWhifferStatus(struct entity* monster);
bool IsMonsterVisuallyImpaired(struct entity* monster, bool check_held_item);
bool IsMonsterMuzzled(struct entity* monster);
bool MonsterHasMiracleEyeStatus(struct entity* monster);
bool MonsterHasNegativeStatus(struct entity* monster, bool check_held_item);
bool IsMonsterSleeping(struct entity* monster);
bool MonsterHasQuarterHp(struct entity* monster);
bool CheckVariousStatuses2(struct entity* entity, bool blind_check);
bool CanBeTalkedTo(struct entity* monster);
bool HasStatusThatPreventsOutlawEscaping(struct entity* monster);
bool CheckVariousConditions(struct entity* entity);
bool CheckVariousStatuses(struct entity* entity);
bool MonsterCannotAttack(struct entity* entity, bool skip_sleep);
bool CanMonsterMoveInDirection(struct entity* monster, enum direction_id direction);
enum mobility_type GetDirectionalMobilityType(struct entity* monster,
                                              enum mobility_type base_mobility,
                                              enum direction_id direction);
bool CanMonsterMoveOrSwapWithAllyInAnyDirection(struct entity* monster);
bool CanMonsterMoveOrSwapWithAllyInDirection(struct entity* monster, enum direction_id direction);
bool CanAttackInDirection(struct entity* monster, enum direction_id direction);
bool CanAiMonsterMoveInDirection(struct entity* monster, enum direction_id direction,
                                 bool* out_monster_in_target_position);
bool IsAtJunction(struct entity* monster);
bool ShouldAvoidFirstHit(struct entity* monster, bool should_avoid);
bool ShouldMonsterRunAway(struct entity* monster);
bool ShouldMonsterRunAwayAndShowEffect(struct entity* monster, bool show_run_away_effect);
void DisplayRunAwayIfTriggered(struct entity* monster, bool show_run_away_effect);
enum monster_treatment GetTreatmentBetweenMonsters(struct entity* entity1, struct entity* entity2,
                                                   bool see_invisible_targets,
                                                   bool ignore_petrified_targets);
enum monster_treatment GetTreatmentBetweenMonstersIgnoreStatus(struct entity* entity1,
                                                               struct entity* entity2);
bool SafeguardIsActive(struct entity* user, struct entity* target, bool log_message);
bool LeafGuardIsActive(struct entity* user, struct entity* target, bool log_message);
bool IsProtectedFromStatDrops(struct entity* user, struct entity* target, bool log_message);
bool NoGastroAcidStatus(struct entity* entity, enum ability_id ability_id);
bool AbilityIsActive(struct entity* entity, enum ability_id ability_id);
bool AbilityIsActiveVeneer(struct entity* entity, enum ability_id ability_id);
bool OtherMonsterAbilityIsActive(struct entity* user, enum ability_id ability_id);
bool LevitateIsActive(struct entity* entity);
bool MonsterIsType(struct entity* entity, enum type_id type_id);
bool IsTypeAffectedByGravity(struct entity* entity, enum type_id type_id);
bool HasTypeAffectedByGravity(struct entity* entity, enum type_id type_id);
bool CanSeeInvisibleMonsters(struct entity* entity);
bool IsTacticSet(struct entity* entity, enum tactic_id tactic_id);
bool HasDropeyeStatus(struct entity* entity);
bool IqSkillIsEnabled(struct entity* entity, enum iq_skill_id iq_id);
void UpdateIqSkills(struct monster* monster);
void UpdateIqSkillsWrapper(struct entity* entity);
bool CanSeeTeammate(struct monster* monster);
enum type_id GetMoveTypeForMonster(struct entity* entity, struct move* move);
int GetMovePower(struct entity* entity, struct move* move);
bool MonsterCanThrowItems(struct monster* monster);
bool UpdateStateFlags(struct monster* monster, uint16_t mask, bool set_flags);
bool IsProtectedFromNegativeStatus(struct entity* user, struct entity* target, bool log_message);
void AddExp(struct entity* attacker, struct entity* defender, int base_exp);
void EnemyEvolution(struct entity* entity);
void LevelUpItemEffect(struct entity* user, struct entity* target, int levels, bool message,
                       bool dialogue);
bool TryDecreaseLevel(struct entity* user, struct entity* target, int n_levels);
bool LevelUp(struct entity* user, struct entity* target, bool message, bool dialogue);
bool DungeonTmLearnMove(struct entity* user, enum move_id move_id);
void GetMonsterMoves(struct move_id_16* out_moves, enum monster_id monster_id, int level);
void EvolveMonster(struct entity* user, struct entity* target, enum monster_id new_monster_id);
void DisplayMonsterShadow(bool display_shadow, enum shadow_type shadow_type, bool yellow_circle,
                          int16_t x, int16_t y);
void DisplayMonster(struct entity* entity);
void AnimateFlyingMoves(struct entity* entity);
void ChangeMonsterAnimation(struct entity* monster, int8_t animation_id,
                            enum direction_id direction);
void MakeMonsterIdleInDirectionIfValid(struct entity* monster, enum direction_id direction);
void ChangeMonsterAnimationToIdle(struct entity* monster, enum direction_id direction);
void ChangeMonsterAnimationToHurt(struct entity* monster, enum direction_id direction);
uint8_t GetIdleAnimationId(struct entity* entity);
void MakeMonsterIdleInDirection(struct entity* entity, enum direction_id direction);
void DetermineAllMonsterShadow(void);
enum shadow_type DetermineMonsterShadow(struct entity* monster);
bool DisplayActions(struct entity* param_1);
void CheckNonLeaderTile(struct entity* entity);
bool EndNegativeStatusCondition(struct entity* user, struct entity* target, bool animation,
                                bool fail_message, bool remove_wrapping);
bool EndNegativeStatusConditionWrapper(struct entity* user, struct entity* target, bool animation,
                                       bool fail_message);
void TransferNegativeStatusCondition(struct entity* user, struct entity* target);
void EndSleepClassStatus(struct entity* user, struct entity* target);
void EndBurnClassStatus(struct entity* user, struct entity* target);
void EndFrozenClassStatus(struct entity* user, struct entity* target, bool log);
void EndCringeClassStatus(struct entity* user, struct entity* target);
void EndReflectClassStatus(struct entity* user, struct entity* target);
void TryRemoveSnatchedMonsterFromDungeonStruct(struct entity* user, struct entity* target);
void EndCurseClassStatus(struct entity* user, struct entity* target,
                         uint8_t next_curse_class_status_being_applied, bool log_message);
void EndLeechSeedClassStatus(struct entity* user, struct entity* target);
void EndSureShotClassStatus(struct entity* user, struct entity* target);
void EndInvisibleClassStatus(struct entity* user, struct entity* target, bool no_slip_message);
void EndBlinkerClassStatus(struct entity* user, struct entity* target);
void EndMuzzledStatus(struct entity* user, struct entity* target);
void EndMiracleEyeStatus(struct entity* user, struct entity* target);
void EndMagnetRiseStatus(struct entity* user, struct entity* target);
bool TransferNegativeBlinkerClassStatus(struct entity* user, struct entity* target);
bool TryEndPetrifiedOrSleepStatus(struct entity* user, struct entity* target);
void EndFrozenStatus(struct entity* user, struct entity* target);
void ResetTypeChanges(struct entity* user);
void EndProtectStatus(struct entity* user, struct entity* target);
void TryRestoreRoostTyping(struct entity* user, struct entity* target);
void TryTriggerMonsterHouse(struct entity* entity, bool outside_enemies);
bool ShouldMonsterFollowLeader(struct entity* monster);
struct entity* GetLeaderIfVisible(struct entity* monster);
void RunMonsterAi(struct entity* monster, int unused);
void ApplyDamageAndEffects(struct entity* attacker, struct entity* defender,
                           struct damage_data* damage_data, bool false_swipe, bool exp_on_faint,
                           union damage_source damage_source, bool defender_response, bool fissure);
bool ApplyDamage(struct entity* attacker, struct entity* defender, struct damage_data* damage_data,
                 bool false_swipe, bool exp_on_faint, union damage_source damage_source,
                 bool fissure);
bool AftermathCheck(struct entity* attacker, struct entity* defender,
                    union damage_source damage_source);
enum type_matchup GetTypeMatchupBothTypes(struct entity* attacker, struct entity* defender,
                                          enum type_id attack_type);
bool ScrappyShouldActivate(struct entity* attacker, struct entity* defender,
                           enum type_id attack_type);
bool IsTypeIneffectiveAgainstGhost(enum type_id attack_type);
bool GhostImmunityIsActive(struct entity* attacker, struct entity* defender, int target_type_idx);
enum type_matchup GetTypeMatchup(struct entity* attacker, struct entity* defender,
                                 int target_type_idx, enum type_id attack_type);
bool CalcTypeBasedDamageEffects(struct fx64_16* damage_mult_out, struct entity* attacker,
                                struct entity* defender, int attack_power, enum type_id attack_type,
                                struct damage_data* damage_out, bool partial);
int WeightWeakTypePicker(struct entity* user, struct entity* target, enum type_id move_type);
void CalcDamage(struct entity* attacker, struct entity* defender, enum type_id attack_type,
                int attack_power, int crit_chance, struct damage_data* damage_out,
                fx32_8 damage_mult_fp, enum move_id move_id, bool full_calc);
void ApplyDamageAndEffectsWrapper(struct entity* monster, int damage, enum damage_message message,
                                  union damage_source damage_source);
void CalcRecoilDamageFixed(struct entity* attacker, int fixed_damage, bool exp_on_faint,
                           struct damage_data* damage_out, enum move_id move_id,
                           enum type_id attack_type, union damage_source damage_source,
                           enum damage_message damage_message, bool defender_response,
                           bool fissure);
void CalcDamageFixed(struct entity* attacker, struct entity* defender, int fixed_damage,
                     bool exp_on_faint, struct damage_data* damage_out, enum type_id attack_type,
                     enum move_category move_category, union damage_source damage_source,
                     enum damage_message damage_message, bool defender_response, bool fissure);
void CalcDamageFixedNoCategory(struct entity* attacker, struct entity* defender, int fixed_damage,
                               bool exp_on_faint, struct damage_data* damage_out,
                               enum type_id attack_type, union damage_source damage_source,
                               enum damage_message damage_message, bool defender_response,
                               bool fissure);
void CalcDamageFixedWrapper(struct entity* attacker, struct entity* defender, int fixed_damage,
                            bool exp_on_faint, struct damage_data* damage_out,
                            enum type_id attack_type, enum move_category move_category,
                            union damage_source damage_source, enum damage_message damage_message,
                            bool defender_response, bool fissure);
void UpdateShopkeeperModeAfterAttack(struct entity* attacker, struct entity* defender);
void UpdateShopkeeperModeAfterTrap(struct entity* shopkeeper, bool non_team_member);
void ResetDamageCalcDiagnostics(void);
void PointCameraToMonsterWrapper(struct entity* entity);
bool IsEitherMonsterInvalid(struct entity* entity1, struct entity* entity2);
void SwapDefensiveStages(struct entity* attacker, struct entity* defender, bool log_message);
void SwapDefensiveMultipliers(struct entity* attacker, struct entity* defender, bool log_message);
void SwapOffensiveStages(struct entity* attacker, struct entity* defender, bool log_message);
void SwapOffensiveMultipliers(struct entity* attacker, struct entity* defender, bool log_message);
void SwapHitChanceStages(struct entity* attacker, struct entity* defender, bool log_message);
void SwapUserAtkAndDefModifiers(struct entity* attacker, struct entity* defender, bool log_message);
bool SpecificRecruitCheck(enum monster_id monster_id);
bool RecruitCheck(struct entity* user, struct entity* target);
bool TryRecruit(struct entity* user, struct entity* recruit, struct recruit_info* recruit_info);
void TrySpawnMonsterAndTickSpawnCounter(void);
void AiDecideUseItem(struct entity* entity);
void GetPossibleAiThrownItemDirections(struct entity* entity, int ally_or_enemy, struct item* item,
                                       bool always_add);
void GetPossibleAiArcItemTargets(struct entity* user, struct item* item, struct position* positions,
                                 bool always_add_position);
void TryNonLeaderItemPickUp(struct entity* entity);
bool GetExclusiveItemWithEffectFromBag(struct entity* entity,
                                       enum exclusive_item_effect_id effect_id, struct item* item);
bool AuraBowIsActive(struct entity* entity);
int ExclusiveItemOffenseBoost(struct entity* entity, int move_category_idx);
int ExclusiveItemDefenseBoost(struct entity* entity, int move_category_idx);
int TeamMemberHasItemActive(struct entity* monsters, enum item_id item_id);
bool TeamMemberHasExclusiveItemEffectActive(enum exclusive_item_effect_id effect_id);
enum direction_id FindDirectionOfAdjacentMonsterWithItem(struct entity* entity,
                                                         enum item_id item_id);
void TrySpawnEnemyItemDrop(struct entity* attacker, struct entity* defender);
void TickNoSlipCap(struct entity* entity);
void ActivateEndOfTurnEffects(struct entity* entity);
void TickStatusAndHealthRegen(struct entity* entity);
void InflictSleepStatusSingle(struct entity* entity, int turns);
void TryInflictSleepStatus(struct entity* user, struct entity* target, int turns, bool log_failure);
bool IsProtectedFromSleepClassStatus(struct entity* user, struct entity* target,
                                     bool ignore_safeguard, bool ingnore_protections,
                                     bool log_failure);
void TryInflictNightmareStatus(struct entity* user, struct entity* target, int turns);
void TryInflictNappingStatus(struct entity* user, struct entity* target, int turns);
void TryInflictYawningStatus(struct entity* user, struct entity* target, int turns);
void TryInflictSleeplessStatus(struct entity* user, struct entity* target);
bool TryInflictPausedStatus(struct entity* user, struct entity* target, bool check_safeguard,
                            int turns, bool log_failure, bool check_only);
bool TryInflictInfatuatedStatus(struct entity* user, struct entity* target, bool log_failure,
                                bool check_only);
bool TryInflictBurnStatus(struct entity* user, struct entity* target, bool special_effect,
                          bool log_failure, bool check_only);
void TryInflictBurnStatusWholeTeam(void);
bool TryInflictPoisonedStatus(struct entity* user, struct entity* target, bool log_failure,
                              bool check_only);
bool TryInflictBadlyPoisonedStatus(struct entity* user, struct entity* target, bool log_failure,
                                   bool check_only);
void TryInflictFrozenStatus(struct entity* user, struct entity* target, bool log_failure);
void TryInflictConstrictionStatus(struct entity* user, struct entity* target, int animation_id,
                                  bool log_failure);
void TryInflictShadowHoldStatus(struct entity* user, struct entity* target, bool check_only);
void TryInflictIngrainStatus(struct entity* user, struct entity* target);
void TryInflictWrappedStatus(struct entity* user, struct entity* target);
void FreeOtherWrappedMonsters(struct entity* entity);
void TryInflictPetrifiedStatus(struct entity* user, struct entity* target);
void LowerOffensiveStat(struct entity* user, struct entity* target, int stat_idx, int16_t n_stages,
                        bool check_is_protected_from_stat_drops,
                        bool log_message_if_protected_from_stat_drops);
void LowerDefensiveStat(struct entity* user, struct entity* target, int stat_idx, int16_t n_stages,
                        bool check_is_protected_from_stat_drops,
                        bool log_message_if_protected_from_stat_drops);
void BoostOffensiveStat(struct entity* user, struct entity* target, int stat_idx, int16_t n_stages);
void BoostDefensiveStat(struct entity* user, struct entity* target, int stat_idx, int16_t n_stages);
int FlashFireShouldActivate(struct entity* attacker, struct entity* defender);
void ActivateFlashFire(struct entity* attacker, struct entity* defender);
void ApplyOffensiveStatMultiplier(struct entity* user, struct entity* target, int stat_idx,
                                  int multiplier, bool display_message);
void ApplyDefensiveStatMultiplier(struct entity* user, struct entity* target, int stat_idx,
                                  int multiplier, bool display_message);
void BoostHitChanceStat(struct entity* user, struct entity* target, int stat_idx);
void LowerHitChanceStat(struct entity* user, struct entity* target, int stat_idx,
                        bool display_message);
bool TryInflictCringeStatus(struct entity* user, struct entity* target, bool log_failure,
                            bool check_only);
bool TryInflictParalysisStatus(struct entity* user, struct entity* target, bool log_failure,
                               bool check_only);
void BoostSpeed(struct entity* user, struct entity* target, int n_stages, int turns,
                bool log_failure);
void BoostSpeedOneStage(struct entity* user, struct entity* target, int turns, bool log_failure);
void LowerSpeed(struct entity* user, struct entity* target, int n_stages, bool log_failure);
bool TrySealMove(struct entity* user, struct entity* target, bool only_check);
void BoostOrLowerSpeed(struct entity* user, struct entity* target);
void ResetHitChanceStat(struct entity* user, struct entity* target, int stat_idx, int param_4);
bool ExclusiveItemEffectIsActiveWithLogging(struct entity* user, struct entity* target,
                                            bool should_log, int message_id,
                                            enum exclusive_item_effect_id effect_id);
void LogMessageWithTargetAndExclusiveItemName(struct entity* user, struct entity* target,
                                              int message_id, enum exclusive_item_effect_id effect);
bool TryActivateQuickFeet(struct entity* attacker, struct entity* defender);
void TryInflictTerrifiedStatus(struct entity* user, struct entity* target);
bool TryInflictGrudgeStatus(struct entity* user, struct entity* target, bool log_message);
bool TryInflictConfusedStatus(struct entity* user, struct entity* target, bool log_failure,
                              bool check_only);
bool TryInflictCoweringStatus(struct entity* user, struct entity* target, bool log_failure,
                              bool check_only);
bool TryRestoreHp(struct entity* user, struct entity* target, int hp_restoration);
bool TryIncreaseHp(struct entity* user, struct entity* target, int hp_restoration, int max_hp_boost,
                   bool log_failure);
void RevealItems(struct entity* user, struct entity* target);
void RevealStairs(struct entity* user, struct entity* target);
void RevealEnemies(struct entity* user, struct entity* target);
bool TryInflictLeechSeedStatus(struct entity* user, struct entity* target, bool log_failure,
                               bool check_only);
void EndLeechSeedClassStatusForAllTargets(struct entity* user);
void TryInflictDestinyBondStatus(struct entity* user, struct entity* target);
void TryInflictSureShotStatus(struct entity* user, struct entity* target, uint8_t turns);
void TryInflictWhifferStatus(struct entity* user, struct entity* target, uint8_t turns,
                             bool only_check);
void TryInflictSetDamageStatus(struct entity* user, struct entity* target);
void TryInflictFocusEnergyStatus(struct entity* user, struct entity* target);
bool TryInflictDecoyStatus(struct entity* user, struct entity* target, undefined unk_decoy_tracker,
                           bool log_message, bool only_check);
void TryInflictCurseStatus(struct entity* user, struct entity* target, bool log_message);
void TryInflictSnatchStatus(struct entity* user, struct entity* target);
bool TryInflictTauntStatus(struct entity* user, struct entity* target, bool only_check);
bool TryInflictStockpileStatus(struct entity* user, struct entity* target);
void TryInflictInvisibleStatus(struct entity* user, struct entity* target);
bool TryInflictPerishSongStatus(struct entity* user, struct entity* target, bool only_check);
bool TryInflictEncoreStatus(struct entity* user, struct entity* target, bool only_check);
void TryDecreaseBelly(struct entity* user, struct entity* target, int belly_lost,
                      int max_belly_shrink);
void TryIncreaseBelly(struct entity* user, struct entity* target, int belly_restoration,
                      int max_belly_boost, bool log_failure);
bool TryInflictMuzzledStatus(struct entity* user, struct entity* target, bool only_check);
void TryTransform(struct entity* user, struct entity* target);
void TryInflictMobileStatus(struct entity* user, struct entity* target);
bool TryInflictExposedStatus(struct entity* user, struct entity* target, int effect_id,
                             bool only_check);
void TryActivateIdentifyCondition(struct entity* user, struct entity* target);
bool TryInflictBlinkerStatus(struct entity* user, struct entity* target, bool check_only,
                             bool is_permanent);
bool IsBlinded(struct entity* entity, bool check_held_item);
bool TryInflictCrossEyedStatus(struct entity* user, struct entity* target, bool check_only);
void TryInflictEyedropStatus(struct entity* user, struct entity* target);
bool TryInflictSlipStatus(struct entity* user, struct entity* target);
bool TryInflictDropeyeStatus(struct entity* user, struct entity* target);
void RestoreAllMovePP(struct entity* user, struct entity* target, int pp, bool suppress_logs);
void RestoreOneMovePP(struct entity* user, struct entity* target, int move_index, int pp,
                      bool log_message);
void RestoreRandomMovePP(struct entity* user, struct entity* target, int pp, bool log_message);
void ApplyProteinEffect(struct entity* user, struct entity* target, int stat_boost);
void ApplyCalciumEffect(struct entity* user, struct entity* target, int stat_boost);
void ApplyIronEffect(struct entity* user, struct entity* target, int stat_boost);
void ApplyZincEffect(struct entity* user, struct entity* target, int stat_boost);
void TryInflictLongTossStatus(struct entity* user, struct entity* target);
void TryInflictPierceStatus(struct entity* user, struct entity* target);
bool TryInflictGastroAcidStatus(struct entity* user, struct entity* target, bool log_message,
                                bool check_only);
void SetAquaRingHealingCountdownTo4(struct entity* entity);
void ApplyAquaRingHealing(struct entity* entity);
void TryInflictAquaRingStatus(struct entity* user, struct entity* target);
void TryInflictLuckyChantStatus(struct entity* user, struct entity* target);
bool TryInflictHealBlockStatus(struct entity* user, struct entity* target, bool log_message,
                               bool check_only);
bool MonsterHasEmbargoStatus(struct entity* entity);
void LogItemBlockedByEmbargo(struct entity* entity);
bool TryInflictEmbargoStatus(struct entity* user, struct entity* target, bool log_message,
                             bool check_only);
bool TryInflictMiracleEyeStatus(struct entity* user, struct entity* target, bool check_only);
void TryInflictMagnetRiseStatus(struct entity* user, struct entity* target);
bool IsFloating(struct entity* entity);
void SetTwoTurnInvincibility(struct entity* target, enum two_turn_invincibility value);
void WaitUntilMonsterFliesOffscreen(struct entity* entity);
void WaitUntilMonsterIsBackOnGround(struct entity* entity);
void BeginChargedMove(struct entity* user, struct entity* target, enum status_two_turn_id status,
                      struct move* move, char* message);
void EndTwoTurnMove(struct entity* entity);
void SetReflectStatus(struct entity* user, struct entity* target, enum status_reflect_id status);
void TryInflictSafeguardStatus(struct entity* user, struct entity* target);
void TryInflictMistStatus(struct entity* user, struct entity* target);
void TryInflictWishStatus(struct entity* user, struct entity* target);
void TryInflictMagicCoatStatus(struct entity* user, struct entity* target);
void TryInflictLightScreenStatus(struct entity* user, struct entity* target);
void TryInflictReflectStatus(struct entity* user, struct entity* target);
void TryInflictProtectStatus(struct entity* user, struct entity* target);
void TryInflictMirrorCoatStatus(struct entity* user, struct entity* target);
void TryInflictEndureStatus(struct entity* user, struct entity* target);
void TryInflictMirrorMoveStatus(struct entity* user, struct entity* target);
void TryInflictConversion2Status(struct entity* user, struct entity* target);
void TryInflictVitalThrowStatus(struct entity* user, struct entity* target);
void TryResetStatChanges(struct entity* attacker, struct entity* defender, bool force_animation);
int MirrorMoveIsActive(struct entity* entity);
int MistIsActive(struct entity* entity);
int Conversion2IsActive(struct entity* entity);
void ResetAiCanAttackInDirection(void);
int AiConsiderMove(struct ai_possible_move* ai_possible_move, struct entity* monster,
                   struct move* move);
int TryAddTargetToAiTargetList(int current_num_targets, struct move_target_and_range move_ai_range,
                               struct entity* user, struct entity* target, struct move* move,
                               bool check_all_conditions);
bool IsAiTargetEligible(struct move_target_and_range move_ai_range, struct entity* user,
                        struct entity* target, struct move* move, bool check_all_conditions);
int WeightMoveWithIqSkills(struct entity* user, struct move_target_and_range move_ai_range,
                           struct entity* target, enum type_id move_type);
bool TargetRegularAttack(struct entity* user, enum direction_id* direction, bool skip_petrified);
bool IsTargetInRange(struct entity* user, struct entity* target, enum direction_id direction,
                     int n_tiles);
bool ShouldUsePp(struct entity* entity);
void AiUseMove(struct entity* entity);
struct move_target_and_range GetEntityMoveTargetAndRange(struct entity* entity, struct move* move,
                                                         bool is_ai);
struct natural_gift_item_info* GetEntityNaturalGiftInfo(struct entity* entity);
enum type_id GetEntityWeatherBallType(struct entity* entity);
void UseMoveByMoveId(struct entity* entity, enum move_id move_id, bool add_move_if_not_exists);
void ActivateMotorDrive(struct entity* entity);
void TryActivateFrisk(struct entity* attacker, struct entity* defender);
void TryActivateBadDreams(struct entity* entity);
void ActivateStench(struct entity* entity);
void TryActivateSteadfast(struct entity* attacker, struct entity* defender);
bool IsInSpawnList(undefined* spawn_list, enum monster_id monster_id);
int ChangeShayminForme(struct entity* entity, int forme);
void ApplyItemEffect(undefined4 param_1, undefined4 param_2, undefined4 param_3,
                     struct entity* attacker, struct entity* defender, struct item* thrown_item);
void ApplyCheriBerryEffect(struct entity* user, struct entity* target);
void ApplyPechaBerryEffect(struct entity* user, struct entity* target);
void ApplyRawstBerryEffect(struct entity* user, struct entity* target);
void ApplyHungerSeedEffect(struct entity* user, struct entity* target);
void ApplyVileSeedEffect(struct entity* user, struct entity* target);
void ApplyViolentSeedEffect(struct entity* user, struct entity* target);
void ApplyGinsengEffect(struct entity* user, struct entity* target);
void ApplyBlastSeedEffect(struct entity* user, struct entity* target, bool thrown);
void ApplyGummiBoostsDungeonMode(struct entity* user, struct entity* target,
                                 enum type_id gummi_type, int random_stat_boost);
bool CanMonsterUseItem(struct entity* entity, struct item* item);
void ApplyGrimyFoodEffect(struct entity* user, struct entity* target);
void ApplyMixElixirEffect(struct entity* user, struct entity* target);
void ApplyDoughSeedEffect(struct entity* user, struct entity* target);
void ApplyViaSeedEffect(struct entity* user, struct entity* target);
void ApplyGravelyrockEffect(struct entity* user, struct entity* target);
void ApplyGonePebbleEffect(struct entity* user, struct entity* target);
void ApplyGracideaEffect(struct entity* user, struct entity* target);
int GetAiUseItemProbability(struct entity* item_consumer, struct item* item, uint32_t flags);
bool IsAdjacentToEnemy(struct entity* entity);
bool ShouldTryEatItem(enum item_id item_id);
int GetMaxPpWrapper(struct move* move);
void InitMoveWrapper(undefined4 param_1, struct move* move, enum move_id move_id);
bool MoveIsNotPhysical(enum move_id move_id);
bool CategoryIsNotPhysical(enum move_category category_id);
void MakeFloorOneRoom(struct entity* user);
void TryHurl(struct entity* user, struct entity* target);
void TryDrought(struct entity* user);
void TryTrawl(struct entity* user);
void TryPounce(struct entity* user, struct entity* target, enum direction_id direction);
void TryBlowAway(struct entity* user, struct entity* target, enum direction_id direction);
void TryExplosion(struct entity* user, struct entity* target, struct position* pos, int radius,
                  enum type_id attack_type, union damage_source damage_source);
void TryAftermathExplosion(struct entity* user, struct entity* target, struct position* pos,
                           int radius, enum type_id attack_type, union damage_source damage_source);
void CalcExplosionDamage(struct entity* user, struct entity* target, enum type_id attack_type,
                         enum move_id move_id, uint32_t base_fixed_damage);
void CalcAftermathExplosionDamage(struct entity* user, struct entity* target,
                                  enum type_id attack_type, enum move_id move_id,
                                  uint32_t base_fixed_damage);
void TryWarp(struct entity* user, struct entity* target, enum warp_type warp_type,
             struct position* position);
void EnsureCanStandCurrentTile(struct entity* entity);
void UseMove(struct entity* entity, uint16_t move_index, undefined4 param_3, undefined4 param_4,
             undefined4 param5);
void TryActivateNondamagingDefenderAbility(struct entity* entity);
void TryActivateNondamagingDefenderExclusiveItem(struct entity* attacker, struct entity* defender);
int GetMoveRangeDistance(struct entity* user, struct move* move, bool check_two_turn_moves);
bool MoveHitCheck(struct entity* attacker, struct entity* defender, struct move* move,
                  bool use_second_accuracy, bool never_miss_self);
void BuildMoveTargetList(struct target_list* output, struct entity* user, struct move* move);
bool IsHyperBeamVariant(struct move* move);
bool IsChargingTwoTurnMove(struct entity* user, struct move* move);
bool IsChargingAnyTwoTurnMove(struct entity* entity, bool charge_check_unused);
bool HasMaxGinsengBoost99(struct move* move);
bool TwoTurnMoveForcedMiss(struct entity* target, struct move* move);
bool DungeonRandOutcomeUserTargetInteraction(struct entity* user, struct entity* target,
                                             int percentage);
bool DungeonRandOutcomeUserAction(struct entity* user, int percentage);
bool CanAiUseMove(struct entity* monster, int move_index, bool extra_checks);
bool CanMonsterUseMove(struct entity* monster, struct move* move, bool extra_checks);
void UpdateMovePp(struct entity* entity, bool can_consume_pp);
union damage_source GetDamageSourceWrapper(struct move* move, enum item_id item_id);
int LowerSshort(int x);
void PlayMoveAnimation(struct entity* user, struct entity* target, struct move* move,
                       struct position* position);
enum move_id GetMoveAnimationId(enum move_id move_id, enum weather_id apparent_weather,
                                bool should_play_alternative_animation);
bool ShouldMovePlayAlternativeAnimation(struct entity* user, struct move* move);
bool IsMoveBlockedByTerrain(struct entity* user, struct move* move);
void ExecuteMoveEffect(struct target_list* targets, struct entity* attacker, struct move* move,
                       enum item_id item_id, undefined4 param_5);
bool DoMoveDamageInlined(struct entity* attacker, struct entity* defender, struct move* move,
                         enum item_id item_id);
int DealDamage(struct entity* attacker, struct entity* defender, struct move* move,
               fx32_8 damage_mult_fp, enum item_id item_id);
int DealDamageWithTypeAndPowerBoost(struct entity* attacker, struct entity* defender,
                                    struct move* move, fx32_8 damage_mult_fp, enum item_id item_id,
                                    enum type_id attack_type, int16_t power_boost);
int DealDamageProjectile(struct entity* attacker, struct entity* defender, struct move* move,
                         int power, fx32_8 damage_mult_fp, enum item_id item_id);
int DealDamageWithType(struct entity* attacker, struct entity* defender, enum type_id attack_type,
                       struct move* move, fx32_8 damage_mult_fp, enum item_id item_id);
int PerformDamageSequence(struct entity* attacker, struct entity* defender, struct move* move,
                          struct damage_data* damage_out, union damage_source damage_source);
bool CanHitWithRegularAttack(struct entity* attacker, struct entity* defender);
bool StatusCheckerCheck(struct entity* attacker, struct move* move);
bool StatusCheckerCheckOnTarget(struct entity* attacker, struct entity* target, struct move* move);
bool HasLastUsedMove(struct move* moves);
enum weather_id GetApparentWeather(struct entity* entity);
bool SetNewFloorWeather(void);
void InitNaturalWeather(enum weather_id weather_id);
void HandleWeatherFormChanges(bool weather_text);
void TryWeatherFormChange(struct entity* entity);
void ActivateSportCondition(bool water_sport);
bool TryActivateWeather(bool param_1, bool param_2);
int DigitCount(int n);
void LoadTextureUi(void);
void InitUi3dElement(struct render_3d_element_64* element64, undefined4 pal_vram_offset_upper);
int GetPaletteBaseAddressOv29(undefined4 pal_vram_offset_upper, undefined4 pal_vram_offset_lower);
int DisplayNumberTextureUi(int16_t x, int16_t y, int n, int ally_mode);
int DisplayCharTextureUi(struct render_3d_element_64* element64, int16_t x, int16_t y, int char_id,
                         undefined4 pal_vram_offset_lower);
void DisplayUi(void);
struct tile* GetTile(int x, int y);
struct tile* GetTileSafe(int x, int y);
bool IsFullFloorFixedRoom(void);
bool IsCurrentTilesetBackground(void);
void TrySpawnGoldenChamber(void);
void CountItemsOnFloorForAcuteSniffer(void);
void GetStairsSpawnPosition(int16_t* x, int16_t* y);
bool PositionIsOnStairs(int x, int y);
uint8_t GetStairsRoom(void);
uint16_t GetDefaultTileTextureId(void);
void DetermineAllTilesWalkableNeighbors(void);
void DetermineTileWalkableNeighbors(int x, int y);
void UpdateTrapsVisibility(void);
void DrawTileGrid(struct position* pos, undefined param_2, undefined param_3, undefined param_4);
void HideTileGrid(void);
void DiscoverMinimap(struct position* pos);
bool PositionHasItem(struct position* pos);
bool PositionHasMonster(struct position* pos);
bool TrySmashWall(struct position* pos);
bool PrepareAbsoluteMoverSmash(struct position* pos);
void AbsoluteMoverSmashWall(struct position* pos);
bool IsTileGround(struct position* pos);
bool IsWaterTileset(void);
void RemoveMonsterFromTile(struct entity* entity, int x, int y);
enum monster_id GetRandomSpawnMonsterID(void);
uint8_t GetSurroundingEnemies(struct entity* user, struct entity** targets);
bool NearbyAllyIqSkillIsEnabled(struct entity* entity, enum iq_skill_id iq_skill);
struct entity* FindAdjacentEnemy(struct entity* monster);
bool IsAdjacentToEnemyIgnoreTreatment(struct entity* monster);
void ResetGravity(void);
bool GravityIsActive(void);
bool TryActivateGravity(void);
void RevealAttackedTile(struct position* pos);
void ResetVictoryCounter(void);
bool ShouldBoostKecleonShopSpawnChance(void);
void SetShouldBoostKecleonShopSpawnChance(bool value);
void UpdateShouldBoostKecleonShopSpawnChance(void);
bool GetDoughSeedFlag(void);
void SetDoughSeedFlag(bool value);
void TrySpawnDoughSeedPoke(void);
bool IsSecretBazaar(void);
bool ShouldBoostHiddenStairsSpawnChance(void);
void SetShouldBoostHiddenStairsSpawnChance(bool value);
void UpdateShouldBoostHiddenStairsSpawnChance(void);
bool IsSecretRoom(void);
bool IsSecretFloor(void);
enum hidden_stairs_type GetCurrentHiddenStairsType(void);
bool HiddenStairsPresent(void);
bool PositionIsOnHiddenStairs(struct position* position);
void HiddenStairsTrigger(bool show_message);
enum hidden_stairs_type GetHiddenStairsField(void);
void SetHiddenStairsField(enum hidden_stairs_type hidden_stairs);
enum hidden_stairs_type GetHiddenFloorField(void);
void SetHiddenFloorField(enum hidden_stairs_type hidden_floor);
void LoadWeather3DFiles(void);
bool Weather3DEffectActive(void);
void RenderWeather3D(void);
struct minimap_display_data* GetMinimapData(void);
void DrawMinimapTile(int x, int y);
void FlashLeaderIcon(undefined param_1);
void UpdateMinimap(void);
void SetMinimapDataE447(uint8_t value);
uint8_t GetMinimapDataE447(void);
void SetMinimapDataE448(uint8_t value);
void InitWeirdMinimapMatrix(void);
void InitMinimapDisplayTile(struct minimap_display_tile* minimap_display_tile, undefined* ptr);
void LoadFixedRoomDataVeneer(void);
void UnloadFixedRoomData(void);
bool IsNormalFloor(void);
void GenerateFloor(void);
enum terrain_type GetTileTerrain(struct tile* tile);
uint32_t DungeonRand100(void);
void ClearHiddenStairs(void);
void FlagHallwayJunctions(int x0, int y0, int x1, int y1);
void GenerateStandardFloor(int grid_size_x, int grid_size_y, struct floor_properties* floor_props);
void GenerateOuterRingFloor(struct floor_properties* floor_props);
void GenerateCrossroadsFloor(struct floor_properties* floor_props);
void GenerateLineFloor(struct floor_properties* floor_props);
void GenerateCrossFloor(struct floor_properties* floor_props);
void GenerateBeetleFloor(struct floor_properties* floor_props);
void MergeRoomsVertically(int x, int y0, int dy, struct dungeon_grid_cell* grid);
void GenerateOuterRoomsFloor(int grid_size_x, int grid_size_y,
                             struct floor_properties* floor_props);
bool IsNotFullFloorFixedRoom(enum fixed_room_id fixed_room_id);
bool GenerateFixedRoom(enum fixed_room_id fixed_room_id, struct floor_properties* floor_props);
void GenerateOneRoomMonsterHouseFloor(void);
void GenerateTwoRoomsWithMonsterHouseFloor(void);
void GenerateExtraHallways(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                           int n_extra_hallways);
void GetGridPositions(int* grid_starts_x, int* grid_starts_y, int grid_size_x, int grid_size_y);
void InitDungeonGrid(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y);
void AssignRooms(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y, int n_rooms);
void CreateRoomsAndAnchors(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                           int* grid_starts_x, int* grid_starts_y, struct room_flags room_flags);
void GenerateSecondaryStructures(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y);
void AssignGridCellConnections(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                               int cursor_x, int cursor_y, struct floor_properties* floor_props);
void CreateGridCellConnections(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                               int* grid_starts_x, int* grid_starts_y, bool disable_room_merging);
void GenerateRoomImperfections(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y);
void CreateHallway(int x0, int y0, int x1, int y1, bool vertical, int x_mid, int y_mid);
void EnsureConnectedGrid(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                         int* grid_starts_x, int* grid_starts_y);
void SetTerrainObstacleChecked(struct tile* tile, bool use_secondary_terrain, uint8_t room);
void FinalizeJunctions(void);
void GenerateKecleonShop(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                         int spawn_chance);
void GenerateMonsterHouse(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                          int spawn_chance);
void GenerateMazeRoom(struct dungeon_grid_cell* grid, int grid_size_x, int grid_size_y,
                      int spawn_chance);
void GenerateMaze(struct dungeon_grid_cell* grid_cell, bool use_secondary_terrain);
void GenerateMazeLine(int x0, int y0, int xmin, int ymin, int xmax, int ymax,
                      bool use_secondary_terrain, uint8_t room);
void SetSpawnFlag5(struct dungeon_grid_cell* grid_cell);
bool IsNextToHallway(int x, int y);
void ResolveInvalidSpawns(void);
void ConvertSecondaryTerrainToChasms(void);
void EnsureImpassableTilesAreWalls(void);
void InitializeTile(struct tile* tile);
void ResetFloor(void);
bool PosIsOutOfBounds(int x, int y);
void ShuffleSpawnPositions(struct spawn_position* spawn_positions, int n_spawn_positions);
void MarkNonEnemySpawns(struct floor_properties* floor_props, bool empty_monster_house);
void MarkEnemySpawns(struct floor_properties* floor_props, bool empty_monster_house);
void SetSecondaryTerrainOnWall(struct tile* tile);
void GenerateSecondaryTerrainFormations(uint8_t test_flag, struct floor_properties* floor_props);
bool StairsAlwaysReachable(int x_stairs, int y_stairs, bool mark_unreachable);
union fixed_room_action GetNextFixedRoomAction(void);
void ConvertWallsToChasms(void);
void ResetInnerBoundaryTileRows(void);
void ResetImportantSpawnPositions(struct dungeon_generation_info* gen_info);
void SpawnStairs(uint8_t* pos, struct dungeon_generation_info* gen_info,
                 enum hidden_stairs_type hidden_stairs_type);
enum hidden_stairs_type GetHiddenStairsType(struct dungeon_generation_info* gen_info,
                                            struct floor_properties* floor_props);
int GetFinalKecleonShopSpawnChance(int base_kecleon_shop_chance);
void ResetHiddenStairsSpawn(void);
void PlaceFixedRoomTile(struct tile* tile, union fixed_room_action action, int x, int y,
                        bool place_item_or_trap);
enum direction_id FixedRoomActionParamToDirection(uint8_t fixed_room_action_param);
void TryOpenKeyDoor(struct entity* user, struct tile* tile, int success_msg_id, int fail_msg_id);
void ApplyKeyEffect(struct entity* user, struct entity* target);
void LoadFixedRoomData(void);
int LoadFixedRoom(int param_1, int param_2, int param_3, undefined4 param_4);
void OpenFixedBin(void);
void CloseFixedBin(void);
bool AreOrbsAllowed(enum fixed_room_id fixed_room_id);
bool AreTileJumpsAllowed(enum fixed_room_id fixed_room_id);
bool AreTrawlOrbsAllowed(enum fixed_room_id fixed_room_id);
bool AreOrbsAllowedVeneer(enum fixed_room_id fixed_room_id);
bool AreLateGameTrapsEnabled(enum fixed_room_id fixed_room_id);
bool AreMovesEnabled(enum fixed_room_id fixed_room_id);
bool IsRoomIlluminated(enum fixed_room_id fixed_room_id);
enum monster_id GetMatchingMonsterId(enum monster_id monster_id, undefined4 param_2,
                                     undefined4 param_3);
void GenerateItemExplicit(struct item* item, enum item_id item_id, uint16_t quantity, bool sticky);
void GenerateAndSpawnItem(enum item_id item_id, int16_t x, int16_t y, uint16_t quantity,
                          bool sticky, bool check_in_bag);
bool IsHiddenStairsFloor(void);
bool IsSecretBazaarVeneer(void);
void InteractWithSecretBazaarNpc(struct entity* user, struct entity* shopkeeper);
void PrepareItemForPrinting(uint8_t tag_id, struct item* item);
void PrepareItemForPrinting2(struct preprocessor_args* preprocessor_args, uint8_t tag_id,
                             struct item* item);
void GenerateStandardItem(struct item* item, enum item_id item_id,
                          enum gen_item_stickiness sticky_type);
void GenerateCleanItem(struct item* item, enum item_id item_id);
void TryLeaderItemPickUp(struct position* position, bool flag);
bool SpawnItem(struct position* position, struct item* item, bool flag);
void RemoveGroundItem(struct position* position, bool update_shop_counters);
bool DisplayItem(struct entity* item, bool hallucinate, bool on_floor, enum direction_id dir,
                 bool priority);
void SpawnDroppedItemWrapper(struct entity* entity, struct position* pos, struct item* item,
                             bool consider_blinded);
void SpawnDroppedItem(struct entity* entity, struct entity* item_entity, struct item* item,
                      int param_4, int16_t* dir_xy, bool consider_blinded);
bool TryGenerateUnownStoneDrop(struct item* item, enum monster_id monster_id);
bool HasHeldItem(struct entity* entity, enum item_id item_id);
void GenerateMoneyQuantity(struct item* item, int max_amount);
bool CheckTeamItemsFlags(int flags);
void AddHeldItemToBag(struct monster* monster);
int GetItemHolderTeamIndex(struct item* item);
bool IsNatureGifterRestrictedItem(enum item_id item_id);
void RemoveEmptyItemsInBagWrapper(void);
void GenerateItem(struct item* item, enum item_id item_id, uint16_t quantity,
                  enum gen_item_stickiness sticky_type);
void HandleRegularProjectileThrow(struct entity* user, struct item* item,
                                  struct position* start_pos, enum direction_id dir,
                                  struct projectile_throw_info* projectile_throw_info);
void HandleCurvedProjectileThrow(struct entity* user, struct item* item, struct position* start_pos,
                                 struct position* target_pos,
                                 struct projectile_throw_info* projectile_throw_info);
bool DoesProjectileHitTarget(struct entity* user, struct entity* target);
void DisplayFloorCard(int duration);
void HandleFloorCard(enum dungeon_id dungeon_id, uint8_t floor, int duration,
                     enum hidden_stairs_type hidden_stairs_type);
void FillMissionDestinationInfo(void);
undefined4 MissionExitPrompt(int string_id);
bool IsItemUnkMissionItem2(struct item* item);
bool CheckActiveChallengeRequest(void);
struct mission_destination_info* GetMissionDestination(void);
bool IsOutlawOrChallengeRequestFloor(void);
bool IsDestinationFloor(void);
bool IsCurrentMissionType(enum mission_type type);
bool IsCurrentMissionTypeExact(enum mission_type type, union mission_subtype subtype);
bool IsOutlawMonsterHouseFloor(void);
bool IsGoldenChamber(void);
bool IsLegendaryChallengeFloor(void);
bool IsJirachiChallengeFloor(void);
bool IsDestinationFloorWithMonster(void);
void LoadMissionMonsterSprites(void);
bool MissionTargetEnemyIsDefeated(void);
void SetMissionTargetEnemyDefeated(bool defeated);
bool IsDestinationFloorWithFixedRoom(void);
enum item_id GetItemToRetrieve(void);
enum item_id GetItemToDeliver(void);
enum item_id GetSpecialTargetItem(void);
bool IsDestinationFloorWithItem(void);
bool IsDestinationFloorWithHiddenOutlaw(void);
bool IsDestinationFloorWithFleeingOutlaw(void);
enum monster_id GetMissionTargetEnemy(void);
enum monster_id GetMissionEnemyMinionGroup(int i);
void SetTargetEnemyDefeatedMessage(bool value);
void SetHiddenOutlawDefeatedMessage(bool value);
bool GetHiddenOutlawDefeatedMessage(void);
void SetTargetMonsterNotFoundFlag(bool value);
bool GetTargetMonsterNotFoundFlag(void);
void ClearMissionDestinationInfo(struct mission_destination_info* mission_dest_info);
bool FloorHasMissionMonster(struct mission_destination_info* mission_dst);
struct mission* GetMissionIfActiveOnFloor(struct dungeon_floor_pair* pair, uint8_t mission_id);
void GenerateMissionEggMonster(struct mission* mission);
struct entity* GetFirstExperienceLockedTeamMember(void);
void TryCompleteMission(undefined param_1, undefined param_2);
void TreasureMemoComplete(void);
void TryFleeingOutlawEscapeFloor(struct entity* entity);
void TeleportFleeingOutlaw(void);
void InitAlertBoxInfo(void);
void FreeAlertBoxInfo(void);
void SetMessageLogGroupStartFlag(bool should_start_group);
struct preprocessor_args* GetMessageLogPreprocessorArgs(void);
void InitMessageLogPreprocessorArgs(void);
void SetMessageLogPreprocessorArgsFlagVal(uint8_t pos, uint32_t val);
void SetMessageLogPreprocessorArgsIdVal(uint8_t pos, uint32_t val);
void SetMessageLogPreprocessorArgsNumberVal(uint8_t pos, uint32_t val);
void SetMessageLogPreprocessorArgsString(uint8_t pos, char* string);
void SetMessageLogPreprocessorArgsStringToName(uint8_t pos, enum monster_id monster_id);
void SetMessageLogPreprocessorArgsSpeakerId(enum monster_id monster_id);
void SetMessageLogPreprocessorArgsSpeakerId0x30000(int16_t team_index);
void LogMessageByIdWithPopupAndAbility(struct entity* user, struct entity* target, int message_id,
                                       int idx, int16_t val);
void WaitUntilAlertBoxTextIsLoadedWrapper(void);
void LogMessageByIdWithPopupCheckUser(struct entity* user, int message_id);
void LogMessageWithPopupCheckUser(struct entity* user, const char* message);
void LogMessageByIdQuiet(struct entity* user, int message_id);
void LogMessageQuiet(struct entity* user, const char* message);
void LogMessageByIdWithPopupCheckUserTarget(struct entity* user, struct entity* target,
                                            int message_id);
void LogMessageWithPopupCheckUserTarget(struct entity* user, struct entity* target,
                                        const char* message);
void LogMessageByIdQuietCheckUserTarget(struct entity* user, struct entity* target, int message_id);
void LogMessageByIdWithPopupCheckUserUnknown(struct entity* user, undefined4* param_2,
                                             int message_id);
void LogMessageByIdWithPopup(struct entity* user, int message_id);
void LogMessageWithPopup(struct entity* user, const char* message);
int GetAlertBoxLoadingStatus(void);
void LogMessage(struct entity* user, const char* message, bool show_popup);
void LogMessageById(struct entity* user, int message_id, bool show_popup);
bool AlertBoxIsActive(void);
bool FullyCloseAlertBox(void);
bool AlertBoxIsScrolling(void);
void WaitUntilAlertBoxTextIsLoaded(undefined param_1);
void WaitUntilAlertBoxPauseIsOver(undefined param_1);
void InitPortraitDungeon(struct portrait_params* portrait, enum monster_id monster_id,
                         enum portrait_emotion emotion);
void OpenMessageLog(undefined4 param_1, undefined4 param_2);
bool RunDungeonMode(struct dungeon_init* dungeon_init_data, undefined4 param_2);
void StartFadeDungeon(struct dungeon_fade* fstruct, int delta_delta_brightness,
                      enum fade_status_dungeon fade_type);
void StartFadeDungeonWrapper(int fade_type, int delta_delta_brightness, enum screen screen);
void WaitUntilFadeIsFinished(enum screen screen);
void HandleFadesDungeon(enum screen screen);
void HandleFadesDungeonBothScreens();
bool DisplayFloorTip(void);
bool DisplayItemTip(enum item_id item_id);
bool DisplayDungeonTip(struct message_tip* message_tip, bool log);
void SetBothScreensWindowColorToDefault(void);
int GetPersonalityIndex(struct monster* monster);
void DisplayMessage(struct portrait_params* portrait, int message_id, bool wait_for_input);
void DisplayMessage2(struct portrait_params* portrait, int message_id, bool wait_for_input);
bool YesNoMenu(undefined param_1, int string_id, int default_option, undefined param_4);
void CloseMinimap(void);
void DisplayMessageInternal(int message_id, bool wait_for_input, struct portrait_params* portrait,
                            undefined4 param_4, struct preprocessor_args* preprocessor_args,
                            undefined4 param_6);
void PrintMissionCompleteString(int string_id, undefined4 param_2, undefined4 param_3,
                                undefined4 param_4, undefined1 param_5);
void InitDungeonDialogueInfo(void);
void OpenMenu(undefined param_1, undefined param_2, bool open_bag);
void StairsMenuAfterStep(struct entity* leader, bool leave_minimap_closed_after);
int DungeonModeSetupAndShowNameKeyboard(char* str_keyboard_result, char* buffer,
                                        undefined4 param_3);
int OthersMenuLoop(void);
undefined OthersMenu(void);

#endif
