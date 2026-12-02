#ifndef SP_IDS_H
#define SP_IDS_H

/* Verified per-character special/super/taunt/guard-cancel IDs (PLW.sp_id, +0x200).
 * Only IDs confirmed by cmd_*_ck / com_*_ck or plNN_sp_tbl / framedata_names.json are listed;
 * unverified internal sub-state IDs are intentionally omitted and left as literals.
 */

/* pl00: RYU (Ryu) */
enum SpId_RYU {
    SP_RYU_SHOURYUKEN = 0, /* cmd_syoryu_ck; Shouryuken */
    SP_RYU_HADOUKEN = 1, /* cmd_hadou_ck; Hadouken */
    SP_RYU_TATSUMAKI = 2, /* cmd_senpu_ck; Tatsumaki Senpukyaku */
    SP_RYU_TATSUMAKI_AIR = 3, /* cmd_senpu_ck; Tatsumaki Senpukyaku */
    SP_RYU_SHINKU_HADOUKEN = 4, /* cmd_sp_hadou_ck; Shinku Hadouken */
    SP_RYU_SHINKU_TATSUMAKI_SENPUKYAKU = 5, /* cmd_sp_senpu_ck; Shinku Tatsumaki Senpukyaku */
    SP_RYU_PROVOKE = 6, /* cmd_provoke_ck */
    SP_RYU_GC = 7, /* cmd_gc00_ck */
    SP_RYU_SHAKUNETSU_HADOUKEN = 9, /* cmd_fire_hadou_ck; Shakunetsu Hadouken */
    SP_RYU_SHIN_SHOURYUKEN = 10 /* cmd_sp_syoryu_ck; Shin Shouryuken */
};

/* pl01: KEN (Ken) */
enum SpId_KEN {
    SP_KEN_SHOURYUKEN = 0, /* cmd_syoryu_ck; Shouryuken */
    SP_KEN_HADOUKEN = 1, /* cmd_hadou_ck; Hadouken */
    SP_KEN_TATSUMAKI = 2, /* cmd_senpu_ck; Tatsumaki Senpukyaku */
    SP_KEN_TATSUMAKI_AIR = 3, /* cmd_senpu_ck; Tatsumaki Senpukyaku */
    SP_KEN_SHINRYUKEN = 4, /* cmd_sinryu_ck; Shinryuken */
    SP_KEN_SHOURYU_REPPA = 5, /* cmd_reppa_ck; Shouryu Reppa */
    SP_KEN_ZENPOU_TENSHIN = 6, /* cmd_zenten_ck; Zenpou Tenshin */
    SP_KEN_PROVOKE = 7, /* cmd_provoke_ck */
    SP_KEN_SHIPPU_JINRAIKYAKU = 9, /* cmd_sippu_ck; Shippu Jinraikyaku */
    SP_KEN_RYUSENKYAKU = 10, /* cmd_abise_ck; Ryusenkyaku */
    SP_KEN_NATAOTOSHI_KICK = 11, /* cmd_soto_ck; Nataotoshi Kick / Kamabarai Kick / Oosotomawashi Kick */
    SP_KEN_GC = 14 /* cmd_gc01_ck */
};

/* pl02: CHU (Chun-Li) */
enum SpId_CHU {
    SP_CHU_SPINNING_BIRD_KICK = 0, /* cmd_spin_k_ck; Spinning Bird Kick */
    SP_CHU_PROVOKE = 1, /* cmd_provoke_ck */
    SP_CHU_KIKOUKEN = 2, /* cmd_kikou_ck; Kikouken */
    SP_CHU_HOUYOKUSEN = 3, /* cmd_houyoku_ck; Houyokusen */
    SP_CHU_HYAKURETSUKYAKU = 4, /* cmd_hyaku_ck; Hyakuretsukyaku */
    SP_CHU_KIKOUSHOU = 5, /* cmd_kikous_ck; Kikoushou */
    SP_CHU_GC = 6 /* cmd_gc02_ck */
};

/* pl03: GUI (Guile) */
enum SpId_GUI {
    SP_GUI_SOMERSAULT_KICK = 0, /* cmd_ssk_ck; Somersault Kick */
    SP_GUI_SONIC_BOOM = 1, /* cmd_snc_ck; Sonic Boom */
    SP_GUI_SOMERSAULT_STRIKE = 2, /* cmd_sss_ck; Somersault Strike */
    SP_GUI_TOTAL_WIPEOUT = 3, /* cmd_cfb_ck; Total Wipeout */
    SP_GUI_PROVOKE = 4, /* cmd_prv_ck */
    SP_GUI_SONIC_HURRICANE = 5, /* cmd_sp_sonic_ck; Sonic Hurricane */
    SP_GUI_GC = 6 /* cmd_gc03_ck */
};

/* pl04: ZAN (Zangief) */
enum SpId_ZAN {
    SP_ZAN_PROVOKE = 0, /* cmd_provoke_ck */
    SP_ZAN_SCREW_PILE_DRIVER = 1, /* cmd_screw_ck; Screw Pile Driver */
    SP_ZAN_VANISHING_FLAT = 2, /* cmd_flat_ck; Vanishing Flat */
    SP_ZAN_DOUBLE_LARIAT = 3, /* cmd_rally_ck; Double Lariat */
    SP_ZAN_QUICK_DOUBLE_LARIAT = 4, /* cmd_qrally_ck; Quick Double Lariat */
    SP_ZAN_FINAL_ATOMIC_BUSTER = 5, /* cmd_f_atmic_ck; Final Atomic Buster */
    SP_ZAN_ATOMIC_SUPLEX = 7, /* cmd_atmic_ck; Atomic Suplex / Flying Power Bomb */
    SP_ZAN_AERIAL_RUSSIAN_SLAM = 8, /* cmd_aerial_ck; Aerial Russian Slam */
    SP_ZAN_GC = 9 /* cmd_gc04_ck */
};

/* pl05: DHA (Dhalsim) */
enum SpId_DHA {
    SP_DHA_YOGA_FIRE = 0, /* cmd_fire_ck; Yoga Fire */
    SP_DHA_YOGA_FLAME = 1, /* cmd_flame_ck; Yoga Flame */
    SP_DHA_YOGA_BLAST = 2, /* cmd_blast_ck; Yoga Blast */
    SP_DHA_YOGA_TELEPORT = 3, /* cmd_terepo_ck; Yoga Teleport */
    SP_DHA_PROVOKE = 4, /* cmd_provoke_ck */
    SP_DHA_PROVOKE_2 = 5, /* cmd_provoke_ck */
    SP_DHA_YOGA_TELEPORT_GROUND = 7, /* cmd_terepo0_ck; Yoga Teleport */
    SP_DHA_YOGA_STREAM = 8, /* cmd_ground_ck; Yoga Stream */
    SP_DHA_YOGA_TEMPEST = 9, /* cmd_tenpest_ck; Yoga Tempest */
    SP_DHA_YOGA_VOLCANO = 10, /* cmd_volkeino_ck; Yoga Volcano */
    SP_DHA_GC = 13 /* cmd_gc05_ck */
};

/* pl06: HON (E. Honda) */
enum SpId_HON {
    SP_HON_SUPER_ZUTSUKI = 0, /* cmd_f_zutuki_ck; Super Zutsuki */
    SP_HON_SUPER_HYAKKAN_OTOSHI = 1, /* cmd_s_hyaku_ck; Super Hyakkan Otoshi */
    SP_HON_PROVOKE = 2, /* cmd_cyouhatu_ck */
    SP_HON_HYAKURETSU_HARITE = 3, /* cmd_s_harite_ck; Hyakuretsu Harite */
    SP_HON_ONIMUSOU = 4, /* cmd_o_musou_ck; Onimusou */
    SP_HON_OOICHOU_NAGE = 5, /* cmd_o_icyou_ck; Ooichou Nage */
    SP_HON_OROCHI_KUDAKI = 6, /* cmd_f_icyou_ck; Orochi Kudaki */
    SP_HON_GC = 7 /* cmd_gc06_ck */
};

