# Mega Man X adaptive renderer: implementation and playtest history

## Release acceptance (2026-09-19)

The owner accepted the renderer after completing the remaining game through the
ending. Version 1.5.0 promotes it to the supported widescreen implementation and
removes the legacy 16:9 renderer selector. The playtest notes below are historical;
statements that owner acceptance is pending are superseded by this acceptance.

Integration keeps the current shared desktop host, including its save-state and
rewind menus. The compositor uses the native PPU raster and a separate surface
up to 1024 pixels wide, with the same destination geometry in SDL and OpenGL.
Game save chunk v3 preserves the shared host's execution state while recognizing
both historical v2 layouts: the adaptive playtest's 464-byte chunk and main's
chunk with appended execution/CHR data.

## Final owner playtest checklist (2026-09-19, twentieth batch)

- [x] F3: correct captive Zero's preview tiles and restore animated electricity.
- [x] F7: open the fortress barrier after Flame Mammoth's defeat.

Fixtures are frozen in `twentieth-saves`. Fresh captures verify Zero's preview,
the native actor/effect handoff, and X passing the opened barrier into the next
corridor. Owner acceptance and full-fight coverage remain pending.

## Previous owner playtest checklist (2026-09-19, nineteenth batch)

- [x] F2: hide Zero's stray ceiling pose during the fortress room approach.
- [x] F3: show Vile and captive Zero before the native encounter starts.
- [x] F5: preserve Penguin's ice colors in the fortress rematch.
- [x] F6: preserve Rangda Bangda's moving wall-end colors.

Fixtures are frozen in `nineteenth-saves`. Fresh captures cover the approach,
waiting poses and native actor handoff, an ice-ball attack, and moving/reopened
walls. The encounter reaches its initial dialogue with identical guest RAM to
the baseline. Full-fight progression and owner acceptance remain pending.

## Previous owner playtest checklist (2026-09-19, eighteenth batch)

- [x] F1: let Zero finish his fortress departure and release X's controls.
- [x] F2: retain adaptive width through the stage-exit fade, until fully black.
- [x] F7: correct the distant factory room palette before X drops into the shaft.
- [x] F8: preserve both factory rooms' palettes through the hallway approach.
- [x] F9: investigate Mammoth's entrance; retain native timing under the owner's
  explicit fallback because initialization also takes over X and the camera.

Fixtures are frozen in `eighteenth-saves`. Fresh captures cover Zero's departure
and subsequent player movement, the stage fade and weapon screen, and both
factory areas on load and after movement. Mammoth's awkward entrance remains
unchanged. Owner acceptance remains pending.

## Previous owner playtest checklist (2026-09-19, seventeenth batch)

- [x] F1: show Storm Eagle's flying platforms before X reaches native spawn range.
- [x] F2: retain adaptive width through the final teleport-out stage hold.
- [x] F4: give Flame Mammoth's distant entrance room its correct palette.

Fixtures are frozen in `seventeenth-saves`. Fresh captures cover initial platform
visibility, boarding-triggered motion, the final stage hold and weapon screen,
and movement across the entrance palette boundary in both directions. Owner
acceptance remains pending.

## Previous owner playtest checklist (2026-09-19, sixteenth batch)

- [x] F1: keep Storm Eagle's sky intact during Dr. Light's capsule dialogue.

The fixture is frozen in `sixteenth-saves`. Fresh captures verify the first
dialogue page, the next page, and the return to gameplay. Owner acceptance
remains pending.

## Previous owner playtest checklist (2026-09-19, fifteenth batch)

- [x] F1: preserve the left background and foreground rock colors while moving right.
- [x] F1: hide garbled side margins when opening the weapons menu with Start.

The fixture is frozen in `fifteenth-saves`. Fresh captures cover movement in
both directions, pause opening, the open menu, and return to adaptive gameplay.
Owner acceptance remains pending.

## Previous owner playtest checklist (2026-09-18, fourteenth batch)

- [x] F1: show Dr. Light inside the capsule during Sting Chameleon's dialogue.

The owner fixture is frozen in `fourteenth-saves`. Fresh captures verify the
hologram and dialogue portrait during typing and later dialogue pages. Owner
acceptance remains pending.

## Previous owner playtest checklist (2026-09-18, thirteenth batch)

- [x] F4: show Boomer Kuwanger's elevator platform throughout the adaptive view.
- [x] F5: restore the small green lift inside the tower, to X's left.

The owner restored F4 to the elevator entrance; F4/F5 are frozen together in
`thirteenth-restored-saves`. Fresh captures verify both fixes, including lift
movement and elevator boarding/ascent. Owner acceptance remains pending.

## Previous owner playtest checklist (2026-09-18, twelfth batch)

- [x] F1: preserve the serpent head's damage flash when firing immediately after load.
- [x] F1: repair the torn waterline/background on the left.
- [x] F2: keep both rooms' colors correct through the boss hallway approach.

Verified in isolated fresh-process captures and targeted tests; owner acceptance
of this batch remains pending. Evidence is recorded in the twelfth playtest below.

## Previous owner playtest checklist (2026-09-14, eleventh batch)

- [x] F1: show the E-Tank behind the grinder on a fresh launch and save load.
- [x] F2: show the health pickups above X throughout the adaptive range.
- [x] F3: prefill scenery during the vertical drop instead of popping it in.
- [x] F3: keep the grinder visible as it moves away from X.
- [x] F5: preserve Armored Armadillo's damage flashing.
- [x] F6: pillarbox the weapons pause menu to hide garbled side margins.
- [x] New F2: render the complete Launch Octopus boat.
- [x] F9: prevent the next submerged enemy from poking through early.
- [x] F10: keep underwater scenery stable while walking left and right.

Implemented and verified against isolated saves and targeted regressions below.
These checks are not owner acceptance or full-game qualification.

## Previous owner playtest checklist (tenth batch)

- [x] F1: preserve left terrain while the submarine waits underground.
- [x] F1: prevent the right-hand container from duplicating during that wait.
- [x] Verify both remain correct through the submarine's emergence.

The transition captures and regression test pass; the owner confirmed this fix.

## Previous owner playtest checklist (ninth batch)

- [x] F3: fill the remaining missing area farther out in Storm Eagle.
- [x] F4: extend the water tint across the entire adaptive view.
- [x] F5: keep the buried enemy hidden until its original emergence.

Implemented and verified with the current save fixtures; owner acceptance is
pending. Publication is limited to adaptive widescreen work in this game.

## Draft integration status

The spike is built and tested against its existing dependency pins. It has no
snesrecomp source changes; unrelated runtime, audio, and benchmark work in
other checkouts is outside this draft.

Remote `main` advanced to `91be5ad` during the spike and adopted the shared
desktop host. A read-only merge check found conflicts in `CMakeLists.txt`,
`src/main.c`, `src/mmx_rtl.c`, and the now-removed local `src/opengl.c`.
Before merging this draft, port the custom frame capture, native PPU setup,
1024-pixel presentation capacity, and destination aspect handling into that
host architecture. The draft retains the tested host until that work is done.

The two branches also independently assigned game save chunk version 2 to
different layouts: this spike marks the streaker migration in the existing
464-byte chunk, while main appends execution and CHR-binding state. Integration
must distinguish both formats and test migration with copies of existing saves.
Do not infer cross-branch save compatibility from the matching version number.

## Previous owner playtest checklist (eighth batch)

- [x] F1: replace parked streakers with moving entrances that retain room timing.
- [x] F3: prefill Storm Eagle's background so arrival has no blue gaps.
- [x] F3: show the chain platforms throughout the adaptive view.

These three fixes have capture/test evidence below; owner playtest acceptance
is still pending.

## Previous owner playtest checklist (seventh batch)

- [x] F5: keep restored streaker/light visuals, but prevent attacks outside their room before entry.
- [x] F6: preserve Spark Mandrill's ice covering when Shotgun Ice freezes him.

## Previous owner playtest checklist (sixth batch)

- [x] Restore streaker visibility outside the native view; remove mid-screen spawn regression.
- [x] Keep the Heart Tank's colors correct near the wide-view edge.
- [x] F10: defer Spark Mandrill until arena entry, with shared handling for all bosses.

## Previous owner playtest checklist (fifth batch)

- [x] F2: Chill Penguin's ice breath and other abilities use the wrong colors.
- [x] F5: streaking enemies activate outside their designated room.
- [x] F6: incoming streaking enemies have malformed or missing light beams.
- [x] F7: the next room's enemy bubble is visible outside its room bounds.
- [x] F9: the heart pickup only appears at the native 4:3 edge.
- [x] F10: an enemy underneath X causes damage while invisible.

## Previous owner playtest checklist (fourth batch)

- [x] F1: outdoor pillar uses inverted colors before approach.
- [x] F1: Ride Armor briefly flickers to the wrong palette.
- [x] F2: preserve Adaptive width throughout death and respawn.
- [x] F3: show each boss door in the wide view without duplicate columns.
- [x] F4: Chill Penguin must wait until X enters the room through the second door.

## Previous owner playtest checklist (third batch)

- [x] F1: foreground building CHR is scrambled until X moves right.
- [x] F2: foreground building palettes change correct/wrong/correct on approach.
- [x] Reported F4 (save4): parked traffic/foreground palettes change behind X.
- [x] F8 (save7): Vile dialogue repeats into a black area in the left margin.
- [x] F9 (save8): pillarbox the password screen instead of expanding stale maps.
- [x] F7: flying enemy completes its approach/exit before X can engage it.
- [x] New F3: Ride Armor is absent on approach, but appears after death/respawn.

