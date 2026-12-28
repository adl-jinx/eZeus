# Balance settings

191 entries from [enumbers.cpp](../enumbers.cpp). Search by key or source file. Select a key to inspect its definition. Use links show the first direct reference per file found by text search. A dash means no direct reference was found.

See the [engine guide](ENGINE.md) for file precedence and testing. Regenerate with `python3 scripts/index-settings.py` after changing the loader.

| Key | Type | Default | Min | Max | Direct uses |
|---|---|---:|---:|---:|---|
| [`active_land_monster_invade_period_i`](../enumbers.cpp#L468) | int | 600000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L332) |
| [`active_land_monster_move_around_period_i`](../enumbers.cpp#L478) | int | 30000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L361) |
| [`active_monster_attack_period_i`](../enumbers.cpp#L463) | int | 12000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L304) |
| [`active_water_monster_invade_period_i`](../enumbers.cpp#L473) | int | 400000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L320) |
| [`active_water_monster_move_around_period_i`](../enumbers.cpp#L483) | int | 30000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L349) |
| [`aggressive_land_monster_invade_period_i`](../enumbers.cpp#L470) | int | 200000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L336) |
| [`aggressive_land_monster_move_around_period_i`](../enumbers.cpp#L480) | int | 50000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L365) |
| [`aggressive_monster_attack_period_i`](../enumbers.cpp#L465) | int | 8000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L308) |
| [`aggressive_water_monster_invade_period_i`](../enumbers.cpp#L475) | int | 100000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L324) |
| [`aggressive_water_monster_move_around_period_i`](../enumbers.cpp#L485) | int | 50000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L353) |
| [`ai_invasion_months_break_i`](../enumbers.cpp#L337) | int | 30 | 0 | 1000 | [eboardcity.cpp](../engine/eboardcity.cpp#L548) |
| [`animal_move_range_i`](../enumbers.cpp#L371) | int | 5 | 2 | 100 | [eanimalaction.cpp](../characters/actions/eanimalaction.cpp#L27), [eboardcity.cpp](../engine/eboardcity.cpp#L2344) |
| [`archer_attack_d`](../enumbers.cpp#L540) | double | 0.05 | 0.01 | 10 | [eamazon.cpp](../characters/eamazon.cpp#L17), [earcherbase.cpp](../characters/earcherbase.cpp#L10) |
| [`archer_hp_i`](../enumbers.cpp#L538) | int | 300 | 1 | 1000000 | [eamazon.cpp](../characters/eamazon.cpp#L18), [earcherbase.cpp](../characters/earcherbase.cpp#L11) |
| [`archer_range_i`](../enumbers.cpp#L539) | int | 4 | 1 | 20 | [eamazon.cpp](../characters/eamazon.cpp#L16), [earcherbase.cpp](../characters/earcherbase.cpp#L9) |
| [`armory_processing_period_i`](../enumbers.cpp#L358) | int | 40000 | 1 | 1000000 | [earmory.cpp](../buildings/earmory.cpp#L15) |
| [`army_strength_horseman_mult_d`](../enumbers.cpp#L339) | double | 1.5 | 0.1 | 100. | [eenlistedforces.cpp](../characters/eenlistedforces.cpp#L120) |
| [`army_travel_time_i`](../enumbers.cpp#L336) | int | 200 | 1 | 1000 | [eboardcity.cpp](../engine/eboardcity.cpp#L580), [earmyeventbase.cpp](../gameEvents/earmyeventbase.cpp#L42), [eworldmapwidget.cpp](../widgets/eworldmapwidget.cpp#L82), [eworldwidget.cpp](../widgets/eworldwidget.cpp#L50) |
| [`artisan_build_time_i`](../enumbers.cpp#L429) | int | 6000 | 1 | 1000000 | [ebuildaction.cpp](../characters/actions/ebuildaction.cpp#L22) |
| [`artisan_wait_time_i`](../enumbers.cpp#L428) | int | 2000 | 1 | 1000000 | [eartisansguild.h](../buildings/eartisansguild.h#L26) |
| [`attack_city_ares_max_killed_i`](../enumbers.cpp#L561) | int | 8 | 1 | 100 | [eattackcityaction.cpp](../characters/actions/eattackcityaction.cpp#L10) |
| [`attack_city_max_killed_i`](../enumbers.cpp#L560) | int | 4 | 1 | 100 | [eattackcityaction.cpp](../characters/actions/eattackcityaction.cpp#L12) |
| [`basic_vendor_max_resource_take_distance_i`](../enumbers.cpp#L563) | int | 60 | 5 | 1000 | [evendor.cpp](../buildings/evendor.cpp#L141) |
| [`boar_max_count_i`](../enumbers.cpp#L347) | int | 8 | 2 | 100 | [eboarspawner.cpp](../spawners/eboarspawner.cpp#L10) |
| [`boar_spawn_period_i`](../enumbers.cpp#L348) | int | 4000 | 1 | 100000 | [eboarspawner.cpp](../spawners/eboarspawner.cpp#L11) |
| [`bronze_collect_period_i`](../enumbers.cpp#L450) | int | 10000 | 1 | 1000000 | [ecollectaction.cpp](../characters/actions/ecollectaction.cpp#L63) |
| [`cattle_mature_period_i`](../enumbers.cpp#L377) | int | 25000 | 1 | 1000000 | [ecattle.cpp](../characters/ecattle.cpp#L90) |
| [`chariot_attack_d`](../enumbers.cpp#L547) | double | 0.6 | 0.01 | 10 | [echariotbase.cpp](../characters/echariotbase.cpp#L11) |
| [`chariot_building_time_i`](../enumbers.cpp#L436) | int | 20000 | 1 | 1000000 | [echariotfactory.cpp](../buildings/echariotfactory.cpp#L97) |
| [`chariot_hp_i`](../enumbers.cpp#L545) | int | 500 | 1 | 1000000 | [echariotbase.cpp](../characters/echariotbase.cpp#L13) |
| [`chariot_speed_d`](../enumbers.cpp#L546) | double | 1.5 | 1 | 3 | [echariotbase.cpp](../characters/echariotbase.cpp#L12) |
| [`collapse_risk_period_base_increment_d`](../enumbers.cpp#L395) | double | 10 | 1 | 1000 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2395) |
| [`collapse_risk_period_exponent_d`](../enumbers.cpp#L396) | double | 4 | 1 | 9 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2396) |
| [`collapse_risk_period_multiplier_d`](../enumbers.cpp#L394) | double | 10 | 1 | 100 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2394) |
| [`common_housing_tax_mult_d`](../enumbers.cpp#L332) | double | 1 | 0 | 10 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L101) |
| [`corral_kill_period_i`](../enumbers.cpp#L375) | int | 10000 | 1 | 1000000 | [ecorral.cpp](../buildings/ecorral.cpp#L132) |
| [`corral_processing_period_i`](../enumbers.cpp#L373) | int | 10000 | 1 | 1000000 | [ecorral.cpp](../buildings/ecorral.cpp#L159) |
| [`corral_replace_period_i`](../enumbers.cpp#L376) | int | 10000 | 1 | 1000000 | [ecorral.cpp](../buildings/ecorral.cpp#L138) |
| [`corral_take_period_i`](../enumbers.cpp#L374) | int | 10000 | 1 | 1000000 | [ecorral.cpp](../buildings/ecorral.cpp#L125) |
| [`day_length_i`](../enumbers.cpp#L329) | int | 350 | 1 | 10000 | [egameboard.cpp](../engine/egameboard.cpp#L2248) |
| [`deer_max_count_i`](../enumbers.cpp#L349) | int | 8 | 2 | 100 | [edeerspawner.cpp](../spawners/edeerspawner.cpp#L10) |
| [`deer_spawn_period_i`](../enumbers.cpp#L350) | int | 4000 | 1 | 100000 | [edeerspawner.cpp](../spawners/edeerspawner.cpp#L11) |
| [`defend_city_max_killed_i`](../enumbers.cpp#L557) | int | 6 | 1 | 100 | [edefendcityaction.cpp](../characters/actions/edefendcityaction.cpp#L13) |
| [`defend_city_talos_max_killed_i`](../enumbers.cpp#L558) | int | 16 | 1 | 100 | [edefendcityaction.cpp](../characters/actions/edefendcityaction.cpp#L11) |
| [`earthquake_progress_period_i`](../enumbers.cpp#L345) | int | 500 | 1 | 10000 | [egameboard.cpp](../engine/egameboard.cpp#L2286) |
| [`elite_housing_tax_mult_d`](../enumbers.cpp#L331) | double | 1 | 0 | 10 | [eelitehousing.cpp](../buildings/eelitehousing.cpp#L197) |
| [`farm_ripe_period_i`](../enumbers.cpp#L361) | int | 15000 | 1 | 1000000 | [efarmbase.cpp](../buildings/efarmbase.cpp#L61) |
| [`fire_collapse_period_i`](../enumbers.cpp#L388) | int | 50000 | 1 | 1000000 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2360) |
| [`fire_risk_period_base_increment_d`](../enumbers.cpp#L392) | double | 10 | 1 | 1000 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2381) |
| [`fire_risk_period_exponent_d`](../enumbers.cpp#L393) | double | 4 | 1 | 9 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2382) |
| [`fire_risk_period_multiplier_d`](../enumbers.cpp#L391) | double | 10 | 1 | 100 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2380) |
| [`fish_collect_period_i`](../enumbers.cpp#L453) | int | 10000 | 1 | 1000000 | [ecollectaction.cpp](../characters/actions/ecollectaction.cpp#L69) |
| [`fishery_boat_build_time_i`](../enumbers.cpp#L380) | int | 40000 | 1 | 1000000 | [efishery.cpp](../buildings/efishery.cpp#L32) |
| [`fishery_unpack_time_i`](../enumbers.cpp#L381) | int | 10000 | 1 | 1000000 | [efishery.cpp](../buildings/efishery.cpp#L39) |
| [`friendly_god_visit_period_i`](../enumbers.cpp#L487) | int | 450 | 1 | 10000 | [eboardcity.cpp](../engine/eboardcity.cpp#L2603) |
| [`goat_max_groom_i`](../enumbers.cpp#L370) | int | 10 | 1 | 1000 | [egoat.cpp](../characters/egoat.cpp#L8) |
| [`god_attack_aggressive_attack_period_i`](../enumbers.cpp#L496) | int | 8000 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L32) |
| [`god_attack_aphrodite_evict_period_i`](../enumbers.cpp#L504) | int | 3500 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L85) |
| [`god_attack_aphrodite_evict_range_i`](../enumbers.cpp#L505) | int | 10 | 1 | 20 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L86) |
| [`god_attack_apollo_plague_period_i`](../enumbers.cpp#L502) | int | 7500 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L72) |
| [`god_attack_apollo_plague_range_i`](../enumbers.cpp#L503) | int | 10 | 1 | 20 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L73) |
| [`god_attack_attack_period_i`](../enumbers.cpp#L494) | int | 12000 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L45) |
| [`god_attack_attack_range_i`](../enumbers.cpp#L495) | int | 10 | 1 | 20 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L48) |
| [`god_attack_curse_period_i`](../enumbers.cpp#L492) | int | 6000 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L23) |
| [`god_attack_curse_range_i`](../enumbers.cpp#L493) | int | 10 | 1 | 20 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L24) |
| [`god_attack_god_fight_range_i`](../enumbers.cpp#L501) | int | 10 | 1 | 20 | [eattackcityaction.cpp](../characters/actions/eattackcityaction.cpp#L21), [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L54) |
| [`god_attack_targeted_attack_period_i`](../enumbers.cpp#L499) | int | 4000 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L50) |
| [`god_attack_targeted_attack_range_i`](../enumbers.cpp#L500) | int | 10 | 1 | 20 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L51) |
| [`god_attack_targeted_curse_period_i`](../enumbers.cpp#L497) | int | 3000 | 1 | 1000000 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L52) |
| [`god_attack_targeted_curse_range_i`](../enumbers.cpp#L498) | int | 10 | 1 | 20 | [egodattackaction.cpp](../characters/actions/egodattackaction.cpp#L53) |
| [`god_help_attack_period_i`](../enumbers.cpp#L489) | int | 500000 | 1 | 1000000 | [esanctuary.cpp](../buildings/sanctuaries/esanctuary.cpp#L226) |
| [`god_help_attack_player_period_i`](../enumbers.cpp#L490) | int | 250000 | 1 | 1000000 | [esanctuary.cpp](../buildings/sanctuaries/esanctuary.cpp#L227) |
| [`god_help_period_i`](../enumbers.cpp#L488) | int | 250000 | 1 | 1000000 | [esanctuary.cpp](../buildings/sanctuaries/esanctuary.cpp#L218) |
| [`god_visit_bless_period_i`](../enumbers.cpp#L509) | int | 18000 | 1 | 1000000 | [egodvisitaction.cpp](../characters/actions/egodvisitaction.cpp#L12) |
| [`god_visit_bless_range_i`](../enumbers.cpp#L510) | int | 10 | 1 | 20 | [egodvisitaction.cpp](../characters/actions/egodvisitaction.cpp#L13) |
| [`god_visit_move_around_time_i`](../enumbers.cpp#L512) | int | 25000 | 1 | 1000000 | [egodvisitaction.cpp](../characters/actions/egodvisitaction.cpp#L38) |
| [`god_visit_patrol_distance_i`](../enumbers.cpp#L511) | int | 100 | 10 | 1000 | [egodvisitaction.cpp](../characters/actions/egodvisitaction.cpp#L37) |
| [`god_visit_soldier_attack_period_i`](../enumbers.cpp#L507) | int | 2500 | 1 | 1000000 | [egodvisitaction.cpp](../characters/actions/egodvisitaction.cpp#L10) |
| [`god_visit_soldier_attack_range_i`](../enumbers.cpp#L508) | int | 10 | 1 | 20 | [egodvisitaction.cpp](../characters/actions/egodvisitaction.cpp#L11) |
| [`god_worshipped_bless_period_i`](../enumbers.cpp#L516) | int | 6000 | 1 | 1000000 | [egodworshippedaction.cpp](../characters/actions/egodworshippedaction.cpp#L13) |
| [`god_worshipped_bless_range_i`](../enumbers.cpp#L517) | int | 10 | 1 | 20 | [egodworshippedaction.cpp](../characters/actions/egodworshippedaction.cpp#L14) |
| [`god_worshipped_soldier_attack_period_i`](../enumbers.cpp#L514) | int | 2500 | 1 | 1000000 | [egodworshippedaction.cpp](../characters/actions/egodworshippedaction.cpp#L18) |
| [`god_worshipped_soldier_attack_range_i`](../enumbers.cpp#L515) | int | 10 | 1 | 20 | [egodworshippedaction.cpp](../characters/actions/egodworshippedaction.cpp#L19) |
| [`grower_max_distance_i`](../enumbers.cpp#L456) | int | 40 | 5 | 1000 | [egroweraction.cpp](../characters/actions/egroweraction.cpp#L201) |
| [`grower_max_groom_i`](../enumbers.cpp#L457) | int | 5 | 1 | 1000 | [egroweraction.cpp](../characters/actions/egroweraction.cpp#L137) |
| [`grower_spawn_wait_time_i`](../enumbers.cpp#L459) | int | 5000 | 1 | 1000000 | [egrowerslodge.cpp](../buildings/egrowerslodge.cpp#L126), [egroweraction.cpp](../characters/actions/egroweraction.cpp#L259) |
| [`grower_work_time_i`](../enumbers.cpp#L458) | int | 2000 | 1 | 1000000 | [egroweraction.cpp](../characters/actions/egroweraction.cpp#L249) |
| [`heros_hall_arrival_period_i`](../enumbers.cpp#L418) | int | 15000 | 1 | 1000000 | [eheroshall.cpp](../buildings/eheroshall.cpp#L393) |
| [`heros_hall_spawn_period_i`](../enumbers.cpp#L419) | int | 5000 | 1 | 1000000 | [eheroshall.cpp](../buildings/eheroshall.cpp#L424) |
| [`hoplite_attack_d`](../enumbers.cpp#L543) | double | 0.5 | 0.01 | 10 | [eamazon.cpp](../characters/eamazon.cpp#L23), [eareswarrior.cpp](../characters/eareswarrior.cpp#L10), [ehoplitebase.cpp](../characters/ehoplitebase.cpp#L9) |
| [`hoplite_hp_i`](../enumbers.cpp#L542) | int | 500 | 1 | 1000000 | [eamazon.cpp](../characters/eamazon.cpp#L24), [eareswarrior.cpp](../characters/eareswarrior.cpp#L11), [ehoplitebase.cpp](../characters/ehoplitebase.cpp#L10) |
| [`horse_ranch_horse_spawn_period_i`](../enumbers.cpp#L422) | int | 40000 | 1 | 1000000 | [ehorseranch.cpp](../buildings/ehorseranch.cpp#L70) |
| [`horse_ranch_wheat_use_period_i`](../enumbers.cpp#L421) | int | 1000 | 1 | 1000000 | [ehorseranch.cpp](../buildings/ehorseranch.cpp#L65) |
| [`horse_vendor_max_resource_take_distance_i`](../enumbers.cpp#L564) | int | 200 | 5 | 1000 | [evendor.cpp](../buildings/evendor.cpp#L145) |
| [`horseman_attack_d`](../enumbers.cpp#L551) | double | 0.6 | 0.01 | 10 | [ehorsemanbase.cpp](../characters/ehorsemanbase.cpp#L9) |
| [`horseman_hp_i`](../enumbers.cpp#L549) | int | 500 | 1 | 1000000 | [ehorsemanbase.cpp](../characters/ehorsemanbase.cpp#L11) |
| [`horseman_speed_d`](../enumbers.cpp#L550) | double | 1.5 | 1 | 3 | [ehorsemanbase.cpp](../characters/ehorsemanbase.cpp#L10) |
| [`house_culture_decrement_period_i`](../enumbers.cpp#L398) | int | 20000 | 1 | 1000000 | [eheroshall.cpp](../buildings/eheroshall.cpp#L880), [ehousebase.cpp](../buildings/ehousebase.cpp#L33) |
| [`house_disgruntled_remove_period_i`](../enumbers.cpp#L407) | int | 500000 | 1 | 1000000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L201) |
| [`house_disgruntled_risk_period_base_increment_d`](../enumbers.cpp#L409) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L208) |
| [`house_disgruntled_risk_period_exponent_d`](../enumbers.cpp#L410) | double | 3 | 1 | 9 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L209) |
| [`house_disgruntled_risk_period_multiplier_d`](../enumbers.cpp#L408) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L207) |
| [`house_disgruntled_spawn_period_i`](../enumbers.cpp#L415) | int | 10000 | 1 | 1000000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L257) |
| [`house_heal_plague_period_base_multiplier_d`](../enumbers.cpp#L402) | double | 1000 | 1 | 100000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L162) |
| [`house_heal_plague_period_exponent_d`](../enumbers.cpp#L403) | double | 4 | 1 | 9 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L163) |
| [`house_heal_plague_period_multiplier_d`](../enumbers.cpp#L401) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L161) |
| [`house_hygiene_decrement_period_i`](../enumbers.cpp#L400) | int | 25000 | 1 | 1000000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L150) |
| [`house_leave_risk_period_base_increment_d`](../enumbers.cpp#L412) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L227) |
| [`house_leave_risk_period_exponent_d`](../enumbers.cpp#L413) | double | 3 | 1 | 9 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L228) |
| [`house_leave_risk_period_multiplier_d`](../enumbers.cpp#L411) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L226) |
| [`house_plague_risk_period_base_increment_d`](../enumbers.cpp#L405) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L174) |
| [`house_plague_risk_period_exponent_d`](../enumbers.cpp#L406) | double | 4 | 1 | 9 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L175) |
| [`house_plague_risk_period_multiplier_d`](../enumbers.cpp#L404) | double | 10 | 1 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L173) |
| [`house_satisfaction_update_period_i`](../enumbers.cpp#L414) | int | 7500 | 1 | 1000000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L249) |
| [`house_sick_spawn_period_i`](../enumbers.cpp#L416) | int | 10000 | 1 | 1000000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L265) |
| [`house_water_decrement_period_i`](../enumbers.cpp#L399) | int | 7500 | 1 | 1000000 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L145) |
| [`hunting_lodge_wait_period_i`](../enumbers.cpp#L383) | int | 5000 | 1 | 1000000 | [ehuntinglodge.cpp](../buildings/ehuntinglodge.cpp#L52) |
| [`invasion_appear_at_places_b`](../enumbers.cpp#L338) | int | 0 | 0 | 1 | [einvasionhandler.cpp](../einvasionhandler.cpp#L179) |
| [`maintenance_decrement_period_i`](../enumbers.cpp#L390) | int | 2000 | 1 | 1000000 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2371) |
| [`marble_collect_period_i`](../enumbers.cpp#L449) | int | 10000 | 1 | 1000000 | [ecollectaction.cpp](../characters/actions/ecollectaction.cpp#L61) |
| [`mint_drachmas_per_silver_i`](../enumbers.cpp#L385) | int | 50 | 0 | 1000 | [eresourcecollectbuilding.cpp](../buildings/eresourcecollectbuilding.cpp#L140) |
| [`monster_attack_range_i`](../enumbers.cpp#L461) | int | 10 | 1 | 20 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L25) |
| [`olive_press_processing_period_i`](../enumbers.cpp#L356) | int | 20000 | 1 | 1000000 | [eolivepress.cpp](../buildings/eolivepress.cpp#L15) |
| [`olive_tree_ripe_period_i`](../enumbers.cpp#L438) | int | 40000 | 1 | 1000000 | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L24) |
| [`orange_tree_ripe_period_i`](../enumbers.cpp#L440) | int | 40000 | 1 | 1000000 | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L28) |
| [`passive_land_monster_invade_period_i`](../enumbers.cpp#L467) | int | 1000000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L330) |
| [`passive_land_monster_move_around_period_i`](../enumbers.cpp#L477) | int | 20000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L359) |
| [`passive_monster_attack_period_i`](../enumbers.cpp#L462) | int | 14000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L302) |
| [`passive_water_monster_invade_period_i`](../enumbers.cpp#L472) | int | 800000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L318) |
| [`passive_water_monster_move_around_period_i`](../enumbers.cpp#L482) | int | 20000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L347) |
| [`patroler_max_distance_i`](../enumbers.cpp#L424) | int | 40 | 5 | 1000 | [epatrolbuildingbase.h](../buildings/epatrolbuildingbase.h#L89), [eguidedmovepathtask.cpp](../engine/eguidedmovepathtask.cpp#L35) |
| [`patroler_source_spawn_period_i`](../enumbers.cpp#L426) | int | 10000 | 1 | 1000000 | [epatrolsourcebuilding.h](../buildings/epatrolsourcebuilding.h#L40) |
| [`patroler_wait_time_i`](../enumbers.cpp#L425) | int | 5000 | 1 | 1000000 | [epatrolbuildingbase.h](../buildings/epatrolbuildingbase.h#L91) |
| [`processing_building_max_resource_take_distance_i`](../enumbers.cpp#L567) | int | 60 | 5 | 1000 | [eprocessingbuilding.cpp](../buildings/eprocessingbuilding.cpp#L61) |
| [`rabble_attack_d`](../enumbers.cpp#L532) | double | 0.05 | 0.01 | 10 | [erockthrowerbase.cpp](../characters/erockthrowerbase.cpp#L9) |
| [`rabble_divisor_i`](../enumbers.cpp#L341) | int | 6 | 1 | 100 | [eboardcity.cpp](../engine/eboardcity.cpp#L1596) |
| [`rabble_hp_i`](../enumbers.cpp#L530) | int | 300 | 1 | 1000000 | [erockthrowerbase.cpp](../characters/erockthrowerbase.cpp#L10) |
| [`rabble_range_i`](../enumbers.cpp#L531) | int | 4 | 1 | 20 | [erockthrowerbase.cpp](../characters/erockthrowerbase.cpp#L8) |
| [`reinforcements_travel_time_i`](../enumbers.cpp#L335) | int | 50 | 1 | 1000 | [eboardcity.cpp](../engine/eboardcity.cpp#L2503), [egameboard.cpp](../engine/egameboard.cpp#L370), [ereinforcementsevent.cpp](../gameEvents/ereinforcementsevent.cpp#L30), [eworldmapwidget.cpp](../widgets/eworldmapwidget.cpp#L81), [eworldwidget.cpp](../widgets/eworldwidget.cpp#L80) |
| [`resource_building_max_resource_give_distance_i`](../enumbers.cpp#L566) | int | 60 | 5 | 1000 | [eresourcebuildingbase.cpp](../buildings/eresourcebuildingbase.cpp#L30) |
| [`ruins_fire_end_period_i`](../enumbers.cpp#L389) | int | 10000 | 1 | 1000000 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2367) |
| [`sculpture_studio_processing_period_i`](../enumbers.cpp#L359) | int | 100000 | 1 | 1000000 | [esculpturestudio.cpp](../buildings/esculpturestudio.cpp#L15) |
| [`sheep_max_groom_i`](../enumbers.cpp#L369) | int | 15 | 1 | 1000 | [esheep.cpp](../characters/esheep.cpp#L8) |
| [`shepherd_goatherd_collect_time_i`](../enumbers.cpp#L366) | int | 2000 | 1 | 10000 | [eshepherdaction.cpp](../characters/actions/eshepherdaction.cpp#L186) |
| [`shepherd_goatherd_groom_time_i`](../enumbers.cpp#L365) | int | 1000 | 1 | 10000 | [eshepherdaction.cpp](../characters/actions/eshepherdaction.cpp#L203) |
| [`shepherd_goatherd_max_distance_i`](../enumbers.cpp#L363) | int | 40 | 1 | 1000 | [eshepherdaction.cpp](../characters/actions/eshepherdaction.cpp#L166) |
| [`shepherd_goatherd_max_groom_i`](../enumbers.cpp#L364) | int | 20 | 1 | 1000 | [eshepherdaction.cpp](../characters/actions/eshepherdaction.cpp#L110) |
| [`shepherd_goatherd_wait_time_i`](../enumbers.cpp#L367) | int | 2000 | 1 | 100000 | [eshepherbuildingbase.cpp](../buildings/eshepherbuildingbase.cpp#L54), [eshepherdaction.cpp](../characters/actions/eshepherdaction.cpp#L218) |
| [`silver_collect_period_i`](../enumbers.cpp#L451) | int | 10000 | 1 | 1000000 | [ecollectaction.cpp](../characters/actions/ecollectaction.cpp#L65) |
| [`soldier_being_attacked_call_range_i`](../enumbers.cpp#L519) | int | 2 | 0 | 100 | [efightingaction.cpp](../characters/actions/efightingaction.cpp#L109) |
| [`soldiers_per_ares_artemis_banner_i`](../enumbers.cpp#L343) | int | 8 | 2 | 100 | [eartemissanctuary.cpp](../buildings/sanctuaries/eartemissanctuary.cpp#L52) |
| [`soldiers_per_banner_i`](../enumbers.cpp#L342) | int | 8 | 2 | 100 | [eenlistedforces.cpp](../characters/eenlistedforces.cpp#L141), [eboardcity.cpp](../engine/eboardcity.cpp#L1702), [ereinforcementsevent.cpp](../gameEvents/ereinforcementsevent.cpp#L48), [erequestaidevent.cpp](../gameEvents/erequestaidevent.cpp#L78) |
| [`spearthrower_attack_d`](../enumbers.cpp#L536) | double | 0.05 | 0.01 | 10 | [espearthrowerbase.cpp](../characters/espearthrowerbase.cpp#L10) |
| [`spearthrower_hp_i`](../enumbers.cpp#L534) | int | 300 | 1 | 1000000 | [espearthrowerbase.cpp](../characters/espearthrowerbase.cpp#L11) |
| [`spearthrower_range_i`](../enumbers.cpp#L535) | int | 4 | 1 | 20 | [espearthrowerbase.cpp](../characters/espearthrowerbase.cpp#L9) |
| [`spread_fire_period_i`](../enumbers.cpp#L387) | int | 50000 | 1 | 1000000 | [ebuilding.cpp](../buildings/ebuilding.cpp#L2357) |
| [`tower_attack_d`](../enumbers.cpp#L523) | double | 0.5 | 0.1 | 10. | [etower.cpp](../buildings/etower.cpp#L93) |
| [`tower_hp_i`](../enumbers.cpp#L521) | int | 5000 | 1 | 1000000 | [etower.cpp](../buildings/etower.cpp#L16) |
| [`tower_range_i`](../enumbers.cpp#L522) | int | 8 | 2 | 100 | [etower.cpp](../buildings/etower.cpp#L92) |
| [`tower_spawn_period_i`](../enumbers.cpp#L431) | int | 5000 | 1 | 1000000 | [etower.cpp](../buildings/etower.cpp#L84) |
| [`trader_spawn_period_i`](../enumbers.cpp#L433) | int | 30000 | 1 | 1000000 | [etradepost.cpp](../buildings/etradepost.cpp#L107) |
| [`tree_vine_blessed_fully_ripe_period_multiplier_d`](../enumbers.cpp#L444) | double | 3. | 1 | 9 | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L108) |
| [`tree_vine_blessed_ripe_period_multiplier_d`](../enumbers.cpp#L445) | double | 0.333 | 0.1 | 1. | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L110) |
| [`tree_vine_cursed_fully_ripe_period_multiplier_d`](../enumbers.cpp#L446) | double | 0.333 | 0.1 | 1. | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L114) |
| [`tree_vine_cursed_ripe_period_multiplier_d`](../enumbers.cpp#L447) | double | 3. | 1 | 9 | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L116) |
| [`tree_vine_fully_ripe_period_multiplier_d`](../enumbers.cpp#L442) | double | 2. | 1 | 9 | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L104) |
| [`trireme_wharf_build_stages_i`](../enumbers.cpp#L570) | int | 3 | 1 | 10 | [etriremewharf.cpp](../buildings/etriremewharf.cpp#L140) |
| [`trireme_wharf_build_time_i`](../enumbers.cpp#L569) | int | 100000 | 1 | 1000000 | [etriremewharf.cpp](../buildings/etriremewharf.cpp#L135) |
| [`trireme_wharf_max_resource_take_distance_i`](../enumbers.cpp#L568) | int | 60 | 5 | 1000 | [etriremewharf.cpp](../buildings/etriremewharf.cpp#L131) |
| [`two_way_trade_max_i`](../enumbers.cpp#L434) | int | 4 | 0 | 100 | [etradepost.cpp](../buildings/etradepost.cpp#L191), [etradepostinfowidget.cpp](../widgets/infowidgets/etradepostinfowidget.cpp#L288) |
| [`urchin_collect_period_i`](../enumbers.cpp#L454) | int | 10000 | 1 | 1000000 | [ecollectaction.cpp](../characters/actions/ecollectaction.cpp#L71) |
| [`urchin_quay_unpack_time_i`](../enumbers.cpp#L379) | int | 10000 | 1 | 1000000 | [eurchinquay.cpp](../buildings/eurchinquay.cpp#L31) |
| [`very_active_land_monster_invade_period_i`](../enumbers.cpp#L469) | int | 400000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L334) |
| [`very_active_land_monster_move_around_period_i`](../enumbers.cpp#L479) | int | 40000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L363) |
| [`very_active_monster_attack_period_i`](../enumbers.cpp#L464) | int | 10000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L306) |
| [`very_active_water_monster_invade_period_i`](../enumbers.cpp#L474) | int | 200000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L322) |
| [`very_active_water_monster_move_around_period_i`](../enumbers.cpp#L484) | int | 40000 | 1 | 1000000 | [emonsteraction.cpp](../characters/actions/emonsteraction.cpp#L351) |
| [`vine_ripe_period_i`](../enumbers.cpp#L439) | int | 40000 | 1 | 1000000 | [eresourcebuilding.cpp](../buildings/eresourcebuilding.cpp#L26) |
| [`wage_mult_d`](../enumbers.cpp#L333) | double | 1 | 0 | 10 | [eemploymentdata.cpp](../engine/boardData/eemploymentdata.cpp#L40) |
| [`wall_archer_attack_d`](../enumbers.cpp#L528) | double | 0.5 | 0.1 | 10. | [earcher.cpp](../characters/earcher.cpp#L9) |
| [`wall_archer_range_i`](../enumbers.cpp#L527) | int | 8 | 2 | 200 | [earcheraction.cpp](../characters/actions/earcheraction.cpp#L26) |
| [`wall_hp_i`](../enumbers.cpp#L525) | int | 2000 | 1 | 1000000 | [ewall.cpp](../buildings/ewall.cpp#L12) |
| [`watchman_attack_d`](../enumbers.cpp#L554) | double | 0.5 | 0.01 | 10 | [ewatchman.cpp](../characters/ewatchman.cpp#L11) |
| [`watchman_hp_i`](../enumbers.cpp#L553) | int | 200 | 1 | 1000000 | [ewatchman.cpp](../characters/ewatchman.cpp#L12) |
| [`watchman_satisfaction_provide_i`](../enumbers.cpp#L555) | int | 25 | 0 | 100 | [esmallhouse.cpp](../buildings/esmallhouse.cpp#L112) |
| [`winery_processing_period_i`](../enumbers.cpp#L357) | int | 20000 | 1 | 1000000 | [ewinery.cpp](../buildings/ewinery.cpp#L14) |
| [`wolf_hunt_distance_i`](../enumbers.cpp#L354) | int | 60 | 1 | 1000 | [ewolfaction.cpp](../characters/actions/ewolfaction.cpp#L96) |
| [`wolf_hunt_wait_i`](../enumbers.cpp#L353) | int | 20 | 1 | 1000 | [ewolfaction.cpp](../characters/actions/ewolfaction.cpp#L48) |
| [`wolf_max_count_i`](../enumbers.cpp#L351) | int | 8 | 2 | 100 | [ewolfspawner.cpp](../spawners/ewolfspawner.cpp#L10) |
| [`wolf_spawn_period_i`](../enumbers.cpp#L352) | int | 4000 | 1 | 100000 | [ewolfspawner.cpp](../spawners/ewolfspawner.cpp#L11) |
| [`wood_collect_period_i`](../enumbers.cpp#L452) | int | 10000 | 1 | 1000000 | [ecollectaction.cpp](../characters/actions/ecollectaction.cpp#L67) |