/* pl07: BLA (Blanka) */
enum SpId_BLA {
    SP_BLA_ROLLING_ATTACK = 0, /* cmd_roll_ck; Rolling Attack */
    SP_BLA_BACK_STEP_ROLLING = 1, /* cmd_bsroll_ck; Back Step Rolling */
    SP_BLA_PROVOKE = 2, /* cmd_proboke_ck */
    SP_BLA_VERTICAL_ROLLING = 3, /* cmd_vroll_ck; Vertical Rolling */
    SP_BLA_GROUND_SHAVE_ROLLING = 4, /* cmd_grdshape_ck; Ground Shave Rolling */
    SP_BLA_ELECTRIC_THUNDER = 5, /* cmd_elcsnd_ck; Electric Thunder */
    SP_BLA_DIRECT_LIGHTNING = 6, /* cmd_rollsdr_ck; Direct Lightning */
    SP_BLA_SHOUT_OF_EARTH = 7, /* cmd_sh_of_a_ck; Shout of Earth */
    SP_BLA_SURPRISE_FORWARD = 8, /* cmd_spr_fb_ck; Surprise Forward */
    SP_BLA_SURPRISE_BACK = 9, /* cmd_spr_fb_ck; Surprise Back */
    SP_BLA_GC = 10 /* cmd_gc07_ck */
};

/* pl08: BAL (Vega (claw)) */
enum SpId_BAL {
    SP_BAL_PROVOKE = 0, /* cmd_provoke_ck */
    SP_BAL_ROLLING_CRYSTAL_FLASH = 1, /* cmd_rolling_ck; Rolling Crystal Flash */
    SP_BAL_FLYING_BARCELONA = 2, /* cmd_barcelona_ck; Flying Balcerona Attack / Izuna Drop */
    SP_BAL_SKY_HIGH_CLAW = 4, /* cmd_skyhi_ck; Sky High Claw */
    SP_BAL_SCARLET_TERROR = 5, /* cmd_scarlet_ck; Scarlet Terror */
    SP_BAL_ROLLING_IZUNA = 6, /* cmd_r_izuna_ck; Flying Balcerona Special / Rolling Izuna Drop */
    SP_BAL_SCARLET_MIRAGE = 8, /* cmd_s_scarlet_ck; Scarlet Mirage */
    SP_BAL_RED_IMPACT = 9, /* cmd_lv3red_ck; Red Impact */
    SP_BAL_BACK_SLASH = 11, /* cmd_bakuten_ck; Back Slash */
    SP_BAL_SHORT_BACK_SLASH = 12, /* cmd_bakuchu_ck; Short Back Slash */
    SP_BAL_GC = 14 /* cmd_gc08_ck */
};

/* pl09: SAG (Sagat) */
enum SpId_SAG {
    SP_SAG_TIGER_UPPERCUT = 0, /* cmd_upper_ck; Tiger Uppercut */
    SP_SAG_TIGER_SHOT = 1, /* cmd_shot_ck; Tiger Shot */
    SP_SAG_GROUND_TIGER_SHOT = 2, /* cmd_gshot_ck; Ground Tiger Shot */
    SP_SAG_TIGER_CRUSH = 3, /* cmd_knee_ck; Tiger Crush */
    SP_SAG_PROVOKE = 4, /* cmd_provoke_ck */
    SP_SAG_TIGER_DESTROYER = 5, /* cmd_geno_ck; Tiger Destroyer */
    SP_SAG_TIGER_RAID = 6, /* cmd_raid_ck; Tiger Raid */
    SP_SAG_TIGER_CANNON = 7, /* cmd_canon_ck; Tiger Cannon */
    SP_SAG_GROUND_TIGER_CANNON = 8, /* cmd_gcanon_ck; Ground Tiger Cannon */
    SP_SAG_GC = 9 /* cmd_gc09_ck */
};

/* pl0a: VEG (M. Bison (dictator)) */
enum SpId_VEG {
    SP_VEG_DOUBLE_KNEE_PRESS = 0, /* cmd_wnee_ck; Double Knee Press */
    SP_VEG_BISON_WARP_LL = 1, /* cmd_warp_LL_ck; Bison Warp */
    SP_VEG_PROVOKE = 2, /* cmd_provoke_ck */
    SP_VEG_BISON_WARP_CL = 3, /* cmd_warp_CL_ck; Bison Warp */
    SP_VEG_BISON_WARP_CR = 4, /* cmd_warp_CR_ck; Bison Warp */
    SP_VEG_PSYCHO_CRUSHER = 5, /* cmd_crush_ck; Psycho Crusher */
    SP_VEG_KNEE_PRESS_NIGHTMARE = 6, /* cmd_night_ck; Knee Press Nightmare */
    SP_VEG_DEVIL_REVERSE = 7, /* cmd_devil_ck; Devil Reverse */
    SP_VEG_HEAD_PRESS = 8, /* cmd_press_ck; Head Press */
    SP_VEG_PSYCHO_VANISH = 9, /* cmd_psy_hand_ck; Psycho Vanish */
    SP_VEG_GC = 12, /* cmd_gc0a_ck */
    SP_VEG_BISON_WARP_RR = 13, /* cmd_warp_RR_ck; Bison Warp */
    SP_VEG_MEGA_PSYCHO_CRUSHER = 14 /* cmd_psyco_ck; Mega Psycho Crusher */
};

/* pl0b: SAK (Sakura) */
enum SpId_SAK {
    SP_SAK_SHOUOUKEN = 1, /* cmd_syouryu_ck; Shououken */
    SP_SAK_SHUNPU_RENKYAKU = 2, /* cmd_senpu_ck; Shunpu Renkyaku */
    SP_SAK_PROVOKE = 3, /* cmd_provoke_ck */
    SP_SAK_SHUNPUKYAKU = 4, /* cmd_jsenpu_ck; Shunpukyaku */
    SP_SAK_SHINKU_HADOUKEN = 5, /* cmd_sp_hadou_ck; Shinku Hadouken */
    SP_SAK_MIDAREZAKURA = 6, /* cmd_sp_midare_ck; Midarezakura */
    SP_SAK_HARUICHIBAN = 7, /* cmd_sp_senpu_ck; Haruichiban */
    SP_SAK_HADOUSHOU = 10, /* cmd_hadou_ck2_ck; Hadoushou */
    SP_SAK_SHUNPU_RENKYAKU_2 = 11, /* Shunpu Renkyaku */
    SP_SAK_OUKAKYAKU = 12, /* cmd_ouka_ck; Oukakyaku */
    SP_SAK_GC = 13, /* cmd_gc0b_ck */
    SP_SAK_SAKURA_OTOSHI = 14 /* cmd_otosi_ck; Sakura Otoshi */
};

/* pl0c: CAM (Cammy) */
enum SpId_CAM {
    SP_CAM_CANNON_SPIKE = 0, /* cmd_csp_ck; Cannon Spike */
    SP_CAM_AXEL_SPINNING_KNUCKLE = 1, /* cmd_asn_ck; Axel Spinning Knuckle */
    SP_CAM_SPIRAL_ARROW = 2, /* cmd_alw_ck; Spiral Arrow */
    SP_CAM_HOOLIGAN_COMBINATION = 3, /* cmd_fgc_ck; Hooligan Combination */
    SP_CAM_PROVOKE = 4, /* cmd_prv_ck */
    SP_CAM_CANNON_STRIKE = 5, /* cmd_cns_ck; Cannon Strike */
    SP_CAM_SPIN_DRIVE_SMASHER = 6, /* cmd_sds_ck; Spin Drive Smasher */
    SP_CAM_REVERSE_SHAFT_BREAKER = 7, /* cmd_rsb_ck; Reverse Shaft Breaker */
    SP_CAM_GC = 10 /* cmd_gc0c_ck */
};