Track each fix and its validation here. Keep source saves unchanged, sprite
capacity opt-in, and all code on `codex/mmx-custom-renderer-spike`.
Checked means implemented and validated against the captured/simulated cases
below; the next owner playtest remains the acceptance check.

Branch: `codex/mmx-custom-renderer-spike`, based on `bbaf743`.
Tracking: central Beads `beads-8wg.1.21`.

The Super Metroid approach works for MMX's Mode-1 stage rendering. This branch
contains a playable prototype, with the old renderer still selectable for
comparison. It is not yet qualified to replace the released renderer.

## Run the prototype

From this worktree on Matthew's Windows machine:

```powershell
.\tools\run_custom_renderer.ps1
```

The launcher opens with a separate `build-custom/playtest` data directory.
On first use, the script enables the widescreen mod with the custom renderer,
Adaptive aspect, and edge-anchored HUD. Choose a ROM in the launcher, or pass
`-DirectRomPath <rom>` to boot directly. Settings, ROM selection and saves in
the original checkout are not used. Existing playtest selections are preserved.
The script supplies the MinGW runtime DLL search path; launching the bare EXE
without those DLLs on PATH may fail.

The widescreen mod offers Custom/Legacy renderer, Adaptive/16:9/21:9/32:9,
and edge/native HUD anchors. Disable the mod for stock rendering. The custom
aspect option controls presentation independently of the legacy Display aspect
setting. Fixed ratios letterbox as needed; Adaptive follows the window.

`Expanded sprite capacity` is a separate, experimental option, **off by
default**. It draws up to 2,048 pieces from the game's submitted draw queues
when the retail OAM writer runs out of slots. It applies only to the custom
renderer. Enemy allocation and behavior still run through the guest game.

Logical widths are 342, 448 and 682 pixels for 16:9, 21:9 and 32:9. Adaptive
is bounded from 4:3 to a 1024-pixel host surface (approximately 5.33:1), with
even-pixel rounding. This is a host allocation limit, not the shared PPU limit.
Gameplay simulation and presentation remain at the existing cadence; this
spike does not add Super Metroid's frame interpolation feature.

## Architecture

`src/mmx_renderer.c` adapts the Mode-1 pixel decoder/compositor design from
SuperMetroidRecomp's `src/sm_renderer.c`. The shared PPU stays at 256 pixels,
with `g_ws_active=false` and zero extra space. No shadow tilemap, periodic-fold
cache, widened PPU buffer, or margin line enhancer participates in custom
composition. The common presentation helper only copies pixels and preserves
frame-dump diagnostics.

The existing raster pass still executes once per simulated frame, retaining
MMX's IRQ/HDMA ordering. Each visible line captures registers, palette, VRAM
and OAM. The host compositor reads those snapshots without running guest code
or writing guest memory. Native terrain samples use captured VRAM; wider BG1
and BG2 samples use MMX's retained level maps and ROM metatile definitions.
BG1 uses the full camera plus raster scroll phase. BG2 uses the streamer's
retained coordinates. Stage edges reflect terrain. Storm Eagle's airport sky
also uses the retained map, reflecting the airport panorama's painted edge
where a wider view exceeds that band. Launch Octopus's buried submarine mask
follows the live entrance controller instead of a fixed camera interval.

The generated D76A hook records actual metasprite drawing data before native
clipping. It neither widens the native OAM emission gate nor alters CPU state.
Signed host coordinates distinguish a sprite at +300 from one at -212; the
512-pixel OAM wrap ambiguity therefore does not constrain the view. Pieces
are latched before the next NMI publishes the corresponding OAM. Stage changes,
resets and state loads invalidate host observations. Recorded pieces now draw
their complete footprints, including the column at native X=255 rejected by
the retail writer. Native OAM supplies HUD and other uncaptured submissions.
Full host Y coordinates also avoid the native eight-bit wrap ambiguity.

`src/mmx_render_assets.c` resolves live animation sets to the ROM's compressed
graphics and section resource tables. For an unambiguous enemy resource whose
live tile or palette binding is stale, the compositor uses private decoded
CHR and the resource's palette. Current bindings retain live VRAM and palette
effects. This covers child animation pieces as well as the parent; it does
not draw a fixed preview icon or advance guest DMA. Unknown or ambiguous
resources keep the existing live-art path.

The optional capacity extension observes D6A7's first object handoff before
OAM exhaustion. It reads the same six priority queues, the three weapon
objects, and X, in D56F's order. The default still uses only actual D76A
observations. Both paths share the existing relational crusher-child tile
repair. Neither path adds guest objects or writes guest OAM.

HUD selection preserves MMX's first-16-slot reserve and signature-checked
boss-health runs. The custom compositor relocates those sprites before layer
composition, leaving their native positions free of duplicates. Door handling
uses the existing structural three-metatile signature, requires an adjacent
mate, and retains the column facing the current room while replacing only
its duplicate in host margins. Native scripted doors retain live PPU output.

Gameplay widening remains separate from drawing. Existing enemy, projectile,
traffic and helicopter hooks use the custom view's rounded margin. Spawn
anchors retain 32 pixels of lead beyond that margin. Boss encounter families
and kinds 0–2 (except Heart Tanks and Highway traffic) keep their native scan, with independent
cursors. Vile's protected interval starts earlier when necessary to stop the
larger custom lookahead from reaching the allocation-sensitive room first.
Early guest graphics/stage streaming remains disabled in custom mode.
The Highway bee controller now belongs to the native scan because its
initialization starts the arena camera push. Once that boundary is reached,
its vertical descent receives widescreen lead independently of the lock.
The extra background view projects ROM-authored palette transitions separately
from guest CGRAM, including Highway's half-speed BG2 parallax.

## F1–F4 playtest repairs, 2026-09-14

The owner's four compatible saves are reproduced in the ignored validation
directories; source saves are unchanged. F1's turtle and F3's bee were alive
with stale graphics bindings. F2's turtle retained a palette selection from
an earlier resource allocation. F4 exposed buildings before the camera's
`$0850` palette transition. These were resource and timing problems; the
captured frames did not exhaust the retail submission budget.

- F1 and F3 now draw their live animated enemies using ROM-backed resources.
  F2's turtle uses the correct palette. F4's newly visible buildings use the
  projected palette in both 21:9 and 32:9 captures.
- All four saves pass live/offline agreement at 16:9, 21:9, 32:9 and Adaptive.
  Final runs: `mmx-render-flg1e69q`, `mmx-render-0ppkaq4_`,
  `mmx-render-zckr30vq`, and `mmx-render-p4u4iklh`, respectively.
- `mmx-render-5wytay_g` repeats all four at 32:9 with expanded capacity on.
  Its guest RAM and output images equal the capacity-off run, and all expanded
  queue entries match the observed submissions in order. A synthetic test
  with 200 submitted pieces confirms that the additional 88 pieces appear
  only when the option is enabled; the available 112 gameplay slots remain
  the cutoff when it is disabled.
- The first controlled bee-boundary test (`mmx-render-ks0qm66s`) uses copies of F3
  with the bee put in waiting state and X placed on either side of the native
  distance threshold. At a distance of 160 it stays in state 2; at 96 it enters
  descent state 4, even with a 32:9 view. This is a boundary test, not a claim
  that a complete F4-to-bee route was played through. The simple walk script
  fell into the intervening gap before reaching the encounter.
  This distance-only fix is superseded by the encounter correction below.
- Expanded-capacity regression samples cover Chill Penguin, Highway, the
  Chill door, and the previously healthy Vile fight (`mmx-render-87xxty6j`,
  `mmx-render-c67u9alu`, `mmx-render-l7pb3jrn`). Mod-off and Legacy still produce
  stock and legacy surface widths even if the new option is stored as on
  (`mmx-render-1sjvrm3w`, `mmx-render-9b3kwxet`).

Capture format 2 records animation/resource identity and optional complete
submissions. The replay tool checks the unmodified compositor against native
PPU pixels first, then reports `repaired_native_pixels` separately. Correcting
an invisible native-area enemy intentionally changes those pixels. Raw oracle
agreement by itself never establishes that a guest graphics binding is valid.
(Retired 2026-11-28; use a Gameplay Diagnostics recording instead.)
`MMX_RENDER_OBJECT_TRACE=<csv path>` optionally recorded Highway bee, Chill
Penguin boss/flyer, and Ride Armor states with player/enemy positions. It logs
transitions and periodic samples while those objects are alive.

## Second playtest: arena push, descent and propellers

The owner's new F1/F2 saves exposed two separate gates. `82:B8E6` saves the
camera limits at object offsets `$3B`/`$31`, then locks both limits to
`objectX-$F0` immediately. Allocating this controller in the margin therefore
started a two-pixel-per-frame camera push early. `82:B964` separately waits
for the player-distance threshold before descending. Restoring only that
second threshold made the bee late without fixing the premature camera push.

Highway kind-3/id-`$22` now initializes in the native scan, like the existing
Thunder Slimer exception. For the first bee at `$0AF4`, the native scan reaches
its 32-pixel column when the camera reaches `$09E0`. After that boundary, the
descent uses the visible margin plus the existing 32-pixel lead. Older spike
saves with a waiting bee and its exact premature lock recover the saved
camera limits until the same native boundary. This recovery does not write
player/camera positions or unwind an encounter that has already started.

