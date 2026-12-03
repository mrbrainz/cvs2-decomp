# Survey: Capcom vs. SNK 2 Pro Patch (Data vs Code Analysis)

Ticket: **P28**  
Date: 2026-11-08  
Reference Disc: `Capcom vs SNK 2 PS2.iso` (CRC32: `79595100`, Redump US release)  
Patch File: `CvS2PRO/Capcom vs SNK 2 Pro.xdelta` (XDelta3 LZMA secondary compression)

---

## 1. Overview & Verification

The **Capcom vs. SNK 2 Pro** modification backports key gameplay fixes, balance alterations, and system updates from *CvS2 EO* (GameCube/Xbox) into the original PS2 release while integrating Roll Canceling as a core mechanic, adjusting damage and command tables, and fixing longstanding corner/wall interaction bugs.

Applying `Capcom vs SNK 2 Pro.xdelta` to the vanilla US PS2 ISO (`CRC32: 79595100`) produces a modified disc image of identical length (224,133,120 bytes).

### File-Level Inventory Comparison

Comparing all 39 files across the vanilla and patched discs reveals that:
- **37 files are 100% byte-identical** (including all IOP IRX modules, `SYSTEM.CNF`, `FONT8_8.TM2`, `0FLIST.DIR`, `AFS00.AFS`, `AFS01.AFS`, and `AFS03.AFS`).
- **Exactly 2 files are modified**:
  1. `PS2/AFS02.AFS` (Data archive): exactly 41 entries modified out of 518 entries.
  2. `SLUS_202.46` (Main EE ELF executable): 16,062 differing bytes (0.331% of the 4.85 MB executable across 36 merged regions).

---

## 2. AFS02.AFS Data Modifications (VFS Overlay Candidates)

`disc/PS2/AFS02.AFS` contains 518 entries total. Out of 518 entries, **41 entries** have content differences. These changes break down cleanly into:

### A. Character Animation and Hitbox Files (24 entries across 17 characters)
Character assets are loaded via `LoadBin` into slot bases (`pl_tbl_tbl` for anim at `base+0x150000`, `pl_hit_tbl` for boxes at `base+0x15A000`):

| Char ID | Code | Name | Modified AFS02 Entries | Category | Notes from Pro Changelog |
|---|---|---|---|---|---|
| **03** | `GUI` | Guile | `anim=357`, `hit=356` | Animation / Box | Sonic Boom recovery +2f, damage reduction |
| **04** | `ZAN` | Zangief | `anim=360` | Animation | Aerial Russian Slam whiff landing immunity window |
| **05** | `DHA` | Dhalsim | `anim=363` | Animation | Long range normal startup (-2f) and hitboxes |
| **08** | `BAL` | Balrog (Boxer) | `hit=371` | Hitbox | Headbutt / turnaround parameters |
| **09** | `SAG` | Sagat | `anim=375` | Animation | Far HP super cancel fix from EO |
| **12** | `CAM` | Cammy | `anim=384` | Animation | Frame recovery adjustments |
| **14** | `MOR` | Morrigan | `anim=390` | Animation | Frame data timing adjustments |
| **21** | `KIM` | Kim | `anim=411`, `hit=410` | Animation / Box | Air hang / dive parameters |
| **25** | `RUG` | Rugal | `hit=422` | Hitbox | God Press / Genocide Cutter box updates |
| **26** | `VIC` | Vice | `hit=425` | Hitbox | Grab collision adjustments |
| **33** | `DAN` | Dan | `anim=447`, `hit=446` | Animation / Box | Prevent unblockable ground throws |
| **35** | `EAG` | Eagle | `anim=453`, `hit=452` | Animation / Box | Canterbury / Oxford recovery |
| **36** | `MAK` | Maki | `anim=456` | Animation | Wall run and air recovery adjustments |
| **37** | `KSK` | Kyosuke | `anim=459`, `hit=458` | Animation / Box | Super cancel and shadow cut adjustments |
| **42** | `HIB` | Hibiki | `anim=474` | Animation | Beckoning slash parameters |
| **46** | `GOD` | God Rugal | `hit=485` | Hitbox | Boss hitbox updates |
| **47** | `ROL` | Rolento | `hit=488` | Hitbox | Steel rain / trip wire parameters |

### B. Shared / Stage / System Assets in AFS02 (17 entries)
- **Entries 6, 7, 8, 11**: UI/font and HUD textures (`magic` TIM2 / Meltw packs).
- **Entry 140**: System icon / select screen graphic.
- **Entries 193, 198, 201, 228, 232, 256, 260, 264, 283, 298**: 3D Clay model stage geometry and material descriptors.
- **Entries 492, 498, 513, 517**: High-index shared character sprite / effect sets.

> **Plugin Recommendation for Data**:  
> **100% of these 41 AFS02 entries can be loaded via the VFS overlay plugin system (`PORT_HOOK_VFS_RESOLVE`)**. The plugin simply places replacement files in an overlay directory (e.g. `plugins/cvs2_pro/assets/AFS02/`), mapping them into memory dynamically without patching the user's original disc image.

---

## 3. SLUS_202.46 Code & Embedded Data Modifications

The 16,062 differing bytes in `SLUS_202.46` are located across 36 contiguous clusters. They divide cleanly into **System Code Logic** and **Embedded Static Data Tables**.

### A. System Code Changes (HLE Hook / Patch Candidates)