/* pl0d: GOU (Akuma) */
enum SpId_GOU {
    SP_GOU_GOUSHOURYUKEN = 0, /* cmd_syoryu_ck; Goushouryuken */
    SP_GOU_GOUHADOUKEN = 1, /* cmd_hadou_ck; Gouhadouken / Zanku Hadouken */
    SP_GOU_TATSUMAKI = 2, /* cmd_senpu_ck; Tatsumaki Zankukyaku */
    SP_GOU_TATSUMAKI_AIR = 3, /* cmd_senpu_ck; Tatsumaki Zankukyaku */
    SP_GOU_ZANKU_HADOUKEN = 4, /* cmd_hadou_ck; Gouhadouken / Zanku Hadouken */
    SP_GOU_MESSATSU_GOUHADOU = 5, /* cmd_sp_hadou_ck; Messatsu Gouhadou */
    SP_GOU_GC = 6, /* cmd_gc0d_ck */
    SP_GOU_MESSATSU_GOUSHOURYU = 7, /* cmd_reppa_ck; Messatsu Goushouryu */
    SP_GOU_ASHURA_SENKU = 8, /* cmd_ashura_b_ck; Ashura Senku */
    SP_GOU_TENMA_GOUZANKU = 9, /* cmd_sp_zanku_ck; Tenma Gouzanku */
    SP_GOU_SHAKUNETSU_HADOUKEN = 10, /* cmd_f_hadou_ck; Shakunetsu Hadouken */
    SP_GOU_SHUNGOKUSATSU = 11, /* cmd_syungoku_ck; Shungokusatsu */
    SP_GOU_PROVOKE = 12, /* cmd_provoke_ck */
    SP_GOU_ZENPOU_TENSHIN = 13, /* cmd_tensin_ck; Zenpou Tenshin */
    SP_GOU_HYAKKISHU = 14 /* cmd_hyakki_ck; Hyakkishu */
};

/* pl0e: MOR (Morrigan) */
enum SpId_MOR {
    SP_MOR_SOUL_PHOENIX = 0, /* cmd_esfist_ck; Soul Pheonix */
    SP_MOR_SOUL_FIST = 1, /* cmd_fist_ck; Soul Fist */
    SP_MOR_SOUL_FIST_AIR = 2, /* cmd_fist_ck; Soul Fist */
    SP_MOR_SHADOW_BLADE = 3, /* cmd_blade_ck; Shadow Blade */
    SP_MOR_VECTOR_DRAIN = 4, /* cmd_vector_ck; Vector Drain */
    SP_MOR_DARKNESS_ILLUSION = 6, /* cmd_dark_ck; Darkness Illusion */
    SP_MOR_VALKYRIE_TURN = 7, /* cmd_val_ck; Valkyrie Turn */
    SP_MOR_SOUL_PHOENIX_AIR = 9, /* cmd_esfist_ck; Soul Pheonix */
    SP_MOR_PROVOKE = 10, /* cmd_provoke_ck */
    SP_MOR_CARDINAL_BLADE = 13, /* cmd_esblade_ck; Cardinal Blade */
    SP_MOR_GC = 14 /* cmd_gc0e_ck */
};

/* pl0f: RY2 (Evil Ryu) */
enum SpId_RY2 {
    SP_RY2_SHOURYUKEN = 0, /* cmd_syoryu_ck; Shouryuken */
    SP_RY2_HADOUKEN = 1, /* cmd_hadou_ck; Hadouken */
    SP_RY2_TATSUMAKI = 2, /* cmd_senpu_ck; Tatsumaki Senpukyaku / Air Tatsumaki Senpukyaku */
    SP_RY2_TATSUMAKI_AIR = 3, /* cmd_senpu_ck; Tatsumaki Senpukyaku / Air Tatsumaki Senpukyaku */
    SP_RY2_SHINKU_HADOUKEN = 4, /* cmd_sp_hadou_ck; Shinku Hadouken */
    SP_RY2_PROVOKE = 6, /* cmd_provoke_ck */
    SP_RY2_SHUNGOKUSATSU = 7, /* cmd_pleasure_ck; Shungokusatsu */
    SP_RY2_GC = 8, /* cmd_gc0f_ck */
    SP_RY2_SHAKUNETSU_HADOUKEN = 9, /* cmd_fire_hadou_ck; Shakunetsu Hadouken */
    SP_RY2_MESSATSU_GOUSHOURYU = 11, /* cmd_sp_syoryu_ck; Messatsu Goushouryu */
    SP_RY2_ASHURA_SENKU = 12, /* cmd_ashura0_ck; Ashura Senku */
    SP_RY2_METSU_HADOUKEN = 14, /* cmd_ex_hadou_ck; Metsu Hadouken */
    SP_RY2_AIR_TATSUMAKI = 15 /* cmd_jp_senpu_ck; Air Tatsumaki Senpukyaku */
};

/* pl10: KYO (Kyo) */
enum SpId_KYO {
    SP_KYO_PROVOKE = 0, /* cmd_provoke_ck */
    SP_KYO_FIRE_BALL = 1, /* cmd_oni_ck; Fire Ball */
    SP_KYO_R_E_D_KICK = 2, /* cmd_red_ck; R.E.D. Kick */
    SP_KYO_WICKED_CHEW = 3, /* cmd_aragemi_ck; Wicked Chew / Poison Gnawfest */
    SP_KYO_CRESCENT_SLASH = 4, /* cmd_kototuki_ck; Crescent Slash */
    SP_KYO_SERPENT_WAVE = 5, /* cmd_orochi_ck; Serpent Wave */
    SP_KYO_FINAL_SHOWDOWN = 6, /* cmd_musiki_ck; Final Showdown */
    SP_KYO_SPINNING_KICK = 8, /* cmd_oboro_ck; Spinning Kick */
    SP_KYO_NEW_WAVE_SMASH = 9, /* cmd_kai_ck; New Wave Smash */
    SP_KYO_GC = 10, /* cmd_gc10_ck */
    SP_KYO_POISON_GNAWFEST = 11 /* cmd_aragemi_ck; Wicked Chew / Poison Gnawfest */
};

/* pl11: IOR (Iori) */
enum SpId_IOR {
    SP_IOR_FIRE_BALL = 0, /* cmd_oniyaki_ck; Fire Ball */
    SP_IOR_DARK_THRUST = 1, /* cmd_yamibarai_ck; Dark Thrust */
    SP_IOR_PROVOKE = 2, /* cmd_provoke_ck */
    SP_IOR_SCUM_GALE = 3, /* cmd_kuzukaze_ck; Scum Gale */
    SP_IOR_DEADLY_FLOWER = 4, /* cmd_aoihana_ck; Deadly Flower */
    SP_IOR_DARK_CRESCENT_SLICE = 5, /* cmd_kototuki_ck; Dark Crescent Slice */
    SP_IOR_MAIDEN_MASHER = 6, /* cmd_yaotome_ck; Maiden Masher */
    SP_IOR_ONE_FOR_THE_ROAD_BLAST = 7, /* cmd_yasakazuki_ck; "One-For-The-Road" Blast */
    SP_IOR_GC = 8 /* cmd_gc11_ck */
};

/* pl12: TER (Terry) */
enum SpId_TER {
    SP_TER_POWER_WAVE = 0, /* cmd_pwave_ck; Power Wave */
    SP_TER_BURNING_KNUCKLES = 1, /* cmd_barn_ck; Burning Knuckles */
    SP_TER_RISING_TACKLE = 2, /* cmd_rtackle_ck; Rising Tackle */
    SP_TER_CRACK_SHOT = 3, /* cmd_cshoot_ck; Crack Shot */
    SP_TER_PROVOKE = 4, /* cmd_provoke_ck */
    SP_TER_POWER_GEYSER = 5, /* cmd_powerg_ck; Power Geyser */
    SP_TER_BUSTER_WOLF = 6, /* cmd_bwolf_ck; Buster Wolf */
    SP_TER_POWER_DUNK = 7, /* cmd_pdunk_ck; Power Dunk */
    SP_TER_GC = 9 /* cmd_gc12_ck */
};