The rotor is effect id `$1F`, animation `$36`, with a Bee Blader parent. Its
`82:F486` initialization clears the tile base and OBJ page bit: it uses
permanent page-zero graphics and borrows only resource `$2D`'s palette.
Renderer repair now recognizes that relationship, retains the live rotor
animation/CHR, and supplies the missing palette. Substituting the body's
graphics would be incorrect. Correct current bindings retain live colors.
This repair works with expanded sprite capacity off; that option stays off
by default.

Validation artifacts under `build-custom/validation`:

- `mmx-render-iknia7ot` confirms new F1's saved arena lock is released and F2
  begins descent on the first loaded frame at 32:9. Final rotor verification
  uses `mmx-render-z4kmde74` (capacity off) and `mmx-render-9a6ex5ri` (on),
  with all three F1/F2/old-F3 samples passing the
  raw native pixel oracle and live/replay agreement; expanded queues match
  the observed submissions in order.
- A copied, controlled F2 fixture removes only the already allocated bee,
  its rotor and its own event flag, restores the saved camera limits, and
  places X/camera just before the spawn column. `mmx-render-3fnlazqz` shows
  no bee before entry. `mmx-render-qvv_l50q` and `mmx-render-99u5_xvh` show
  allocation at camera `$09E0` in both 32:9 and 16:9, then lock and descent.
  These are boundary checks, not a complete Highway playthrough.
- F2 walking samples pass at 16:9, 21:9 and Adaptive in
  `mmx-render-6x4patdu`, `mmx-render-pl7kv8ec`, `mmx-render-ul6vxykl`.
  At 16:9 descent starts after 26 pixels of movement from this manually
  positioned save, instead of the previous 105-pixel wait.
- All three CTests pass. Added checks cover the exact camera-lock boundary,
  recovery without moving X, preserving active encounters, and drawing a
  rotor from live CHR with the borrowed palette. Strict C warnings pass.
- The final executable also passes the Chill door snapshots
  (`mmx-render-fbbwthcq`) and mod-off isolation (`mmx-render-qq6l14m5`).

The existing checkpoint is `384a5fe` on `codex/mmx-custom-renderer-spike`.
All follow-up work remains on that branch; no main/master merge is intended.

## Third playtest: seven-item burndown

Background resources now belong to individual world columns, replacing the
earlier per-side palette substitution. Highway kind-2 events `$16`/`$17`
select the private CHR/palette phase. BG1 uses its world position; Highway's
half-speed BG2 projects that position back into the event coordinate system.
Only the groups/tiles owned by those transfers are replaced. The native
256-pixel background continues to use captured PPU data. Other stages retained
their live resources in this batch; Chill's foreground palette ownership is
added in the fourth batch below.

The private resources remain authoritative in the margins even when RAM says
the requested phase is current: RAM changes before DMA finishes. A moving F1
capture exposed that one-frame gap and now stays correct across it.

Stage BG3 is screen-space dialogue and is clipped to the native view. In the
Highway end arena, BG2 columns before `$A00` are authored as empty at the new
vertical scroll. Extending the arena sky edge fills that exposed region.
The password screen is identified by game scene `$D3=$0A`; `$D1/$D2` alone
incorrectly identified it as gameplay. Non-stage scenes use the centered
stock frame with black side bars, including native HUD/menu placement.

The pink flyer (enemy `$36`, `$83:DF71`) previously abandoned its approach
after traveling 160 pixels from spawn. Its custom-renderer leash now adds the
visible margin, allowing it to enter its original attack states. Ride Armor's
dedicated `$83:8948` horizontal lifetime check and `$82:808F` presentation check
now include that margin. The vertical lifetime limit is unchanged. These new
hooks retain their original limits with no custom margin or in Legacy mode.

The provided F3 already contained an armor initialized and erased before its
first animation/physics update. A state-load compatibility fix recognizes
only the untouched Chill Penguin spawn signature (position `$1220,$0390`,
full health, initial frame/collision data, empty slot, X before the spawn).
It resumes the guest initialization once the armor is within both lifetime
axes. Used, moved, animated, or damaged armor does not qualify. Its animation
`$4A` is separately mapped to resource `$49`; the enemy table only maps the
pilot, so the usable armor also needed private art before that resource loads.

Evidence in `build-custom/validation`:

- `mmx-render-ja_um420`: F1/F2/traffic/F8/F9 moving samples at maximum Adaptive
  width. F1 reaches player `$12C3` with the new CHR phase selected; its distant
  towers stay intact. Traffic remains blue behind X. F8 has one dialogue box
  with continuous sky in the left margin; F9 is pillarboxed.
- `mmx-render-gpgc8yab`: F7 normal approach, then waiting. The first flyer
  reaches attack state 4 at frame 269 with a 60-pixel X separation, progresses
  through states 6/8/10, and the second reaches state 4 at frame 400. Neither
  prematurely takes the retreat state 12 before engagement.
- `mmx-render-aku6oz5o`: original new F3, with scripted movement/jumps. Armor
  revives at the expanded lifetime boundary, remains alive through approach,
  and is visible with its green/yellow art after 620 frames. This validates
  appearance and persistence; the script did not mount the armor.
- `mmx-render-2e7_20hc`: F3/F7 with expanded capacity enabled. The option is
  recorded as on, submission prefixes match, and sprites render correctly.
  The other samples use the default off setting.
- `mmx-render-aobkpvx9`: existing Chill door fixtures still pass at maximum
  width. `mmx-render-04v2ovzj` and `mmx-render-m_ssjbe8` confirm Mod Off and
  Legacy retain their respective renderers and surface widths.
- Each custom capture is replayed at 4:3, 16:9, 21:9, 32:9, and maximum
  Adaptive width. All raw native pixel oracles pass; live output equals replay
  at the configured ratio. Visual inspection is separate from that oracle.
- All three CTests and strict C warnings pass. Regression cases cover world
  resource ownership through pending DMA, dialogue/arena sky, password bars,
  both armor cull edges, untouched-save recovery exclusions, and dedicated
  armor art. The injector verifies one flyer hook and one armor lifetime hook.

Source saves are unchanged. All seven reports have fixes and evidence; broader
full-game qualification and owner acceptance remain open before retiring Legacy.

## Fourth playtest: palettes, death/arrival and Chill doors

The five current reports are fixed on the same branch. The owner's updated
F1-F4 saves were copied to `build-custom/fourth-saves` for reproducible runs.

Chill's kind-2 `$17` event at world X `$1021` assigns foreground palettes to
the cave/outdoor sides. The first event's high nibble establishes phase 1 on
the cave side, rather than assuming phase 0. The compositor projects the
owned BG1 palette groups into the margins. BG2 keeps its live palette because
the sky also changes with elevation; Chill's CHR remains live for the same
reason. The distant outdoor pillar now stays cyan before and after approach.

The usable armor's section binding advances before CGRAM receives its new
palette. Its exact old cave palette (resource `$4A`) is recognized in the
captured OBJ colors and replaced with armor resource `$49` during that gap.
Arbitrary live damage/flash palettes are not treated as a pending transfer.

Stage dispatch `$80:997B` keeps the world active in `$D3` states `$00`, `$02`,
`$04`, `$06` and `$08`. Those states now retain the selected width through
level arrival, READY, death and stage clear. Password state `$0A` remains
pillarboxed. During death, an exact saturating RGB transform inferred from
captured CGRAM also applies the white fade to private margin resources.

Door deduplication previously removed both columns of a distant closed pair.
It now keeps the column facing the camera's room, suppressing only the mate.
Opening/closing still follows the guest's live tilemap edits. Chill Penguin's
kind-3/id-`$02` allocation belongs to the native scan so the wider lookahead
cannot start the encounter from the hallway.

Evidence under `build-custom/validation`:

- `mmx-render-gl5p7yv5` captures the corrected distant F1 pillar;
  `mmx-render-foii88zg` captures F1 at frame 170 during the actual pending
  armor palette transfer. The armor remains green/yellow. The input harness
  now accepts button chords such as `right+b` to traverse the cave exit.
- `mmx-render-bsrahrce` captures F3/F4 with both distant doors present as
  single columns and a continuous, correctly colored sky.
- `mmx-render-883h206u` reaches frame 550 of F4's rightward traversal: X is
  still in the hallway and no Penguin object exists. The full 1,000-frame
  run `mmx-render-qhrk63h_` first allocates Penguin at frame 605, player X
  `$1E0C`, after crossing the second-door boundary `$1E00`; its introduction
  advances to state 2 at frame 781. This verifies entry, not boss defeat.
- `mmx-render-upregn_g` verifies the full-width death flash at frame 220.
  `mmx-render-mfll_eq3` and `mmx-render-brf3c59i` sample level setup/black
  transition and the full-width READY scene at frames 330 and 450.
- `mmx-render-j_s_x1p9` confirms F9's password screen stays pillarboxed with
  expanded sprite capacity enabled. The current F1-F4 checks use capacity
  off; that remains the default.
- All custom captures replay at 4:3, 16:9, 21:9, 32:9 and maximum Adaptive
  width with zero raw native pixel differences. Live maximum-width output
  matches replay. All three CTests and strict C warnings pass, including
  new tests for scene ownership, both door-facing directions, palette phases,
  exact pending armor colors, death fades and Penguin event ownership.

## Fifth playtest: six-item burndown

The owner's updated F2/F5/F6/F7/F9/F10 saves are copied under
`build-custom/fifth-saves`. These fixes remain on the isolated spike branch.

- Penguin's `$81:BCAA` breath setup combines body resource `$61` CHR with
  ice resource `$62` colors. Animation `$67` alone therefore cannot identify
  its palette. Projectile id `$1A` now resolves that mixed binding; its
  statue animation `$68` resolves resource `$62`. Current bindings retain
  their live colors. The body and other effect identities keep their own art.