| Region | Virtual Address Range | Target Symbol / Function | Bytes Diff | Gameplay Purpose |
|---|---|---|---|---|
| **1-2** | `0x00100460..0x001005D3` | `sceGsSetDefDispEnv` | 20 diffs | Progressive mode (480p) display environment setup |
| **3-7** | `0x001350D0..0x00135774` | `flInitialize` | 122 diffs | Display buffer configuration & progressive scan flags |
| **8** | `0x00141450..0x00141454` | `load_tex_stage` | 4 diffs | Stage texture memory offset adjustments |
| **9-12** | `0x0014ADCE..0x0014BAA8` | `shock_set`, `calc_main`, `atck_calc` | 40 diffs | Core attack damage calculator (5% adjustments for Zangief, Blanka, Vega, etc.) |
| **13-14** | `0x0014C970..0x0014C9BC` | `oshi_move` | 8 diffs | Left corner juggle exit prevention & P2 corner-taking glitch fix |
| **15-17** | `0x0014D740..0x0014DD0D` | `dm_die_ck` | 14 diffs | Damage resolution / KO meter gain suppression |
| **18** | `0x0016F31F..0x0016F320` | `dm09_spko_set` | 1 diff | Special KO trigger condition |
| **19-20** | `0x0026799C..0x002679E4` | `gc_init` | 2 diffs | Swaps Guard Crush values between P-Groove (80%->90%) and K-Groove (90%->80%) |
| **21** | `0x00271764..0x00271765` | `pl_escape_set` | 1 diff | Roll Canceling guard gauge cost (`addiu $v0, $zero, 9` instead of 3) |
| **22-23** | `0x002741C0..0x0027428C` | `blocking_ck` | 2 diffs | Tap parry window expansion: changes timer check from 5 to 7 frames (+2 active frames) |
| **24-25** | `0x00274530..0x00274604` | `pl_special_set` | 19 diffs | Special into Super cancellation rules (P Groove EO mechanic) |
| **26** | `0x002746AC..0x002746AD` | `pl_super_set` | 1 diff | Super cancel buffer window |
| **27** | `0x002987BC..0x002987C3` | `pl_oricom_ok_ck` | 2 diffs | Air activation check for A-Groove Custom Combo |
| **28** | `0x002BD48A..0x002BD4D4` | `CpSnd_pl_vo_Req` | 6 diffs | Character voice trigger adjustments |

### B. Static Data Tables in the ELF

| Region | Virtual Address Range | Symbol / Table | Diff Bytes | Content Description |
|---|---|---|---|---|
| **29** | `0x0037D300..0x0037D638` | `_sceCd_ncmdsdata` | 513 diffs | Disc sector layout / seek tables for patched AFS offsets |
| **30** | `0x003813D3` | `bg_color_tbl` | 1 diff | Stage background clear color tweak |
| **31** | `0x0039ADC0` | `player_name_init_tbl` | 1 diff | Name / text spelling fixes |
| **32** | `0x0039BA14..0x0039E115` | `cmdlist00` | 1,580 diffs | Move command input definition tables (RC window, input leniency) |
| **34** | `0x003D0068` | `anon_4403` | 2 diffs | Groove system constant adjustments |
| **35** | `0x003D05D0..0x003D05EF` | `sp_gauge_tbl` | 24 diffs | S-Groove charge rate increment and meter thresholds |
| **36** | `0x003D2AA8..0x003D6647` | `anon_247_003D2AA0` | 13,706 diffs | Move properties, damage values, and chip damage tables |

---

## 4. Architectural Recommendation: Modular Plugin Design

> **Superseded (TD-112, 2026-12-03):** `plugin.toml` and native plugin libraries were retired. Plugins are data only, with a `plugin.json` manifest (docs/plugins.md); a gameplay pack (P147) carries its tables and patches as data that the player applies through built-in hooks. The sketch below is kept for the RE addresses.

Using the versioned plugin ABI introduced in **P26** (`port/include/port_plugin.h`), Capcom vs SNK 2 Pro can be delivered entirely as a clean, non-destructive **Plugin** without modifying the user's vanilla disc files or requiring an ISO patcher:

1. **Manifest (`plugin.toml`)**:
   ```toml
   [plugin]
   id = "cvs2_pro"
   name = "Capcom vs SNK 2 Pro"
   version = "1.0.0"
   description = "CvS2 Pro balance, roll cancel integration, and bugfix backport"
   author = "CvS2 Community"

   [vfs]
   overlay = "assets"
   ```

2. **Data Assets (`assets/`)**:
   - The 41 modified AFS02 entries are extracted and placed under `plugins/cvs2_pro/assets/AFS02/`.
   - The VFS overlay hook intercepts `ADXF_OpenAfs(2, entry)` and supplies the Pro asset files.

3. **Code & Table Hooks (`cvs2_pro.so` / `cvs2_pro.dll`)**:
   - The plugin exports `port_plugin_init` and registers hooks into the HLE override dispatcher:
     - **Table Patching**: On load, copies the modified command lists (`0x39BA14`) and attack tables (`0x3D2AA8`) directly into guest memory.
     - **Function Overrides / Detours**:
       - Override `pl_oricom_ok_ck` (`0x298730`) to allow air Custom Combo activation.
       - Override `blocking_ck` (`0x2740F0`) for the +2f parry window.
       - Override `gc_init` (`0x267990`) to swap P and K groove guard meters.
       - Patch the roll cancel guard meter deduction in `pl_escape_set` (`0x271764`).