/* pl13: RYO (Ryo) */
enum SpId_RYO {
    SP_RYO_HAOH_SHO_KOH_KEN = 0, /* cmd_sp_haou_ck; Haoh Sho Koh Ken */
    SP_RYO_TIGER_FLAME_PUNCH = 1, /* cmd_koou_ck2_ck; Tiger Flame Punch */
    SP_RYO_ZAN_RETSU_KEN = 2, /* cmd_zanretu_ck; Zan Retsu Ken */
    SP_RYO_KOHO = 3, /* cmd_kohou_ck; Koho */
    SP_RYO_LIGHTNING_LEGS_KNOCKOUT_KICK = 4, /* cmd_hien_ck; Lightning Legs Knockout Kick */
    SP_RYO_CRAZY_TIGER_THUNDER_ATTACK = 5, /* cmd_raijin_ck; Crazy Tiger Thunder Attack */
    SP_RYO_PROVOKE = 6, /* cmd_provoke_ck */
    SP_RYO_RYUKO_RANBU = 7, /* cmd_sp_ryuko_ck; Ryuko Ranbu */
    SP_RYO_HEAVEN_GLAZE_PUNCH = 8, /* cmd_sp_tenchi_ck; Heaven Glaze Punch */
    SP_RYO_KYOKU_GEN_KICK_DANCE = 9, /* cmd_kyoku_ck; Kyoku Gen Kick Dance */
    SP_RYO_GC = 11 /* cmd_gc13_ck */
};

/* pl14: MAI (Mai) */
enum SpId_MAI {
    SP_MAI_KACHO_SEN = 0, /* cmd_kacyou_ck; Kacho Sen */
    SP_MAI_PROVOKE = 1, /* cmd_provoke_ck */
    SP_MAI_RYU_EN_BU = 2, /* cmd_ryuuen_ck; Ryu En Bu */
    SP_MAI_SWAN_S_FANDANGO = 3, /* cmd_mizudori_ck; Swan's Fandango */
    SP_MAI_DEADLY_NINJA_BEES = 4, /* cmd_shinobi_ck; Deadly Ninja Bees */
    SP_MAI_SUPER_DEADLY_NINJA_BEES = 5, /* cmd_spshinobi_ck; Super Deadly Ninja Bees */
    SP_MAI_FLYING_SQUIRREL_AIR = 6, /* cmd_jmusasa_ck; Flying Squirrel Dance */
    SP_MAI_SUN_FIRE_SAMBA = 7, /* cmd_kagerou_ck; Sun Fire Samba */
    SP_MAI_FLYING_SQUIRREL = 8, /* cmd_musasa_ck; Flying Squirrel Dance */
    SP_MAI_CRIMSON_FIREBIRD_DIVER = 9, /* cmd_benisuzaku_ck; Crimson Firebird Diver */
    SP_MAI_GC = 10 /* cmd_gc14_ck */
};

/* pl15: KIM (Kim) */
enum SpId_KIM {
    SP_KIM_CRESCENT_MOON_SLICE = 1, /* cmd_hangetu_ck; Crescent Moon Slice */
    SP_KIM_FLYING_SLICE = 2, /* cmd_hien_ck; Flying Slice */
    SP_KIM_SPIRIT_OF_CONQUEST_KICK = 3, /* cmd_haki_ck; Spirit of Conquest Kick */
    SP_KIM_FLYING_KICK = 4, /* cmd_hisyo_ck; Flying Kick */
    SP_KIM_PROVOKE = 5, /* cmd_provoke_ck */
    SP_KIM_SAND_BLASTER = 6, /* cmd_kuusa_ck; Sand Blaster */
    SP_KIM_PHOENIX_FLATTENER = 7, /* cmd_houou_ck; Phoenix Flattener */
    SP_KIM_HEAVENLY_PHOENIX_KICK = 8, /* cmd_tenbu_ck; Heavenly Phoenix Kick */
    SP_KIM_PHOENIX_KICK_TORNADO = 10, /* cmd_hiten_ck; Phoenix Kick Tornado */
    SP_KIM_GC = 11, /* cmd_gc15_ck */
    SP_KIM_COMET_CRUNCHER = 12 /* cmd_ryusei_ck; Comet Cruncher */
};

/* pl16: GEE (Geese) */
enum SpId_GEE {
    SP_GEE_WIND_SLICE = 0, /* cmd_reppuu_ck; Wind Slice / Double Wind Slice */
    SP_GEE_UPPER_BODY_BLOW = 1, /* cmd_atemi_ck; Upper Body Blow / Middle Body Blow / Lower Body Blow */
    SP_GEE_GALE_SLASH = 2, /* cmd_sippuu_ck; Gale Slash */
    SP_GEE_RAISING_STORM = 3, /* cmd_raising_ck; Raising Storm */
    SP_GEE_EVIL_SHADOW_SMASHER = 4, /* cmd_jyaei_ck; Evil Shadow Smasher */
    SP_GEE_PROVOKE = 6, /* cmd_provoke_ck */
    SP_GEE_DEADLY_RAVE = 7, /* cmd_dead_ck; Deadly Rave */
    SP_GEE_DEADLY_RAVE_SW = 8, /* cmd_dead_sw_ck */
    SP_GEE_GC = 9 /* cmd_gc16_ck */
};

/* pl17: YAM (Yamazaki) */
enum SpId_YAM {
    SP_YAM_SERPENT_SLASH_UPPER = 0, /* cmd_sp_snake_ck; Serpent Slash (Upper) / Serpent Slash (Middle) / Serpent Slash (Lower) */
    SP_YAM_PROVOKE = 1, /* cmd_sp_provoke_ck */
    SP_YAM_TAUNT_COUNTER = 2, /* cmd_sp_sado_ck; Taunt & Counter */
    SP_YAM_HYDRA_S_JUDGMENT = 3, /* cmd_sp_sabaki_ck; Hydra's Judgment */
    SP_YAM_SAND_SCATTERING = 4, /* cmd_sp_suna_ck; Sand Scattering */
    SP_YAM_BOMB_BOPPER = 5, /* cmd_sp_bomb_ck; Bomb Bopper */
    SP_YAM_DOUBLE_RETURN = 6, /* cmd_sp_kaesi_ck; Double Return */
    SP_YAM_FLIGHT_OF_TEMPERING = 7, /* cmd_sp_yaki_ck; Flight of Tempering */
    SP_YAM_GUILLOTINE = 9, /* cmd_sp_guillotine_ck; Guillotine */
    SP_YAM_DRILL = 10, /* cmd_sp_u_drill_ck; Drill */
    SP_YAM_GC = 11 /* cmd_gc17_ck */
};

/* pl18: RAI (Raiden) */
enum SpId_RAI {
    SP_RAI_POISON_SPRAY = 0, /* cmd_poison_ck; Poison Spray */
    SP_RAI_FLAME_BREATH = 1, /* cmd_f_breath_ck; Flame Breath */
    SP_RAI_PROVOKE = 2, /* cmd_provoke_ck */
    SP_RAI_GIANT_BOMB = 3, /* cmd_g_bomb_ck; Giant Bomb */
    SP_RAI_SUPER_DROP_KICK_LV1 = 4, /* cmd_sdrop_k_ck; Super Drop Kick */
    SP_RAI_JUMPING_LARIAT_DROP = 5, /* cmd_rally_ck; Jumping Lariat Drop */
    SP_RAI_THUNDER_CRUSH_BOMB = 6, /* cmd_dr_bomb_ck; Thunder Crush Bomb */
    SP_RAI_RAIDEN_COMBINATION_BODY_BLOW = 7, /* cmd_combi_ck; Raiden Combination-Body Blow */
    SP_RAI_HEAD_BUTT = 8, /* Head Butt */
    SP_RAI_FRONT_SUPLEX = 9, /* Front Suplex */
    SP_RAI_DESTRUCTION_DROP = 10, /* cmd_death_dp_ck; Destruction Drop */
    SP_RAI_SUPER_DROP_KICK_LV2 = 11, /* cmd_sdrop_k_ck; Super Drop Kick */
    SP_RAI_CRAZY_TRAIN = 12, /* cmd_crazy_ck; Crazy Train */
    SP_RAI_SUPER_DROP_KICK_LV3 = 13, /* cmd_sdrop_k_ck; Super Drop Kick */
    SP_RAI_GC = 14 /* cmd_gc18_ck */
};