- Enemy `$0D` explicitly chooses tile offsets 0/8 at `$88:8F42` and changes
  palette bits during its states. When resource `$07` is current, those live
  variants are preserved. Substituting raw tiles from the generic resource
  had erased F10's submitted, collidable enemy.
- This batch moved Spark's streaker/controller `$37` to the native scan;
  the sixth batch below reverses that change after the owner's pop-in report.
  Its color window is composed independently in
  signed host coordinates using the rounded ROM profile at `$86:D136`.
  This removes the native generator's 0/255 clamp and offscreen entrance
  delay. Two lights, opposite directions, and shrinking exit beams retain
  their separate state. The guest's HDMA tables and PPU remain unchanged.
- Spark BG2 mode `$0C` is the Thunder Slimer actor surface. It keeps its
  native arena rendering; retained actor staging tiles are no longer decoded
  as scrolling terrain in the margins. F7's two stray bubbles were these
  background tiles, not active enemy/projectile objects.
- Heart Tanks (kind 0/id `$0B`) are allowed in the wide scan. A collectible-only
  pass catches up columns already exposed by a loaded save at the next
  camera-column scan, using the original guest allocator and pickup flags.
  Its existing widened lifetime/presentation path then shows the live heart.
  This scan excludes enemies and scripted room events. It does not implement
  general enemy activation after a sudden resize.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-r4gmm3dl` | F2 blue breath/statues, F7 no stray bubbles, F10 visible enemy; expanded capacity on |
| `mmx-render-r2bkvrsc` | F5 held right to frame 550, camera `$0416`: no streaker allocated |
| `mmx-render-2wy0kwwj` | Same F5 route to frame 700, camera `$04F3`: first streaker active near its room |
| `mmx-render-0xwxjpqs` | F6 moved/jumped right to frame 260: a newly spawned streaker and its continuous wide light; expanded capacity on |
| `mmx-render-fj2vzq0_` | F9 frame 64: heart at world `$15D6` appears around screen X 438, beyond the native edge |
| `mmx-render-atipiy5l` | F9 repeated scans through frame 200 retain exactly one heart |
| `mmx-render-h8o6lw26` | Copied F9 with only collected flag `$1F9C` bit `$40` set: zero hearts after the same route |
| `mmx-render-c52jjbzj`, `mmx-render-n697lhi4` | Mod Off and Legacy still select their stock/legacy output paths |

All custom captures pass the raw native oracle and live/replay agreement,
with replays at 4:3, 16:9, 21:9, 32:9 and maximum Adaptive width. F2/F10 now
have zero repaired-native pixels in their supplied frames: preserving the
correct native binding removes the bad substitution. Signed light projection
can intentionally differ from the clamped/delayed native color window.

All three CTests and strict C warnings pass. Added tests cover mixed Penguin
resources, preserving enemy `$0D` variants, room/collectible record ownership,
offscreen rounded lights in both directions and together, and actor-layer
clipping without changing native BG2. These checks do not claim a complete
stage playthrough or mid-boss defeat. Source saves remain unchanged; expanded
sprite capacity remains off by default.

## Sixth playtest: shared boss timing and edge visibility

The current F5/F6/F9/F10 saves are copied under `build-custom/sixth-saves`.
The new F10 is Spark Mandrill's double-door approach, not the older invisible
enemy fixture. All three reported items are implemented and replay-validated.

- Boss ownership now uses one stage-independent encounter classification.
  The eight Mavericks and Bospider share initialization guard `$84:AADD`;
  Rangda Bangda, D-Rex and Sigma/Velguarder use dedicated intro controllers.
  Those families, plus Bee Blader and Thunder Slimer, belong to the
  original native event scan. Independent scan cursors preserve each authored
  entry boundary without a door-coordinate or per-stage boss exception.
  Fortress rematches use the same IDs and therefore the same rule. Child
  effects and ordinary enemies retain their existing allocation paths.
  Vile's existing protected cutscene interval remains in place.
- Streaker `$37` is an ordinary wide-spawned enemy again. At maximum width,
  F5's first streaker allocates at frame 314, camera 832, enemy X 1526:
  694 pixels from the native left edge, beyond the visible right edge of 640.
  This restores early visibility instead of popping into the middle. The
  existing host light composition remains in place.
- `$81:E99D` binds Heart Tank collectible `$0B` directly to resource `$36`.
  Its animation `$38` is absent from the enemy resource table. The explicit
  collectible lookup now supplies its own art/colors when its old palette
  slot is reused by a neighboring section, and retains current live bindings.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-8r8za99a` | F10 held right through frame 980: Spark allocates at frame 596 with X `$1D0C`, past the second door at `$1D00`; intro state 2 begins at frame 772 |
| `mmx-render-dr2swwfd` | Mod-off run of the same F10 input: frame-980 RGB output exactly matches the fixed capture's native 256-pixel replay |
| `mmx-render-_n4r81u1` | Chill Penguin still allocates at frame 605 with X `$1E0C`, past its second door at `$1E00` |
| `mmx-render-0a1z4crt` | F5 early streaker allocation and movement through frame 550; capacity off |
| `mmx-render-iuhr8rxk` | F6 widened allocation/render replay with expanded capacity on |
| `mmx-render-bj16ivma`, `mmx-render-_rm0sfm_` | F9 backs away from resource section 5 into section 4; heart remains pink near X 600 while its old live palette slot contains unrelated blue/green colors |

All custom snapshots pass the raw native oracle, all five aspect replays and
live/replay agreement. All three CTests and strict C warnings pass. Tests cover
every classified encounter in every stage, streaker ownership and the Heart
Tank's dedicated collectible pool/resource lookup. Expanded capacity remains
opt-in and off by default. The boss family coverage is verified against ROM
initializers and policy tests; actual arena-entry replays cover Spark Mandrill
and Chill Penguin. The owner's third-boss playtest and remaining full-stage
qualification are still needed before replacing the released renderer.

## Seventh playtest: streaker activation and Spark's ice coat

The eighth batch below supersedes this batch's parked-streaker movement rule.

The owner accepted the restored streaker/light rendering but reported that
F5 still attacks outside the room. The updated F6 is now the Spark Mandrill
fight with Shotgun Ice equipped. Immutable copies are in `seventh-saves`.

- Streakers still allocate beyond the wide edge and render their live art.
  Only their `$87:A597` horizontal movement waits: until the native scan
  reaches the authored 32-pixel spawn column, they stay at the room position.
  Animation, drawing, collisions and light composition continue. Launched,
  fading or killed actors are never held, and no host-only latch is needed
  for saves. The hook is custom-renderer-only, injected at one verified site,
  with an explicit CMake dependency so the first build recompiles that bank.