/* pl19: RUG (Rugal) */
enum SpId_RUG {
    SP_RUG_WIND_SLICE = 0, /* cmd_reppu_ck; Wind Slice */
    SP_RUG_KAISER_WAVE = 1, /* cmd_kwave_ck; Kaiser Wave */
    SP_RUG_DARK_BARRIER = 2, /* cmd_darkb_ck; Dark Barrier */
    SP_RUG_DESTROYER_CUTTER = 3, /* cmd_jcut_ck; Destroyer Cutter */
    SP_RUG_GOD_PRESS = 4, /* cmd_gpress_ck; God Press */
    SP_RUG_DARK_SMASH = 6, /* cmd_jdsmash_ck; Dark Smash */
    SP_RUG_GIGANTIC_PRESSURE = 7, /* cmd_gigpress_ck; Gigantic Pressure */
    SP_RUG_TOTAL_ANNIHILATION = 9, /* cmd_jheaven_ck; Total Annihilation */
    SP_RUG_PROVOKE = 10, /* cmd_provoke_ck */
    SP_RUG_GC = 11 /* cmd_gc19_ck */
};

/* pl1a: VIC (Vice) */
enum SpId_VIC {
    SP_VIC_OUTRAGE = 0, /* cmd_out_ck; Outrage / Rave Fest */
    SP_VIC_OUTRAGE_AIR = 1, /* cmd_out_ck; Outrage / Rave Fest */
    SP_VIC_PROVOKE = 2, /* cmd_provoke_ck */
    SP_VIC_NEGATIVE_GAIN = 3, /* cmd_nega_ck; Negative Gain */
    SP_VIC_MAYHEM = 4, /* cmd_meihem_ck; Mayhem */
    SP_VIC_GORE_FEST = 5, /* cmd_goa_ck; Gore Fest */
    SP_VIC_NAIL_BOMB = 6, /* cmd_black_ck; Nail Bomb */
    SP_VIC_DA_CIDE = 8, /* cmd_dee_ck; Da Cide */
    SP_VIC_DA_CIDE_SLAYER = 9, /* cmd_taidee_ck; Da Cide Slayer */
    SP_VIC_WITHERING_FORCE = 10, /* cmd_wizaring_ck; Withering Force */
    SP_VIC_DA_CIDE_SLAYER_FOLLOWUP = 11, /* Da Cide Slayer */
    SP_VIC_TRANQUILITY = 12, /* Tranquility */
    SP_VIC_GC = 13 /* cmd_gc1a_ck */
};

/* pl1b: BEN (Benimaru) */
enum SpId_BEN {
    SP_BEN_LIGHTNING_FIST = 0, /* cmd_sp_raijin1_ck; Lightning Fist */
    SP_BEN_LIGHTNING_FIST_ANTI_AIR = 1, /* cmd_sp_raijin2_ck; Lightning Fist (Anti-Air) */
    SP_BEN_IAIDO_KICK = 2, /* cmd_sp_iaigeri_ck; Iaido Kick */
    SP_BEN_HEAVEN_BLAST_FLASH = 3, /* cmd_sp_raikou1_ck; Heaven Blast Flash */
    SP_BEN_PROVOKE = 5, /* cmd_sp_provoke_ck */
    SP_BEN_SHINKU_KATATEGOMA = 6, /* cmd_sp_koma_ck; Shinku Katategoma */
    SP_BEN_DISCHARGE_SPARK = 7, /* cmd_sp_denei_ck; Discharge Spark */
    SP_BEN_SUPER_LIGHTNING_KICK = 8, /* cmd_sp_inazuma_ck; Super Lightning Kick */
    SP_BEN_BENIMARU_COLLIDER_CRUNCH = 9, /* cmd_sp_core_ck; Benimaru Collider Crunch */
    SP_BEN_ELEC_TRIGGER = 10, /* cmd_sp_elect_ck; Elec-Trigger */
    SP_BEN_GC = 11 /* cmd_gc1b_ck */
};

/* pl1c: YUR (Yuri) */
enum SpId_YUR {
    SP_YUR_RAI_OH_KEN = 0, /* cmd_sp_raiou_ck; Rai Oh Ken */
    SP_YUR_TIGER_FLAME_PUNCH = 1, /* cmd_sp_koou_ck; Tiger Flame Punch */
    SP_YUR_SAIHA = 2, /* cmd_sp_saiha_ck; Saiha */
    SP_YUR_THE_100_BLOWS = 3, /* cmd_sp_hyaku_ck; The 100 Blows */
    SP_YUR_YURI_SUPER_UPPER = 4, /* cmd_sp_kuuga_ck; Yuri Super Upper */
    SP_YUR_YURI_DOUBLE_UPPERS = 5, /* Yuri Double Uppers */
    SP_YUR_PROVOKE = 6, /* cmd_sp_provoke_ck */
    SP_YUR_HAOH_SHO_KOH_KEN = 7, /* cmd_sp_haou_ck; Haoh Sho Koh Ken */
    SP_YUR_SCALDING_STEAM_BLAST = 8, /* cmd_sp_hien_p_ck; Scalding Steam Blast */
    SP_YUR_FLYING_PHOENIX_KICK = 9, /* cmd_sp_hien_k_ck; Flying Phoenix Kick */
    SP_YUR_GC = 10 /* cmd_gc1c_ck */
};

/* pl1d: KIN (King) */
enum SpId_KIN {
    SP_KIN_VENOM_STRIKE = 0, /* cmd_sp_strike_ck; Venom Strike */
    SP_KIN_TORNADO_KICK = 1, /* cmd_sp_tr_kick_ck; Tornado Kick */
    SP_KIN_MIRAGE_KICK = 3, /* cmd_sp_mousyuu_ck; Mirage Kick */
    SP_KIN_TRAP_SHOT = 4, /* cmd_sp_trap_ck; Trap Shot */
    SP_KIN_DOUBLE_STRIKE = 5, /* cmd_sp_wstrike_ck; Double Strike */
    SP_KIN_SURPRISE_ROSE = 6, /* cmd_sp_rose_ck; Surprise Rose */
    SP_KIN_SILENT_FLASH = 7, /* cmd_sp_flash_ck; Silent Flash */
    SP_KIN_ILLUSION_DANCE = 8, /* cmd_sp_dance_ck; Illusion Dance */
    SP_KIN_PROVOKE = 10, /* cmd_sp_provoke_ck */
    SP_KIN_GC = 11 /* cmd_gc1d_ck */
};

/* pl1e: NAK (Nakoruru) */
enum SpId_NAK {
    SP_NAK_PROVOKE = 0, /* cmd_provoke_ck */
    SP_NAK_ANNU_MUTSUBE = 1, /* cmd_annu_ck; Annu Mutsube */
    SP_NAK_SHIRIKORO_KAMUINOMI = 2, /* cmd_heal_ck; Shirikoro Kamuinomi */
    SP_NAK_AMUBE_YATORO = 3, /* cmd_amube_ck; Amube Yatoro */
    SP_NAK_LELA_MUTSUBE = 4, /* cmd_rera_ck; Lela Mutsube */
    SP_NAK_MAMAHAHA_GRAB_MG = 6, /* cmd_tukamaru_ck; Mamahaha Grab (MG) */
    SP_NAK_KAMUI_MUTSUBE = 7, /* cmd_kamui_ck; Kamui Mutsube */
    SP_NAK_SHICHIKAPU_AI = 8, /* cmd_eye_ck; Shichikapu Ai */
    SP_NAK_SHICHIKAPU_KAMUI_IRUSHIKA = 9, /* cmd_iru_ck; Shichikapu Kamui Irushika */
    SP_NAK_KAMUI_RISSE = 10, /* cmd_rimuse_ck; Kamui Risse */
    SP_NAK_ELELYU_KMAUI_RISSE = 11, /* cmd_ererusi_ck; Elelyu Kmaui Risse */
    SP_NAK_GC = 12 /* cmd_gc1e_ck */
};