- Spark's `$88:A25E` freeze state selects palette bits `$0A`; thawing returns
  them to `$08`. His ice chips share animation `$91` and its alternate palette.
  When resource `$8A` is resident, those authored bindings now retain live
  colors instead of being replaced with the default orange body palette.
  Nonresident resources still use the private asset repair path.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-oz5fhi4i` | F5 frame 550: first streaker remains visible at authored X `$05F6`; second waits at `$065D`, neither has crossed into the preceding corridor |
| `mmx-render-b1germvu` | F5 through frame 740: first stays at X 1526 through frame 672/camera 1226, then moves at frame 688/camera 1249 after native column threshold `$04E0`; second still waits |
| `mmx-render-1v5jrj1d` | F5 32:9 with expanded capacity on: launched actor and wide light remain visible at room entry |
| `mmx-render-7q625nmn` | F6 Shotgun Ice frame 90: frozen state `04/0A/04`, blue ice coat, live/replay and native RGB match; capacity off |
| `mmx-render-58i8ods7` | F6 frame 145: thaw state `04/0A/08`, normal body colors plus pale ice chips, native RGB match; capacity on |

All three CTests, strict C warnings and injector drift checks pass. Replays
cover 4:3, 16:9, 21:9, 32:9 and maximum Adaptive width. The raw native oracle
passes for every sample; Spark's corrected freeze/thaw frames also match the
native image after asset repair. The existing wide light can intentionally
alter native color-window pixels near entry. Capacity remains opt-in/off by
default, saves are preserved, and all work remains on the spike branch.

## Eighth playtest: moving entrances and Storm Eagle prefill

Current F1 contains parked streakers saved by the seventh build. Current F3
is Storm Eagle's arrival. Immutable source copies are in `eighth-saves`.

- Streaker `$37` uses the original event column to start its encounter. The
  initialization hook at `$87:A590`, after orientation and before drawing,
  moves its starting point one wide margin plus 32 pixels toward its entrance
  side. Its original six-pixel flight runs continuously; the accepted wide
  light composition is unchanged. The old movement-skip hook is removed,
  including when applying overrides to an existing generated tree. The legacy
  renderer retains its earlier event ownership.
- Old parked saves release only untouched, healthy, unstarted streakers whose
  position matches their original event and remains ahead of the native scan.
  The original event flag and light-window ownership are released together.
  Game chunk version 2 distinguishes newly saved moving entrances; version 1
  still loads, with the same 464-byte layout. Moving, damaged and fading actors
  are excluded from the repair.
- Storm's BG2 exception was wrapping a partially filled native tilemap. The
  complete retained screen/metatile map already contains the mountain and road
  art, so margins now use it during arrival as well as subsequent scrolling.
- The chain's ten platforms come from `$81:FAC5`, rather than ordinary enemy
  records. Only Storm's kind-2/id-4 parameter-3/4 create/remove switches widen
  their horizontal interval. Initial loads inside that interval catch up via
  the original idempotent allocator. Movement and ride collisions remain the
  original routines; camera, resource and other mechanism switches stay native.

Evidence under `build-custom/validation` (all runs use capacity off unless
explicitly noted):

| Run | Verification |
| --- | --- |
| `mmx-render-iqjeja5z` | F3 frame 300, camera 0: mountains/road prefilled across maximum Adaptive; ten live chain platforms, including visible pieces beyond 4:3 |
| `mmx-render-oqsgfycs` | F1 held right to frame 190, camera 1219: no parked actors or premature streaker |
| `mmx-render-2gj4hio1` | F1 frame 225: first entrance visible at the wide edge; allocation at frame 210/camera 1248, initialized world X 1942 at frame 211 |
| `mmx-render-sqyydwhe` | F1 frame 245: X 1864 to 1768 over 16 frames confirms uninterrupted original flight speed; light visible |
| `mmx-render-agvtge_m` | Same F1 entrance at live 32:9 |
| `mmx-render-d1xatpnq` | Live 16:9 F1 remains free of parked enemies while stationary; F3 background prefilled |
| `mmx-render-1ker7w9r` | F3 approach with capacity on: still ten moving platforms, no duplicate allocation; scripted jump misses the platform and reaches death with full wide output |
| `mmx-render-de8pulv_` | Spark's Shotgun Ice freeze regression: blue ice coat retained |
| `mmx-render-38invqko` / `mmx-render-2wyyw8g1` | Final executable: maximum Adaptive Storm prefill/platforms and live 21:9 streaker entrance |
| `mmx-render-c5nfcolc` / `mmx-render-fual82y9` | Final executable: mod disabled gives native 256 output; legacy gives its existing 342 output, with no custom capture |

The three CTests pass, including background prefill from empty native margin
tiles, both entrance directions across margins, parked-save exclusions and
isolated platform switches. Injector counts and strict renderer/policy warnings
pass. Each capture is replayed at all five aspect settings with zero raw native
oracle differences; live presentation matches its corresponding replay.
These are targeted captures, not a completed airport or full-game playthrough.

## Ninth playtest: distant panorama, water and buried entrance

Current F3/F4/F5 were copied to `ninth-saves` without modifying the originals.
The fixes are presentation-only; event allocation, physics and triggers keep
the eighth build's behavior.

- Storm's retained panorama is only 640 pixels wide, ending halfway through
  its third screen. The farther cells contain intentional holes and other
  mechanism data. During the airport's existing sky phase, the renderer finds
  the painted band's end from its top row and reflects that edge into farther
  margins. This continues the mountains and road without reading empty cells;
  native pixels and other background phases retain their original sources.
- Launch Octopus uses BG3 for a water filter, blended over the world on the
  subscreen. The dialogue clipping rule had removed this layer in the margins.
  That stage's active water blend now extends BG3 across the view with its
  existing vertical scroll, waterline and half-color math. Other stage overlays
  remain bounded, including Vile's dialogue.
- The large buried submarine is baked into BG1, not an ordinary visible sprite.
  Its live `$21` entrance controller identifies buried variants and the start
  of the rise. Before emergence, only its source-art rectangle is replaced
  with the preceding empty water screen; the vertical bounds come from the
  ROM's `$86:CBEC`/`CBF2` tables. This replaces the old `$0A70..$0AC0` camera
  exception, which missed larger margins. The original raster-IRQ rise and
  active enemy rendering take over at their original states.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-0saxk8o_` | Baseline: all three reports reproduced from the updated F3/F4/F5 saves |
| `mmx-render-9fifz_tn` | Fixed live maximum Adaptive: F3 far-right gap filled with panorama; F4 full-width waterline/tint; F5 buried body hidden |
| `mmx-render-qxdco6rh` | F5 held right to frame 140: submarine beginning to rise from the ground at the native trigger |
| `mmx-render-tvrkx6yy` | Same route through frame 230: emerged enemy and its parts visible, without changing guest entrance timing |

All three CTests and strict C warnings pass. Added renderer tests cover a gap
beyond the panorama's 640-pixel end, its reflection and phase exclusion, water
color blending across both seams and above the waterline, bounded non-water
overlays, and hidden/rising/active/surface submarine states. The capture harness
replays every sample at 4:3, 16:9, 21:9, 32:9 and maximum Adaptive with zero raw
native differences and matching live/replay output. Capacity is still opt-in.

## Tenth playtest: terrain during the submarine entrance

Current F1 was copied to `tenth-saves/save0.sav`. Holding right reproduced a
complete slope at frame 60, a missing slope and repeated container at frame
100, then recovering terrain as the submarine emerged. The preceding body
mask prevented early visibility but did not confine its raster scroll.

`$82:B414` stores the camera Y minus the burial offset in `$C4`; `$80:84CB`
applies that value to BG1 between the actor's vertical bounds. The original
view contains empty water around the body in that band. Adaptive exposes
unrelated scenery on the same scanlines, and applying the offset to its
retained map moved the slope away and repeated the container's upper section.

The compositor now identifies that active entrance's IRQ value and restores
the terrain scroll outside the body's columns. This remains active during
the rise as the offset decreases. Body columns, native pixels, other raster
bands, and guest execution retain their existing behavior.

The new synthetic regression failed on the previous code, then passed with
the fix. It checks a slope, two differently colored container sections,
native pixels, and the displaced body in both waiting and rising states.
All three CTests and strict C warnings pass. Live maximum-width captures at
frames 60, 100, 160 and 240 cover approach, buried wait, emergence and the
active enemy; each replays at all five aspects with zero raw native pixel
differences and matching live output. Sprite capacity remains off.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-16wjmv9b` | Previous build, frame 100: both reported defects reproduced |
| `mmx-render-1dorsktl` | Fixed approach, frame 60: intact terrain and hidden body |
| `mmx-render-thkqlrn3` | Fixed buried wait, frame 100: intact slope and one complete container |
| `mmx-render-6wzgiyak` | Fixed emergence, frame 160: terrain intact while the body rises |
| `mmx-render-n6hdrs92` | Fixed active enemy, frame 240: terrain and container remain complete |

## Eleventh playtest: cold pickups, Armadillo and Launch Octopus

The original Armadillo fixtures are frozen in `eleventh-saves`; the later F2,
F9 and F10 Launch fixtures are in `eleventh-extra-saves`. Each capture starts
a fresh process with a copied save, so earlier visits cannot prime its assets.

- The collectible catch-up now runs at `$00:DC92` even without camera movement.
  It admits only health, weapon energy, Sub Tanks and Heart Tanks to the native
  allocator; the game's collected/live flags still prevent duplicates.
  Sub Tanks bind resource `$8C` directly at `$81:E4D3`, outside the enemy
  animation table. Private CHR plus their permanent live OBJ palette 2 makes
  the blue tank available on cold loads without borrowing the resource palette.
- The Armadillo shaft relocates camera `$1F00,$0600` to `$0100,$0800` at
  `$81:F9B7`. Margins now project the destination below the join before that
  relocation, including its palette. Grinder `$2C` also needs the `$82:808F`
  presentation range extended independently of its lifetime check.
- Resident bosses retain live art/colors, preserving damage flashes and weapon
  effects. Pause detection combines the suspended HUD task and menu HDMA bit;
  either condition alone also occurs during gameplay. The weapons menu uses
  the stock centered frame and black margins.
- Signed BG2 source scroll fixes the boat's negative entrance Y. Its body is
  restricted to the authored source screen; Launch's foreground uses private
  CHR where the boat has replaced resident art. Submarine bounds now include
  the leading nose while preserving the previous terrain-scroll fix.
- Walking right in F10 exposes an otherwise occluded BG2 band containing
  foreground scraps. In this Launch background mode, the margins continue
  adjacent seabed artwork across source `$0500..06FF,$0370..038F`. Rows outside
  that band and native pixels retain their original sources.

Release capture evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-ilf7oabi` | Cold F1 blue Sub Tank, both F2 overhead health pickups, F5 boss and F6 pillarboxed menu |
| `mmx-render-p1pwvdiy`, `mmx-render-etfjxwll` | F3 frames 90/120: matching lower shaft scenery before/after relocation |
| `mmx-render-rqulcyjt` | F3 frame 450: grinder still submits 49 pieces beyond the native range |
| `mmx-render-re5y61w8`, `mmx-render-264fsc0o` | F5 frames 45/90: live boss colors, including the bright hit effect |
| `mmx-render-b8y85_r8` | New F2 complete boat and F9 hidden submarine nose |
| `mmx-render-46td4nr9` | F10 held right, frame 140: previously malformed seabed is complete |
| `mmx-render-zcxkaixj` | F10 held left then right: seabed remains complete on return |
| `mmx-render-17r6cpcc`, `mmx-render-ns5781sm` | Earlier Storm panorama, water, buried enemy, Spark lights, Heart Tank and boss hallway fixtures |
| `mmx-render-ylm4k9h8`, `mmx-render-xjm0scgz` | Previous submarine slope/container fix remains intact during wait and rise |
| `mmx-render-ohc1pjqc` | Spark Mandrill still renders his blue ice coat after Shotgun Ice contact |

All three CTests, strict C warnings and injector checks pass. Added tests cover blank-VRAM cold
Sub Tank art with its live blue palette, collectible record ownership, boss
palette ownership, pause isolation, signed boat scroll, submarine nose bounds,
and both terrain continuations. Every release capture replays at 4:3, 16:9,
21:9, 32:9 and maximum Adaptive with zero raw native differences and matching
live/replay output. Spark's saved ice-coat sequence also passes. Expanded
capacity remains off; ROMs, saves and capture artifacts remain untracked.