/* pl1f: IO2 (Orochi Iori) */
enum SpId_IO2 {
    SP_IO2_FIRE_BALL = 0, /* cmd_oniyaki_ck; Fire Ball */
    SP_IO2_DARK_THRUST = 1, /* cmd_yamibarai_ck; Dark Thrust */
    SP_IO2_PROVOKE = 2, /* cmd_provoke_ck */
    SP_IO2_DEADLY_FLOWER = 4, /* cmd_aoihana_ck; Deadly Flower */
    SP_IO2_DARK_CRESCENT_SLICE = 5, /* cmd_kototuki_ck; Dark Crescent Slice */
    SP_IO2_MAIDEN_MASHER = 6, /* cmd_yaotome_ck; Maiden Masher */
    SP_IO2_HELLFIRE_WAVE = 7, /* cmd_reppa_ck; Hellfire Wave */
    SP_IO2_GC = 8 /* cmd_gc1f_ck */
};

/* pl20: BIS (Balrog (boxer)) */
enum SpId_BIS {
    SP_BIS_DASH_STRAIGHT = 0, /* cmd_dshs_ck; Dash Straight */
    SP_BIS_DASH_UPPERCUT = 1, /* cmd_dshu_ck; Dash Uppercut */
    SP_BIS_DASH_GROUND_STRAIGHT = 2, /* cmd_gdss_ck; Dash Ground Straight */
    SP_BIS_DASH_GROUND_UPPERCUT = 3, /* cmd_gdsu_ck; Dash Ground Uppercut */
    SP_BIS_BUFFALO_HEAD_BUTT = 4, /* cmd_head_ck; Buffalo Head Butt */
    SP_BIS_TURN_PUNCH_LMP = 5, /* cmd_trnp_lmp_ck; Turn Punch */
    SP_BIS_PROVOKE = 6, /* cmd_provoke_hk_ck */
    SP_BIS_GIGATON_BLOW = 7, /* cmd_ex_turn_ck; Gigaton Blow */
    SP_BIS_CRAZY_BUFFALO = 8, /* cmd_crzyb_ck; Crazy Buffalo */
    SP_BIS_TURN_PUNCH_LHP = 9, /* cmd_trnp_lhp_ck; Turn Punch */
    SP_BIS_TURN_PUNCH_MHP = 10, /* cmd_trnp_mhp_ck; Turn Punch */
    SP_BIS_TURN_PUNCH_LMK = 11, /* cmd_trnp_lmk_ck; Turn Punch */
    SP_BIS_GC = 12, /* cmd_gc20_ck */
    SP_BIS_TURN_PUNCH_MHK = 13, /* Turn Punch */
    SP_BIS_TURN_PUNCH_LHK = 14 /* cmd_trnp_lhk_ck; Turn Punch */
};

/* pl21: DAN (Dan) */
enum SpId_DAN {
    SP_DAN_KOURYKEN = 0, /* cmd_syoryu_ck; Kouryken */
    SP_DAN_GADOUKEN = 1, /* cmd_hadou_ck; Gadouken */
    SP_DAN_DANKUKYAKU = 2, /* cmd_senpu_ck; Dankukyaku */
    SP_DAN_PROVOKE = 3, /* cmd_provoke_ck */
    SP_DAN_SHINKU_GADOUKEN = 4, /* cmd_sp_hadou_ck; Shinku Gadouken */
    SP_DAN_KOURYUREKKA = 5, /* cmd_sp_syoryu_ck; Kouryurekka */
    SP_DAN_PROVOKE_CROUCH = 6, /* cmd_provoke_ck */
    SP_DAN_HISSYO_BURAIKEN = 7, /* cmd_burai_ck; Hissyo Buraiken */
    SP_DAN_FORWARD_TAUNT = 8, /* cmd_fgoro_ck; Forward Taunt */
    SP_DAN_BACK_TAUNT = 9, /* cmd_bgoro_ck; Back Taunt */
    SP_DAN_DANKUKYAKU_AIR = 10, /* cmd_senpu_ck; Dankukyaku */
    SP_DAN_CHOHATSU_DENSETSU = 11, /* cmd_densetu_ck; Chohatsu Densetsu */
    SP_DAN_GC = 12 /* cmd_gc21_ck */
};

/* pl22: JOE (Joe) */
enum SpId_JOE {
    SP_JOE_TIGER_KICK = 0, /* cmd_tiger_ck; Tiger Kick */
    SP_JOE_HURRICANE_UPPER = 1, /* cmd_upper_ck; Hurricane Upper */
    SP_JOE_SLASH_KICK = 2, /* cmd_slash_ck; Slash Kick */
    SP_JOE_SCREW_UPPER = 3, /* cmd_sp_upper_ck; Screw Upper */
    SP_JOE_EXPLODING_HURRICANE_TIGER_TALON = 4, /* cmd_sp_ranbu_ck; Exploding Hurricane Tiger Talon */
    SP_JOE_PROVOKE = 5, /* cmd_provoke_ck */
    SP_JOE_TNT_PUNCH = 6, /* cmd_baku_ck; TNT Punch */
    SP_JOE_GOLDEN_HEEL_HURTER = 7, /* cmd_kakato_ck; Golden Heel Hurter */
    SP_JOE_DOUBLE_CYCLONE_UPPER = 8, /* cmd_sp_cyclone_ck; Double Cyclone Upper */
    SP_JOE_GC = 9 /* cmd_gc22_ck */
};

/* pl23: EAG (Eagle) */
enum SpId_EAG {
    SP_EAG_MANCHESTER_BLACK = 0, /* cmd_kaiten_ck; Manchester Black */
    SP_EAG_LIVERPOOL_WHITE = 1, /* cmd_kisyu_ck; Liverpool White */
    SP_EAG_OXFORD_RED = 2, /* cmd_tsuki_ck; Oxford Red */
    SP_EAG_SAINT_ANDREWS_GREEN = 3, /* cmd_golf_ck; Saint Andrews Green */
    SP_EAG_CANTERBURY_BLUE = 4, /* cmd_guard_ck; Canterbury Blue */
    SP_EAG_MANCHESTER_GOLD = 5, /* cmd_sp_kaiten_ck; Manchester Gold */
    SP_EAG_UNION_JACK_PLATINUM = 6, /* cmd_sp_ranbu_ck; Union Jack Platinum */
    SP_EAG_PROVOKE = 7, /* cmd_provoke_ck */
    SP_EAG_GC = 8 /* cmd_gc23_ck */
};

/* pl24: MAK (Maki) */
enum SpId_MAK {
    SP_MAK_GENKO = 0, /* cmd_tonfa_ck; Genko */
    SP_MAK_HAYAGAKE = 1, /* cmd_hayagake_ck; Hayagake */
    SP_MAK_TENGU_DAOSHI = 2, /* cmd_izuna_ck; Tengu Daoshi */
    SP_MAK_SAKA_HAYAGAKE_2 = 3, /* cmd_delta2_ck; Saka Hayagake */
    SP_MAK_REPPUKYAKU = 4, /* cmd_reppu_ck; Reppukyaku */
    SP_MAK_BUSHIN_GOURAIHA = 5, /* cmd_sp_ranbu_ck; Bushin Gouraiha */
    SP_MAK_AJARATENGU = 6, /* cmd_sp_izuna_ck; Ajaratengu */
    SP_MAK_TESSHINHOU = 7, /* cmd_sp_kick_ck; Tesshinhou */
    SP_MAK_PROVOKE = 8, /* cmd_provoke_ck */
    SP_MAK_GC = 9, /* cmd_gc24_ck */
    SP_MAK_SAKA_HAYAGAKE = 10 /* cmd_delta_ck; Saka Hayagake */
};