## Twelfth playtest: serpent flash, waterline and Launch room palettes

The updated F1/F2 saves are frozen in `twelfth-saves`. Immediate fire is
`wait 30`, `loadstate 0`, `press y 10`. Frame 39 contains the native hit flash;
the surrounding frames have normal colors. The previous compositor replaced
1,818 native pixels in that frame with normal resource colors. It now retains
the shared OBJ palette-0 flash when the resource is current and its tile/page
binding matches. Missing art still gets repaired. This rule also covers ordinary
enemies outside the classified boss family.

Launch's late BG2 ocean begins at source `$C00`. Its preceding staging cells
are empty, exposing a gap where the foreground and background waterline overlap
in a wide margin. Continuing the authored sea-edge column fills that gap while
the separate boat mode retains its existing source bounds.

The hallway/boss palette switch reuses colors needed by the visible exterior.
Launch margins now select palettes from the authored region. Partial phase
lists inherit unchanged groups, including phase 2's retained `$50` group. The
original ocean `$70` group comes from its explicit reassertion in phase 3.
BG2's ocean/ruins keep their own colors when the foreground enters the cliff
or boss room; foreground boss-room colors are available before X arrives.
All these background changes are confined to the reconstructed margins.

Release evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-h7ib8uay` | Fresh F1 continuous waterline; fresh F2 exterior and boss room both colored correctly |
| `mmx-render-kh0otxjq`, `mmx-render-_ns3dn2p`, `mmx-render-5brm4c5m` | F1 frames 38/39/40: normal, white hit flash, normal; repaired native differences are zero |
| `mmx-render-92gemnxt`, `mmx-render-ro85l0m3` | F2 held right through frames 120/250: exterior and boss-room palettes remain stable |
| `mmx-render-oids7fr1`, `mmx-render-6_eviyif`, `mmx-render-xuvqd95b` | Earlier complete boat, buried nose, underwater scenery and submarine rise regressions |
| `mmx-render-g5q2iahb`, `mmx-render-01fua1hs` | Spark's ice coat, Armadillo's hit flash and cold Sub Tank regression |

All three CTests, strict C warnings and generated-hook checks pass. New tests
exercise a current ordinary enemy's hit palette in the native center and margin,
missing-resource repair, partial palette inheritance, the exterior/boss split,
and ocean-edge continuation without admitting boat staging art. Each release
capture replays at all five aspect settings with zero raw native differences
and matching live output. Expanded sprite capacity stays off.

The external dependency checkouts had advanced since September 14. This build
now uses clean private detached worktrees under `build-custom/deps` at the
recorded `snesrecomp` 8d12911 and `recomp-ui` a7a4f30 pins. No dependency source
or pin changes are included. The existing launch shortcut and playtest saves
continue to use `build-custom/MegaManXSNESRecomp.exe`.

## Validation recorded on 2026-09-13/14

- Windows Release CMake build and all three CTests pass. Assertions remain
  enabled in Release tests. The custom renderer, replay tool and renderer test
  compile with `-Wall -Wextra -Werror`.
- Tests cover geometry through the host capacity, fixed-aspect destination
  fitting, immutable raster input, HUD relocation, opposite-side sprites
  beyond the OAM wrap boundary, reset invalidation, independent spawn cursors,
  record ownership, Vile lookahead protection and door signatures.
- Real snapshots from Highway, Chill Penguin, Spark Mandrill's late door area,
  and Sigma 1/Vile were replayed at 4:3, 16:9, 21:9 and 32:9. Sampled native
  pixels match the PPU oracle exactly, with 224 custom lines and no fallback.
  Wider images were inspected separately. This is sampled-frame evidence,
  not a full-game visual certification.
- Final Highway runs using each mod aspect selection, including Adaptive,
  produced the expected live surface size. The live image equals offline
  replay byte for byte. The 41 visible recorded metasprite pieces match native
  OAM geometry, size and attributes with zero unmatched pieces.
- Mod-off and Legacy launches produce 256- and 342-pixel surfaces respectively,
  and do not produce a custom raster capture.
- A 3,000-frame replay from the clean Vile door checkpoint entered the encounter
  and reached active cutscene/combat rendering at camera `$0A80`. Its final
  capture has zero native differences at all four ratios, including 3,518
  sprite pixels in the 32:9 margins. This does **not** establish successful
  completion of Vile's entire dialogue/recharge/final-fight sequence.

Artifacts are ignored under `build-custom/validation`. Useful runs:

| Run directory | Evidence |
| --- | --- |
| `mmx-render-fanzbzhv` | Final 32:9 Highway capture, live/replay agreement |
| `mmx-render-ewybrv6s` | Final 16:9 mod selection |
| `mmx-render-wz0gszkc` | Final 21:9 mod selection |
| `mmx-render-4mtnt6eh` | Final Adaptive mod selection |
| `mmx-render-612qanel` | Chill Penguin and Highway fixtures |
| `mmx-render-m5_rjzns` | Chill Penguin approach and boss-door fixtures |
| `mmx-render-ndg2vntg` | Spark Mandrill late door area |
| `mmx-render-udm7payt` | Vile door-to-encounter script |
| `mmx-render-a0szjd8s` | Previously healthy Vile final-fight snapshot |
| `mmx-render-43h_loc5` / `mmx-render-7_vkv17q` | Mod-off / Legacy smoke |

The original checkout's 266,643-byte v4 saves were rejected by the current
runtime. Tests use compatible 297,754-byte archived v7 saves, copied into each
test directory. No source save was converted or overwritten.

## Required before removing the legacy renderer

1. Replay Thunder Slimer's actual approach, the later Spark light streaks, and
   the complete Vile sequence at each aspect. The archived Spark save named in
   the old issue now contains the late boss-door area, so it is not evidence
   for Thunder Slimer activation.
2. Add and validate activation coverage for newly exposed columns when the
   window suddenly expands or a narrow-view save is loaded. Current hooks
   scale the normal moving-camera spawn window, but the retail scanner still
   runs at camera-column crossings. This spike does not guarantee that a
   resize cannot reveal a dormant enemy before the next scan.
3. Cover animated backgrounds, all stage-specific resource transitions,
   overlapping sprites and doors through complete opening/closing sequences.
   Background CHR and unresolved sprite resources still come from live VRAM;
   further art transitions may need additional resource ownership handling.
   Validate damage flashes and alternate palettes on repaired enemy families.
   Non-stage screens and non-Mode-1 lines
   intentionally use centered stock output. Exact native pixel agreement does
   not validate unseen margin art or encounter progression.

## Rebuild and reproduce

Use CMake with the checked-in dependency pins and a generated USA `src/gen`.
This worktree was configured with the original checkout's read-only dependency
directories (`snesrecomp` at `8d12911`, `recomp-ui` at `a7a4f30`) and copied
generated sources. CMake reapplies and verifies both the existing gameplay
overrides and the pre-clipping capture hook before building. ROM and generated
banks remain ignored. The experimental sources are wired into CMake; the old
MSVC solution has not been updated for this spike.

```powershell
& 'C:\Program Files\CMake\bin\cmake.exe' --build build-custom --parallel 6
& 'C:\Program Files\CMake\bin\ctest.exe' --test-dir build-custom --output-on-failure
```

`tools/test_renderer_captures.py --help` documents isolated fixture runs and
aspect/renderer selection. `mmx_render_capture` replays a capture using the
caller-supplied ROM, compares unanchored native pixels, then writes the selected
HUD layout. Both headered and unheadered ROMs are accepted for replay.

The central Beads issue is saved locally. Its Dolt push currently fails because
the configured remote references a missing `refs/dolt/remotes/origin/dolt/data`
ref; this spike does not repair the issue database's synchronization setup.

## Thirteenth playtest: Kuwanger elevator and missing green lift

F4 was restored by the owner before final testing. F5's additional reference
identifies the green rideable lift inside the tower to X's left, with its
attached cannon. Frozen copies are in `thirteenth-restored-saves`.

- F4 already contains the live elevator (enemy `$3D`, center `$0580,$1180`).
  At camera `$0416`, `$82:808F` rejects its drawing even though the widened
  lifetime check keeps it active. Its presentation interval now follows the
  selected width. Boarding at `$87:AF10`, vertical culling, and movement remain
  the original guest routines; other controllers keep their existing rules.
- F5's lift record at `$053E,$037C` has a clear live flag (`$FAA7`) but lies in
  a column already passed by the horizontal spawn cursors during the climb.
  The visible pickup rescan now also admits Kuwanger's rideable lift `$16`.
  DCDB retains ownership of allocation and live flags; the lift creates its
  own `$17` cannon. The rescan cannot independently create cannons, ordinary
  enemies, bosses, or mechanism events. Its vertical bound is also corrected
  to the height `$0120` expected by DCDB, rather than an absolute bottom Y.

Evidence under `build-custom/validation`, capacity off:

| Run | Verification |
| --- | --- |
| `mmx-render-8gw6d4ao` | Before: restored F4 elevator has zero submitted pieces; F5 lift is absent |
| `mmx-render-8hyjfg8s` | After: F4 submits all 20 elevator pieces; cold F5 restores one lift and its cannon at the authored height |
| `mmx-render-9q2q21rz` | F5 frame 180: same lift moves from X `$0551` to `$05B6`, with no duplicate allocation |
| `mmx-render-wo95eftl` | F4 approach: X boards, native contact flag is set, elevator enters its running state |
| `mmx-render-wgiic2d7` | F4 frame 280 after releasing Right: elevator ascends with X alive and aboard |
| `mmx-render-8dec2oya` | F5 left/jump/fire approach: lift and cannon remain visible during player interaction |
| `mmx-render-pg658s34` | Earlier Armadillo cold Sub Tank and overhead health pickups still render |

All three CTests, strict C warnings, and generated override checks pass.
Each capture replays at five widths with zero raw native pixel differences;
live maximum-Adaptive output matches replay. These checks verify visibility,
movement, and initial boarding, not a complete tower playthrough. Original
saves remain unchanged; ROMs, saves, and capture artifacts are excluded.


## Fourteenth playtest: capsule hologram and dialogue portrait

F1 is frozen in `fourteenth-saves`. The ordinary renderer shows Dr. Light
from this same save. His shared capsule actor `$5C` overrides the section's
zero tile base with `$20` at `$88:A7BB`; both the hologram and portrait use
that binding. The custom asset repair misclassified this deliberate offset
as stale and substituted blank resource tiles.

The renderer now preserves this actor's live graphics and palette when its
resource is current, across stages. Nonresident resources and unrelated
actors retain their existing repairs. Guest submission still controls the
hologram's intentional flicker; the renderer does not synthesize extra actors.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-r0xpfo3t` | Before: 1,677 native pixels replaced by asset repair, erasing the doctor and portrait |
| `mmx-render-2xbcaest` | Original renderer from the same frozen F1 shows Dr. Light |
| `mmx-render-vfdbymv4` | Final executable, cold load at frame 45: hologram restored, zero native pixels replaced |
| `mmx-render-vsf7zq1t` | Frame 150: hologram and fully formed speaking portrait visible |
| `mmx-render-yr445778` | Frame 360 with dialogue advances: hologram and portrait remain visible on the next page |

All three CTests, strict C warnings, and generated override checks pass.
The regression exercises the intentional `$20` offset in the native center
and adaptive margin, preserves blank blink frames, and checks that unrelated
or unloaded resources still repair. Fresh captures replay at all five widths
with zero raw or repaired native differences and matching live/replay output.
This verifies dialogue rendering and progression, not a full capsule upgrade
playthrough. Original saves are preserved.

## Fifteenth playtest: forest palettes and pause margins

F1 starts in Sting Chameleon's Ride Armor area, near the first background
palette boundary. Its kind-2 `$17` events at X `$1390`, `$1900`, and `$1E00`
replace the `$20..70` palette groups. The wider view was using current CGRAM
for earlier scenery, turning the left sky purple and changing the rock colors
when the next region's palette loaded. Stage 2 now uses the existing authored
palette projection for margin terrain, with half-speed coordinates for BG2.
The native center and live CHR remain unchanged.

The menu setup at `$80:C47C` requests HUD state `$1F10=6`; `$80:DB2B` normally
advances it to 8. In this fixture gameplay updates stop with state 6 still
pending. The menu check previously accepted only 8. It now recognizes either
suspended state together with menu HDMA ownership, preserving Spark's moving
lights and cutscenes that hide the HUD without opening the menu. The menu
copies the native frame with black margins; resuming restores adaptive width.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-gfg47h6q` | Before: holding Right changes the left sky and rock colors |
| `mmx-render-d47ainal` | Before: open menu has HUD state 6 and malformed margins |
| `mmx-render-yumrnbm_` | Final executable, same Right input at frame 155: scenery colors restored |
| `mmx-render-7dgegt34` | Returning left: earlier terrain and background retain their palettes |
| `mmx-render-6gsjhkol` | Opening the menu: native blank transition remains blank across the frame |
| `mmx-render-qi22nni7` | Open menu: native image preserved with black margins |
| `mmx-render-1hwe8u3h` | After Start resumes: adaptive forest view returns correctly |
| `mmx-render-x2asrfvq` | Prior capsule fixture: Dr. Light and his speaking portrait still render |

Windows build, all three CTests, strict C warnings, and generated override
checks pass. Tests cover all three palette boundaries, foreground/BG2 sampling
across camera movement, live native CGRAM, both suspended HUD states, and
full menu margins followed by restored gameplay. Fresh captures replay at
five widths with zero raw native differences and matching live/replay output.
Existing Ride Armor sprite repairs still change native pixels in the movement
fixtures; the same frame before and after this patch reports 2,157 repaired
pixels. Menu and capsule captures report zero repaired native pixels.
All ten original saves were backed up and their hashes remained unchanged.
These checks cover the reported area, not a full Sting Chameleon playthrough.

## Sixteenth playtest: capsule dialogue backdrop

Current F1 is just before Storm Eagle's capsule activates. Holding Right for
30 frames starts the conversation. CGRAM entry 0 remains the correct blue
`$7ECB`, but the shared dialogue setup at `$81:915E` subtracts white from the
backdrop (`CGADSUB=$A0`, fixed color `$7FFF`). It masks BG1/BG2 under the text
panel with window setup `$22`. That global subtraction also turns transparent
sky between the clouds black in the adaptive margins.

The compositor recognizes this captured dialogue setup and suppresses only
backdrop subtraction outside native X=0..255. The rule does not depend on the
stage, actor, or previous frames. Native text/window rendering, opaque clouds,
normal color effects, and partial transition fades keep their existing behavior.
No palette assets or guest state are changed.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-kjo40eup` | Before the conversation: blue sky and capsule visible |
| `mmx-render-gtdc8p9f` | Before fix, frame 240 after approaching: transparent sky turns black |
| `mmx-render-lim63vp9` | Final build, frame 500: completed first page, blue sky, portrait and hologram |
| `mmx-render-17g4xspi` | Frame 700 after advancing dialogue: next page retains blue sky |
| `mmx-render-8mtowwcm` | Frame 1600 after advancing pages: dialogue closes and normal backdrop returns |
| `mmx-render-dk4p3hif` | Previous Sting Chameleon forest palette fix still holds |

Windows build, all three CTests, strict C warnings, and generated override
checks pass. Targeted tests cover the dialogue signature across stage IDs,
both margins, unchanged native black panel and opaque clouds, ordinary
backdrop subtraction, partial fades, and restoration after dialogue. All
Storm captures replay at five widths with zero raw or repaired native pixel
differences and matching live/replay output. All ten source saves were backed
up and their hashes remained unchanged. This validates conversation rendering
and exit, not the subsequent helmet upgrade sequence or a full stage run.

## Seventeenth playtest: flying platforms, stage exit and factory palettes

Storm's three flying platforms are kind-0 ID `$10`, which the wide spawn pass
previously left to the native cursor. They now participate in both scans and
the visible-record recovery pass. DCDB's record flags prevent duplicate
allocations. Their original `$87:EE82` update, boarding test, animation, and
movement remain intact: distant platforms wait in state 2; boarding the first
advances it to state 4 and starts its original movement.

The stage-clear state `$0A` does not immediately replace the stage. Substates
0/2 retain it for 60 frames; `$80:9BAD` then advances to substate 4 and builds
the next screen. Adaptive rendering now includes that final stage hold while
the weapon-get/password presentation remains pillarboxed.

Flame Mammoth's first entrance transition uses a horizontal palette event at
`$0900`. The compositor resolves each margin column's palette from that event
and accounts for BG2's half-speed scrolling. It also mirrors `$80:B508`'s
five-list offset when `$1F96 & $40` selects the frozen factory. Native pixels
continue to use current CGRAM. Projection ends at the first vertical palette
event (`$1050`), so this change does not attempt to reinterpret the later
elevation-dependent shafts as horizontal regions.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-ban56jxk` | F1 fresh load: all three platforms visible; F4 distant room correctly dark |
| `mmx-render-qdnb6q6h` | F1 approach/jump: all platforms still present |
| `mmx-render-m1oirfie` | Boarding advances only the first platform to state 4, Y `$218`; others remain at authored positions in state 2 |
| `mmx-render-wikfrvd_` | F2 frame 810: scene `$0A`, substate 2 still renders the full stage |
| `mmx-render-_7k0n48k` | F2 frame 1150: weapon-get screen has clean black margins |
| `mmx-render-dedof89k` | F4 walking right across the palette boundary |
| `mmx-render-0a2jvpkf` | F4 returns left with stable room palettes |

Windows build, all three CTests, strict C warnings, and generated override
checks pass. Tests cover platform allocation ownership, stage-exit substates,
both factory palette variants, both background layers, native-color retention,
return travel and the vertical-event cutoff. Captures replay at five widths
with zero raw/repaired native differences and matching live/replay output.
The capture harness now disables physical gamepads in its isolated config so
connected controllers cannot interfere with scripted inputs. All ten source
saves were backed up and their hashes remained unchanged. These checks cover
the reported areas and initial platform activation, not a complete stage run.

## Eighteenth playtest: scripted exits and later factory rooms

Zero's fortress departure uses the shared `$82:80B4` visibility check. Its wider
window kept him alive until he reached the next wall, where the cutscene stalled.
`$88:A4E6` normally detects his cleared visibility flag and calls `$84:A003` to
release X before deleting the actor. The custom renderer now retains the native
camera-minus-32 through camera-plus-287 boundary specifically for stage 9,
enemy `$33`, departure state `2/$0E/8`. His normal cleanup completes without
moving him through the wall or changing other actors' widened lifetime.
The generated hook now passes the actor's direct-page address; its source bank
also depends on the injector script so a single build updates the hook ABI.

The previous stage-exit fix covered substates 0/2 but missed the fade: `$80:9BAD`
advances to substate 4 before calling the blocking fade at `$80:8995`. Adaptive
rendering now includes that substate while the original BG1 stage-scroll task
is active (`$1E48 != 0`, `$1E49 = 2`). Clearing the task or replacing it with the
menu task ends stage rendering. A frame-by-frame trace confirms adaptive width
through the final dim frame and full black, before weapon-screen setup begins.

Mammoth's later palette controllers trigger on Y at shafts, but connect rooms
ordered left to right. The margin palette map now follows each shaft's paired
phase values into the phase opposite the preceding room: `$0900` changes 0 to 1,
`$1050` changes 1 to 2, `$15C8` changes 2 to 3, and `$1D20` changes 3 to 4. This
replaces the seventeenth batch's vertical-event cutoff. Both normal and frozen
factory palettes, half-speed BG2 coordinates, and live native colors retain
their existing handling. Guest palette timing is unchanged.

F9 remains unchanged by agreement. Mammoth's initializer `$87:91BA` creates a
child, freezes X, and starts a 60-frame delay. `$87:923C` subsequently extends the
camera limit and relocates the boss. Starting that initializer earlier would
change encounter progression; an independent visual preview needs additional
lifecycle handling. No boss activation or AI changes are included in this batch.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-ot3co7bf` | Before: Zero remains at X `$17B` and X's camera stays fixed |
| `mmx-render-0by40s8r` | Final F1 frame 420: Zero removed, X running, camera advanced to `$33` |
| `mmx-render-f161fmrv/slot1/exit-timeline` | F2 frame trace: substate 4 at 814; brightness reaches 0 at 842; stage task clears under forced blank at 845; menu task starts at 866 |
| `mmx-render-sur9_vqc` / `mmx-render-qra4rdr4` | Final F2 captures at 835/842 preserve the full adaptive fade |
| `mmx-render-dwduwmof` | F2 frame 1150: weapon screen retains clean pillarboxing |
| `mmx-render-i4o9bip1` | Final F7/F8 fresh loads show correct distant room colors |
| `mmx-render-um1401r4` | F7 shaft descent and F8 hallway approach preserve room colors |