/* pl25: KSK (Kyosuke) */
enum SpId_KSK {
    SP_KSK_CROSS_CUTTER = 0, /* cmd_cross_ck; Cross Cutter / Shadow Wave */
    SP_KSK_LIGHTNING_UPPER = 1, /* cmd_upper_ck; Lightning Upper */
    SP_KSK_SHADOW_WAVE = 2, /* cmd_cross_ck; Cross Cutter / Shadow Wave */
    SP_KSK_SHADOW_BREAKER = 3, /* cmd_break_ck; Shadow Breaker */
    SP_KSK_SHADOW_CUT_KICK = 4, /* cmd_kick_ck; Shadow Cut Kick */
    SP_KSK_SUPER_CROSS_CUTTER = 5, /* cmd_sp_cross_ck; Super Cross Cutter */
    SP_KSK_SUPER_SHADOW_CUT_KICK = 6, /* cmd_sp_kick_ck; Super Shadow Cut Kick */
    SP_KSK_FINAL_GRADE_REMIX = 7, /* cmd_sp_three_ck; Final Grade Remix */
    SP_KSK_PROVOKE = 8, /* cmd_provoke_ck */
    SP_KSK_SUPER_LIGHTNING_UPPER = 9, /* cmd_sp_upper_ck; Super Lightning Upper */
    SP_KSK_GC = 10, /* cmd_gc25_ck */
    SP_KSK_SUPER_SHADOW_CUT_KICK_AIR = 11 /* cmd_sp_kick_ck; Super Shadow Cut Kick */
};

/* pl26: ATH (Athena) */
enum SpId_ATH {
    SP_ATH_PSYCHO_BALL_ATTACK = 0, /* cmd_ball_ck; Psycho Ball Attack */
    SP_ATH_PSYCHO_SWORD = 1, /* cmd_sword_ck; Psycho Sword */
    SP_ATH_NEW_PSYCHO_REFLECTOR = 2, /* cmd_reflect_ck; New Psycho Reflector */
    SP_ATH_PHOENIX_ARROW = 3, /* cmd_arrow_ck; Phoenix Arrow */
    SP_ATH_SUPER_PSYCHIC_THROUGH = 4, /* cmd_through_ck; Super Psychic Through */
    SP_ATH_PSYCHIC_TELEPORT = 5, /* cmd_teleport_ck; Psychic Teleport */
    SP_ATH_SHINING_CRYSTAL_BIT = 6, /* cmd_sp_bit_ck; Shining Crystal Bit */
    SP_ATH_CRYSTAL_SHOOT = 7, /* cmd_sp_shoot_ck; Crystal Shoot */
    SP_ATH_PHOENIX_FANG_ARROW = 8, /* cmd_sp_arrow_ck; Phoenix Fang Arrow */
    SP_ATH_PROVOKE = 9, /* cmd_provoke_ck */
    SP_ATH_GC = 10 /* cmd_gc26_ck */
};

/* pl27: CHA (Chang) */
enum SpId_CHA {
    SP_CHA_SPINNING_IRON_BALL = 0, /* cmd_kaiten_ck; Spinning Iron Ball */
    SP_CHA_BREAKING_IRON_BALL = 1, /* cmd_funsai_ck; Breaking Iron Ball */
    SP_CHA_BIG_DESTROYER_TOSS = 2, /* cmd_hakai_ck; Big Destroyer Toss */
    SP_CHA_HURRICANE_CUTTER = 3, /* cmd_sippu_ck; Hurricane Cutter */
    SP_CHA_FLYING_SLICE_DASH = 4, /* cmd_hisyo_ck; Flying Slice Dash */
    SP_CHA_HISHO_KURETSU_ZAN = 5, /* cmd_kuretu_ck; Hisho Kuretsu Zan */
    SP_CHA_WILD_BALL_ATTACK = 6, /* cmd_sp_bousou_ck; Wild Ball Attack */
    SP_CHA_TORNADO_RIPPER = 7, /* cmd_sp_sinku_ck; Tornado Ripper */
    SP_CHA_PROVOKE = 8, /* cmd_provoke_ck */
    SP_CHA_GC = 9 /* cmd_gc27_ck */
};

/* pl28: TOD (Todoh) */
enum SpId_TOD {
    SP_TOD_ECSTASY_CRUNCH = 0, /* cmd_cms_nml_ate_ck; Ecstasy Crunch / Air Ecstasy Crunch */
    SP_TOD_RISING_ECSTASY_CRUNCH = 1, /* cmd_vsa_ate_ck; Rising Ecstasy Crunch */
    SP_TOD_AIR_ECSTASY_CRUNCH = 2, /* cmd_cms_nml_ate_ck; Ecstasy Crunch / Air Ecstasy Crunch */
    SP_TOD_CENTER_OF_GRAVITY = 3, /* cmd_yoroke_ck; Center of Gravity */
    SP_TOD_ULTIMATE_ECSTASY_CRUNCH = 4, /* cmd_sp_ate_ck; Ultimate Ecstasy Crunch */
    SP_TOD_MIND_S_EYE_SLINGSHOT = 5, /* cmd_sp_singan_ck; Mind's Eye Slingshot */
    SP_TOD_PROVOKE = 6, /* cmd_provoke_ck */
    SP_TOD_GC = 7 /* cmd_gc28_ck */
};

/* pl29: ROK (Rock) */
enum SpId_ROK {
    SP_ROK_CYCLONE_SOCK = 0, /* cmd_reppu_ck; Cyclone Sock / Double Gust Punch */
    SP_ROK_RISING_TACKLE = 1, /* cmd_tackle_ck; Rising Tackle */
    SP_ROK_HARD_EDGE = 2, /* cmd_hard_ck; Hard Edge */
    SP_ROK_RAGE_RUN_TYPE_DUNK = 3, /* cmd_rage_ck; Rage Run-Type "Dunk" / Rage Run-Tupe "Save" / Rage Run-Type "Shift" */
    SP_ROK_EVAC_TOSS = 4, /* cmd_sinku_ck; Evac Toss */
    SP_ROK_CRACK_COUNTER = 5, /* cmd_crack_ck; Crack Counter */
    SP_ROK_RAISING_A_STORM = 6, /* cmd_sp_rage_ck; Raising a Storm */
    SP_ROK_SHINING_KNUCKLES = 7, /* cmd_sp_shine_ck; Shining Knuckles */
    SP_ROK_NEO_DEADLY_RAVE = 8, /* cmd_sp_rave_ck; Neo Deadly Rave */
    SP_ROK_NEO_DEADLY_RAVE_FOLLOWUP = 9, /* cmd_sp_rave_ck2_ck */
    SP_ROK_PROVOKE = 10, /* cmd_provoke_ck */
    SP_ROK_GC = 11 /* cmd_gc29_ck */
};

/* pl2a: HIB (Hibiki) */
enum SpId_HIB {
    SP_HIB_DISTANCE_SLASH = 0, /* cmd_touma_ck; Distance Slash */
    SP_HIB_BECKONING_SLASH = 1, /* cmd_chika_ck; Beckoning Slash */
    SP_HIB_PIERCING_MOON_POUNCE = 2, /* cmd_mizo_ck; Piercing Moon Pounce */
    SP_HIB_MELDING_BEING_BLADE = 3, /* cmd_atemi_ck; Melding Being Blade */
    SP_HIB_NARROW_ESCAPE = 4, /* cmd_sake_ck; Narrow Escape */
    SP_HIB_HEAVENLY_SPIRIT_OF_VICTORY = 5, /* cmd_sp_kiri_ck; Heavenly Spirit of Victory */
    SP_HIB_NO_FEAR_FEINT = 6, /* cmd_sp_iai_ck; No Fear Feint */
    SP_HIB_GOING_MY_WAY_ROOT_1 = 7, /* cmd_sp_ranbu_ck; Going My Way (ROOT-1) / Going My Way (ROOT-2) / Going My Way (ROOT-3) */
    SP_HIB_PROVOKE = 8, /* cmd_provoke_ck */
    SP_HIB_GC = 9 /* cmd_gc2a_ck */
};

/* pl2b: HAO (Haohmaru) */
enum SpId_HAO {
    SP_HAO_SECRET_CRESCENT_MOON_SLASH = 0, /* cmd_syoryu_ck; Secret Crescent Moon Slash */
    SP_HAO_SECRET_CYCLONE_SLASH = 1, /* cmd_hadou_ck; Secret Cyclone Slash */
    SP_HAO_SECRET_EARTHQUAKE_SLICE = 2, /* cmd_retu_ck; Secret Earthquake Slice */
    SP_HAO_FAKE_CYCLONE_SLASH = 3, /* cmd_nise_ck; Fake Cyclone Slash */
    SP_HAO_SLASH_OF_SUPREME_JUDGMENT = 4, /* cmd_sp_hadou_ck; Slash of Supreme Judgment */
    SP_HAO_FLAME_OF_THE_CONQUEROR = 5, /* cmd_sp_senpu_ck; Flame of the Conqueror */
    SP_HAO_PROVOKE = 6, /* cmd_provoke_ck */
    SP_HAO_GC = 7 /* cmd_gc2b_ck */
};

/* pl2c: YUN (Yun) */
enum SpId_YUN {
    SP_YUN_TETSUZANKOU = 0, /* cmd_tetu_ck; Tetsuzankou */
    SP_YUN_ZESSHOU_HOHOU = 1, /* cmd_zetu_ck; Zesshou-hohou */
    SP_YUN_SENKYUTAI = 2, /* cmd_kyuu_ck; Senkyutai */
    SP_YUN_KOBOKUSHI = 3, /* cmd_tora_ck; Kobokushi */
    SP_YUN_ZENPOU_TENSHIN = 4, /* cmd_tensin_ck; Zenpou-tenshin */
    SP_YUN_SOURAI_RENGEKI = 5, /* cmd_sp_ren_ck; Sourai-rengeki */
    SP_YUN_YOU_HOU = 6, /* cmd_sp_you_ck; You-hou */
    SP_YUN_PROVOKE = 7, /* cmd_provoke_ck */
    SP_YUN_RAISHIN_MAHHAKEN = 8, /* cmd_sp_maha_ck; Raishin-mahhaken */
    SP_YUN_HITEN_SOURYUJIN = 9, /* cmd_sp_ranbu_ck; Hiten-souryujin */
    SP_YUN_GC = 10 /* cmd_gc2c_ck */
};

/* pl2d: SGK (Shin Akuma) */
enum SpId_SGK {
    SP_SGK_GOUSHOURYUKEN = 0, /* cmd_syoryu_ck; Goushouryuken */
    SP_SGK_GOUHADOUKEN = 1, /* cmd_hadou_ck; Gouhadouken / Zanku Hadouken */
    SP_SGK_TATSUMAKI = 2, /* cmd_senpu_ck; Tatsumaki Zankukyaku */
    SP_SGK_TATSUMAKI_AIR = 3, /* cmd_senpu_ck; Tatsumaki Zankukyaku */
    SP_SGK_ZANKU_HADOUKEN = 4, /* cmd_hadou_ck; Gouhadouken / Zanku Hadouken */
    SP_SGK_MESSATSU_GOUHADOU = 5, /* cmd_sp_hadou_ck; Messatsu Gouhadou */
    SP_SGK_GC = 6, /* cmd_gc2d_ck */
    SP_SGK_MESSATSU_GOUSHOURYU = 7, /* cmd_reppa_ck; Messatsu Goushouryu */
    SP_SGK_ASHURA_SENKU = 8, /* cmd_ashura_b_ck; Ashura Senku */
    SP_SGK_TENMA_GOUZANKU = 9, /* cmd_sp_zanku_ck; Tenma Gouzanku */
    SP_SGK_SHAKUNETSU_HADOUKEN = 10, /* cmd_f_hadou_ck; Shakunetsu Hadouken */
    SP_SGK_SHUNGOKUSATSU = 11, /* cmd_syungoku_ck; Shungokusatsu */
    SP_SGK_MISOGI = 12, /* cmd_kaireki_ck; Misogi */
    SP_SGK_TENMA_SHURETTOU_U = 13, /* cmd_utusemi_u_ck; Tenma Shurettou */
    SP_SGK_TENMA_SHURETTOU_D = 14, /* cmd_utusemi_d_ck */
    SP_SGK_PROVOKE = 18 /* cmd_provoke_ck */
};

/* pl2e: GOD (Ocean/God Rugal) */
enum SpId_GOD {
    SP_GOD_WIND_SLICE = 0, /* cmd_reppu_ck; Wind Slice */
    SP_GOD_KAISER_WAVE = 1, /* cmd_kwave_ck; Kaiser Wave */
    SP_GOD_DARK_BARRIER = 2, /* cmd_darkb_ck; Dark Barrier */
    SP_GOD_DESTROYER_CUTTER = 3, /* cmd_jcut_ck; Destroyer Cutter */
    SP_GOD_GOD_PRESS = 4, /* cmd_gpress_ck; God Press */
    SP_GOD_DARK_SMASH = 6, /* cmd_jdsmash_ck; Dark Smash */
    SP_GOD_GIGANTIC_PRESSURE = 7, /* cmd_gigpress_ck; Gigantic Pressure */
    SP_GOD_RUGAL_EXECUTION = 8, /* cmd_excut_ck; Rugal Execution */
    SP_GOD_TOTAL_ANNIHILATION = 9, /* cmd_jheaven_ck; Total Annihilation */
    SP_GOD_PROVOKE = 10, /* cmd_provoke_ck */
    SP_GOD_GC = 11, /* cmd_gc2e_ck */
    SP_GOD_LAST_JUDGEMENT = 12, /* cmd_syungoku_ck; Last Judgement */
    SP_GOD_G_END = 13, /* cmd_gouki_ck; G-End */
    SP_GOD_ULTIMATE_LANE = 14 /* cmd_ashura_b_ck; Ultimate Lane */
};

/* pl2f: ROL (Rolento) */
enum SpId_ROL {
    SP_ROL_TAKE_NO_PRISONER = 0, /* cmd_prisoner_ck; Take No Prisoner */
    SP_ROL_MINE_SWEEPER = 1, /* cmd_sweeper_ck; Mine Sweeper */
    SP_ROL_STEEL_RAIN = 2, /* cmd_steel_ck; Steel Rain */
    SP_ROL_PATRIOT_CIRCLE = 3, /* cmd_patriot_ck; Patriot Circle */
    SP_ROL_STINGER = 4, /* cmd_stinger_ck; Stinger */
    SP_ROL_MEKONG_DELTA_ATTACK = 5, /* cmd_delta_atck_ck; Mekong Delta Attack */
    SP_ROL_MEKONG_DELTA_ESCAPE = 6, /* cmd_delta_esc_ck; Mekong Delta Escape */
    SP_ROL_MEKONG_DELTA_AIR_RAID = 7, /* cmd_delta_air_ck; Mekong Delta Air Raid */
    SP_ROL_PROVOKE = 9, /* cmd_provoke_ck */
    SP_ROL_GC = 10, /* cmd_gc2f_ck */
    SP_ROL_SCOUTER_JUMP = 11, /* cmd_far_jump_ck; Scouter Jump */
    SP_ROL_SCOUTER_JUMP_FEINT = 12 /* cmd_feint2_ck */
};

#endif /* SP_IDS_H */