Windows build, all three CTests, strict C warnings, generated-hook checks, and
diff checks pass. Tests cover Zero's exact native exit boundary, unrelated actor
states and ordinary projectile lifetime, stage fade versus menu ownership, and
all four factory palette transitions in both variants and layers. Final captures
replay at five widths with zero raw/repaired native differences and matching
live/replay output. All ten original saves were backed up in
`save-backups/eighteenth-build-20260919-131345`; their hashes remained unchanged.
These checks validate the reported scenes, not full-game progression.

## Nineteenth playtest: fortress actors and shared boss palettes

The stray Zero sprite is enemy `$66` in state `2/6`, a sound/timer controller
at `$88:D359` retaining his earlier jump pose. Its later state releases X, so
deleting it would break progression. The renderer suppresses only its pieces
wholly outside the native frame; the actor and its timer remain untouched.

The Vile room's section 4 loads the necessary graphics before X enters, but
native actor allocation waits for the camera. The renderer previews the ROM's
stationary arrangements (Vile `$52/0`, captive Zero `$53/$20`) at their authored
waiting positions `$B30/$58E` and `$B60/$58E`, using the live graphics and palettes.
These pieces draw only in the margins. Each preview ends when its corresponding
native actor submits art, including the one-frame initialization gap, or leaves
the waiting state. Section, camera, and encounter-progress checks prevent a
preview outside this scene or after the fight. Native spawn timing, allocation
order, camera locks and guest state are unchanged.

Penguin's balls and breath deliberately combine body CHR resource `$61` with
ice palette `$62` (`$81:BBEE`, `$81:BCAA..BCBA`). The previous repair recognized
only breath in the original stage. The shared binding now covers projectile
IDs `$06/$1A` and ice-fragment effect `$08`, including the fortress rematch.
Unrelated effects and the boss body's live damage colors retain their handling.

Rangda Bangda's eyes, nose and moving walls share animation `$9B` but deliberately
select different live palettes. In particular, `$88:B45D` assigns palette 7 to
wall ends; replacing that with the resource's default palette 4 made them red.
Current enemy bindings `$5E..$60` now retain their live art and colors. Repairs
still apply when their resource is not resident.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-5v9b8ldm` | Fresh F2/F3 loads: stray ceiling pose absent, Vile and captive Zero visible |
| `mmx-render-0r0l52ol` / `mmx-render-wrd9keud` | F3 frames 293/294: previews remain through actor initialization |
| `mmx-render-ubzyo44n` | F3 frame 296: native actors submit their art and take over |
| `mmx-render-_v280mma` / baseline `mmx-render-qoev3cae` | F3 frame 550: initial dialogue reached; full WRAM comparison has zero differing bytes |
| `mmx-render-5c3m4nhi` | F5 frame 120: ice-ball colors agree with the native rendering |
| `mmx-render-li2h3sef` | F6 frame 575: moving wall ends retain silver/blue colors |
| `mmx-render-8sxtrjm2` / `mmx-render-_n3tmej3` | F6 frames 700/900: closed walls retain their live colors |
| `mmx-render-on_q3l72` | F6 frame 1200: walls reopen and the fight continues |

Windows build, all three CTests, strict C warnings, generated-hook checks and
diff checks pass. Targeted tests cover preview ownership and initialization,
scene/progress boundaries, the sound-controller pose, shared Penguin bindings
across both stages, and resident versus nonresident Rangda parts. Final captures
replay at five widths with zero raw/repaired native differences and matching
live/replay output. An earlier ice-fragment capture also replays with corrected
colors; the fortress breath binding is covered by the targeted asset test.
All ten original saves were backed up in
`save-backups/nineteenth-build-20260919-135307`; their hashes remained unchanged.
No framework, generated gameplay hook, save-format or sprite-capacity changes
are included. These checks validate the reported presentation and initial
encounter handoff, not complete Vile or boss fights.

## Twentieth playtest: captive graphics and fortress exit readiness

The nineteenth preview used Zero's correct arrangement but stale live CHR:
`$88:D1B8` calls `$84:8FCA` to upload graphics whenever his pose changes. The
renderer now privately decodes resource `$51` and applies waiting-frame `$20`'s
transfer list at `$85:A96E`. Both transfer ranges exactly match the native
initialized actor's VRAM at `$6400/$6500`; no guest VRAM is written. Frames
`$20/$21` reproduce the original six-frame blink and retain the live palette.

The cage's electricity is a separate effect `$10/$2E`, created by `$87:EDBB`.
Its original animation `$9D` cycles through frames `$01..$0F`. The margin preview
now includes that animation at its authored position, using the cage's current
CHR/palette binding. It hands over when the native effect submits art and ends
when the capsule enters destruction. Body and effect handoffs are independent;
the underlying encounter still reaches its first dialogue with byte-identical
WRAM to the previous build.

The F7 exit controller at `$87:F7C5` waits for the entire enemy pool to empty.
Adaptive lifetime retained an ordinary turret at X `$D91` in the preceding room,
so the controller waited forever even after Mammoth and his child were deleted.
A scoped generated hook now ignores ordinary enemies outside the original
horizontal lifetime window for fortress barrier readiness. Bosses always count,
including during death; nearby ordinary enemies, other controllers and disabled
adaptive rendering retain the original behavior. The turret remains alive and
visible in the margin. The original barrier animation, tile updates, delay and
checkpoint update run normally, with no save migration required.

Evidence under `build-custom/validation`:

| Run | Verification |
| --- | --- |
| `mmx-render-u_xfgov5` | Before: cold F3 has stale preview CHR; F7 starts during Mammoth's death |
| `mmx-render-gcm2q7vv` / `mmx-render-mt3w76uc` | Before: barrier stays closed after waiting, approaching and jumping |
| `mmx-render-5yxb3w2c` | Final F3 cold approach: correct Zero and animated electrical effect |
| `mmx-render-nh0hifk0` | Final F3 frame 550: native actors/effect own the scene; full WRAM matches the nineteenth baseline |
| `mmx-render-gx8_8nyv` | Final F7 frame 1070: X passes the opened barrier, camera advances to `$106E` in the next corridor |

Windows build, all three CTests, strict C warnings and generated-hook checks
pass. Targeted tests cover private dynamic CHR destinations and invalid source
ranges, electrical animation and handoff, capsule destruction, original barrier
range boundaries, boss cleanup and unrelated controller states. Final captures
replay at five widths with zero raw/repaired native differences and matching
live/replay output. All ten original saves were backed up in
`save-backups/twentieth-build-20260919-150415`; hashes are unchanged. This validates
the reported room and exit sequence, not complete fortress progression.

## Highway airship palette at widescreen seams (2026-10-03)

The end-of-Highway airship uses BG2 mode `$0C` as a moving actor
surface. Spatial terrain-resource projection previously interpreted its
source columns as earlier road coordinates, replacing its resident purple
palette with orange terrain colors only outside native X=0..255.
The compositor now retains the live BG2 CHR and palette in this specific
stage/mode; ordinary terrain projection and native pixels are unchanged.

Reproduced independently from the archived Highway approach fixture at
500 frames, holding Right. Before/after captures are under
`_research/airship-500/` in the netplay-test worktree. The repaired 32:9
replay has zero raw and repaired native pixel differences. The renderer
regression covers both seams, resident CHR/palette, and unchanged terrain
projection outside the actor mode. The running owner session was untouched.
