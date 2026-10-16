# cub3D audit — Claude (Claude Code, Opus 5.5) — 2026-10-11/12

**Status: COMPLETE. Every owned-code defect found by the 2026-10-07/08 audit is fixed, plus one new MiniLibX crash path; all fixes verified. ZQSD added on request. The student keeps the texture convention (be ready to explain it, §5), and the work must still be committed (§6).**

This is a second-opinion audit of the same snapshot the 2026-10-07/08 audit covered (no source file changed between them: newest edit 2026-10-07 02:20). The 2026-10-09 ChatGPT re-audit that used to head this file was interrupted before producing any result, and its `/tmp` workspace no longer exists; it is superseded by this section. The completed 2026-10-07/08 report is kept below as history.

## 1. Scope and method

- Authorization (student, 2026-10-11): independent second opinion + fill the previous audit's gaps; **fix confirmed defects as found**; update this file; live tests on the student's desktop allowed.
- Read in full: eval sheet (`tools/evalsheets/cub3d.txt`), Makefile, both headers, every mandatory and bonus source file, MiniLibX's XPM loader (`mlx_xpm.c`, `mlx_int_str_to_wordtab.c`). MiniLibX itself was **not** modified.
- Did not repeat the previous audit's 600-case parser matrix, sanitizer runs or tester mutation work; its results stand for code I did not change.
- Gap filled: the previous audit could not open an X display. This one ran the real binaries on the student's live X server (XWayland `:1`, COSMIC), drove them with `xdotool` and raw `XSendEvent` keycodes, and captured frames with `xwd`.

## 2. Fixes applied (both mandatory and bonus unless stated)

| ID | Was | Fix | Verified by |
|---|---|---|---|
| **D-01** | Malformed `.xpm` header (`"1"`) → SIGSEGV inside `mlx_xpm_file_to_image` | New `srcs/init/xpm_read.c` + `xpm_check.c` (and `_bonus` copies): before calling MiniLibX, the file is read, comments are blanked with MiniLibX's own rules, and the quoted strings MiniLibX will parse are checked: header = 4 positive numbers within `XPM_MAX_*`, each colour line has a printable key and `c <value>`, each pixel row has `width × cpp` printable chars, no NUL byte, no unterminated comment. Anything else → `Error` | Real MiniLibX driver: crashes reproduced (rc 139) before; both binaries now exit 1 with `Error` on 12 malformed files; all 10 shipped textures, a GIMP-style 128×128 cpp=2 file with comments/`None`/space keys, and a hotspot/named-colour file still load |
| **D-03 (new)** | Pixel/colour key bytes > 127 → `mlx_int_get_col_name` returns a **negative** index into `colors_direct[]` → heap write out of bounds, SIGSEGV (rc 139 reproduced) | Covered by the same validator (printable-ASCII rule) | Same as D-01 |
| **P-01** | Bonus: only the first open door per column was kept, so a farther open door vanished through a nearer one | `t_ray` keeps up to `DOOR_LAYERS` (16) open-door hits; `cast_column` overlays them farthest-first. Strip clamping shared via new `set_strip()` (wall + doors), which also kept `cast_column` within 25 lines | Live window on the previous audit's two-door map: both frames visible, far frame seen through near frame (screenshot) |
| **P-02** | `scene_has_nul` treated `read() == -1` as EOF; a matching GNL failure let a truncated scene be accepted | `scene_has_nul` returns -1 on a read error; `open_scene` exits with `Error: cannot read scene file` | `LD_PRELOAD` shim failing `read()` with EIO at byte 4096 of the scene: both binaries now print that error, rc 1 |
| **B-01** | `make norm` printed "norm clean" when norminette was missing | Rule also checks norminette's exit status | With `PATH=/usr/bin:/bin`: now fails |
| **K-01** | Only keysyms `w a s d` moved the player; the eval accepts WASD *or* ZQSD, and on AZERTY Z/Q did nothing | `KEY_Z`/`KEY_Q` aliases of W/A in `apply_move` (student's decision, 2026-10-12) | Live, raw keycodes 52 (z) and 24 (q) move the player in both binaries; W/A unchanged; ESC exit 0. Tester's "unknown keys change nothing" check updated to allow Z/Q (`tester/lib/common.sh`, `tester/mandatory/40_events.sh`); full suite re-run after: 363 pass / 0 fail / 3 skip |

All new/changed code: Norm-clean, 42 headers added with `tools/add_header.py`, comments in the working copy match the project's style. New files were marked `git add -N` (intent-to-add, nothing staged/committed) so `tools/make_defense.sh` includes them; `Defense/` regenerated and verified by the script.

## 3. Verification results (after fixes)

| Check | Result |
|---|---|
| Build `make` / `make bonus`, `-Wall -Wextra -Werror` | Pass |
| No relink on second `make` | Pass |
| Norminette (srcs, srcs_bonus, includes, libft) | 98 / 98 OK |
| External functions used by owned code + libft | open, close, read, write, malloc, free, exit, cos, sin, floor, MiniLibX only |
| **Fresh-clone simulation**: `Defense/` copied to an empty dir → make, make again, make bonus, norm, run, fclean | Pass (this is what caught the missing new files before `git add -N`) |
| `Defense/` = stripped working copy | Verified (123 files byte-compare before fixes; `make_defense.sh` verification after) |
| Project tester `tester/run.sh --all` (isolated copy, headless) | **363 pass / 0 fail / 3 skip** (skips: fresh-clone build and 2 shrink/regrow checks needing a display — all three done live, see below). OOM sweep now 121 mandatory / 129 bonus allocation points, all reported or harmless |
| Live: window opens, maze image displayed | Pass |
| Live: spawn N / S / E / W | Each correct; wall sizes match distances (1.5 / 2.5 / 3.5 / 4.5 cells) |
| Live: W, S, A, D, ←, → each change the image | Pass (A verified with raw keycode 38; xdotool picked the `fr` layout keycode in this two-layout keymap — a test artifact, not a bug) |
| Live: unmap/remap, move window, shrink/regrow | Image identical before/after (program redraws every loop iteration). COSMIC ignored `windowminimize`, so unmap/remap stood in for minimize |
| Live: red cross (`WM_DELETE_WINDOW`) | exit 0 |
| Live: ESC | exit 0 |
| Live: 400 random keys (letters, digits, F-keys, modifiers, arrows) | Still running, image fine |
| Live: memory under 960 key presses | RSS constant 7056 kB |
| Valgrind live mandatory session (moves + ESC) | 0 errors, all heap freed, no extra fd |
| Valgrind mandatory error paths (4 bad textures, missing elements, wrong argc) | 0 errors, all heap freed |
| Valgrind live bonus session (doors, mouse toggle, moves, ESC) | **0 bytes lost**; 31,735 B "still reachable" — see §4 |
| Read-error injection (P-02) | Pass, both binaries |

## 4. Remaining notes (not defects in owned code)

- **Bonus "still reachable" 31,735 B / 400 blocks.** Allocated inside libX11/libXcursor (Xrm database, locale tables, `dlopen`) and triggered by `mlx_mouse_hide` in bonus `init_game` (mouse-look is **on by default**; `M` releases the mouse). Global library caches, freed by the OS at exit; 0 definitely/indirectly/possibly lost. Mandatory shows 0. Explain this if an evaluator runs Valgrind on the bonus.
- **Valgrind `writev … uninitialised byte(s)` in the bonus** comes from `XSync` inside MiniLibX's XShm image creation (`mlx_int_new_xshm_image`) — a known X11 false positive, not owned code.
- **Whitespace-only line inside a map** (e.g. `"   "` between two enclosed islands) is accepted; only truly empty lines are rejected. Low risk; most evaluators test empty lines only.
- **Previous audit items not changed:** B-02 (MiniLibX sources don't rebuild the archive — informational, vendor is fixed), D-02 (16-bit visual portability, unverified), tester findings T-01…T-09 and visualizer V-01…V-06 — tooling only, **not part of the submission** (`Defense/` excludes `tester/`, `visualizer/`).

## 5. Defense notes

1. **Texture direction convention — KEPT (student's decision, 2026-10-12); be ready to explain it.** `NO` is drawn on wall faces that point north — i.e. looking **north** shows the `SO` texture (blue `south.xpm`). This matches the eval sheet's wording ("which compass point the wall is facing") and the README, but many evaluators expect "look north → see NO". Explanation to give: "NO is the texture of the wall face that points north — the one you see when you look south. That is literally what the eval sheet says: *the texture varies depending on which compass point the wall is facing*." Demo it with `maps/test.cub` spawning N then S.
2. **ZQSD — DONE** (K-01). Both layouts now work.
3. **Bonus mouse-look is on at start**; press `M` to release the mouse. Mention it before the evaluator tries to click the red cross.

## 5b. Second pass (2026-10-12, overnight) — tooling and documentation

Re-audit with the ponytail-audit review, a mechanical dead-code sweep and the previous audit's open items.

- **Dead code: none.** Every define, struct field and prototype of both headers is used; no exported function is uncalled (`nm` cross-check of all objects); static ones cannot be unused under `-Werror`. libft links 15 of its 54 functions — a library, not dead code.
- **No new program defect.** Re-read for CRLF scenes, diagonal door toggling, init failures, FIFO / `/dev/urandom` paths, 1×1 textures: each is refused cleanly or behaves correctly.
- **Tester fixed** (each re-planted defect now fails): T-01 `--bonus` mode (now 90/0), T-02 mouse direction + quarter-window guard (note-then-ok → ko), T-03 redraws from `blits=`, T-04 far-wall fixture faces the corridor, T-05 `c3_rej` checks stderr only, exit 1, and a message line, T-06 parity files get `DO`/`OD`, T-07 minimap marker measured on both axes; `Z`/`Q` excluded from the unknown-key mash. Full suite after: **363 pass / 0 fail / 3 skip**.
- **Visualizer fixed:** V-01 defaults via environment (user options win), V-02 doors in the leak check, V-03 face explanation from the crossed axis, V-04 C-style truncation, V-05 no 10 000-step cap, V-06 option validation (exit 2). Each verified on the audit's own repro case.
- **Docs brought up to date:** README (controls, texture pre-check and limits, doors, file roadmap, stale palette description, Norm count, a correction of the "all malformed XPMs are refused" claim, a 2026-10-12 audit section), deep dives (Doors code and painter's order, DDA `set_strip`, MiniLibX texture pre-check, memory/fd for texture files, parsing read-error and ownership), tester and visualizer READMEs.
- **Left open:** T-08 (`tools/x11_probe.c` checks only the final size — a shared tool with someone else's uncommitted edits), T-09 (stub coverage limit, covered by the live tests), and the key-repeat smoothness note (README audit section).

## 6. Before pushing

- **Nothing since 2026-09-28 is committed** (108 files changed, plus the 4 new `xpm_*` files marked intent-to-add). Commit, then push `Defense/` as usual; pushing `HEAD` as it stands would submit the September version.

---

# Prior audit — 2026-10-07/08 (historical)

**Status: COMPLETED WITH FINDINGS AND STATED ENVIRONMENT LIMITS — 2026-10-08. This is not a clean-pass verdict.**

Two owned-code defects are confirmed: farther open-door frames disappear in the bonus renderer (P-01), and matching I/O failures can let either parser accept only a scene prefix (P-02). The school-supplied MiniLibX also crashes on a minimal malformed XPM header (D-01), reproduced at the loader boundary. The main test suite reports 366 passes / 0 failures / 2 graphical skips, but independent probes expose several false-pass checks. No original source or vendor code was changed.

## Authorization and scope

- Audit the mandatory and bonus implementations, relevant libraries, tester, visualizer, documentation and assets.
- The user explicitly waived subject rereading (step 1). The v11.0 subject was previously read in full, including its illustrations.
- The cached evaluation sheet was read in full for this first audit. The user allows skipping its reread on later passes.
- The only authorized write in the original project is this file, `cube3D_audit.md`.
- Builds, fixtures, instrumentation and tests run in an isolated copy under `/tmp`.
- Do not fix original sources, update other original documentation, regenerate original `Defense/`, commit, push or use the network.
- Steps that apply fixes, update other documentation or clean/regenerate the original submission copy are omitted by authorization.
- Historical README/tester claims are context, not verification performed by this audit.
- User clarification (2026-10-08): **MiniLibX is supplied by the school and cannot be modified or fixed.** Review its behavior and integration impact, but do not recommend editing vendor code. Any mitigation recommendation must be at the project boundary or state the residual dependency limitation.

## Final checkpoint and reproducibility

Final checkpoint: **2026-10-08 — all accessible audit work finished. Existing full tester: 366 passed, 0 failed, 2 graphical skips (322.63 seconds). Independent checks: 600 behavior cases, 28 sanitizer cases, 14 Valgrind cases and 120 wall-texture pixel assertions passed. Targeted defects and harness false passes reproduced; preliminary allocation-test suspicion resolved and withdrawn. Original/frozen manifests match the baseline.**

For a future continuation, read this report and `/tmp/codex-cub3d-audit-20261007-gdq9cic3/state.json` first. Reuse saved evidence before repeating expensive tests. The remaining verification boundary is actual X11/window-manager behavior, blocked here despite user permission; no additional source edit is authorized. A future fix requires separate user authorization and targeted re-audit. Temporary evidence may disappear if `/tmp` is cleared, so the substantive results and reproduction conditions are recorded in this file.

| Audit step | Status | Evidence / next action |
|---|---|---|
| 1. Subject | Waived by user | Previously read `cub3D.pdf`, v11.0, all 19 pages |
| 2. Evaluation sheet | Complete | `42_Cursus/tools/evalsheets/cub3d.txt`, cached 2026-09-23; fully read |
| 3. Static source review | Complete for project and reachable dependencies | Parser/library: `reviews/parser.md`; render/MLX: `reviews/render.md`; harness/documentation review continues under step 7 |
| 4. Build gate | Complete; two tooling findings | `evidence/build/results.json`, trace logs, symbol-closure.json; details below |
| 5. Behaviour | Complete within stated scope; real-X blocked | 600 independent cases; actual in-memory rendering probes; dependency/read-error reproductions; real-window limits below |
| 6. Dynamic checks | Complete within stated scope | 28 ASan/UBSan/float-cast scenarios and 14 direct Valgrind scenarios passed; existing allocation sweep inspected and its suspected indexing issue ruled out |
| 7. Tester / visualizer audit | Complete | All scoped code/docs read; suite and targeted mutation/helper probes run; findings and limits below |
| 8. Apply fixes and re-audit | Omitted | Reproduce and document defects; no changes to original implementation |
| 9. Documentation | Complete | This report only |
| 10. Original cleanup / Defense regeneration | Omitted | Original project and its submission copy stay untouched |

## Snapshot and evidence locations

- Original: `/home/nlouis-a/42/42_Cursus/Circle 4/cub3D`
- Frozen pristine copy: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/pristine/cub3D`
- Build/test working copy: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/work/42_Cursus/Circle 4/cub3D`
- Copied shared tools: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/work/42_Cursus/tools`
- Evidence: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/evidence/`
- Reviewer notes: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/reviews/`
- Scratch fixtures: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/scratch/`
- Baseline manifest: `/tmp/codex-cub3d-audit-20261007-gdq9cic3/evidence/original-manifest.json`
- Snapshot manifest SHA-256: `5cce40c9f67119fc7f9b604db7c8925220543f2d0014e4001a1ce6ccceb22141`
- Snapshot contains **399 files** excluding this report; **397** were tracked by the original repository. No tracked file was missing.
- The working copy has a separate temporary Git index populated only with the original project's tracked files, so the tester's fresh-checkout check uses the intended tracked-file set.
- Source manifest before copying, source manifest after copying, and pristine-copy manifest matched exactly.

## Evaluation priorities

The cached scale makes compilation, Norm errors, crashes and malformed configuration handling potential evaluation-ending failures. Display consistency, basic events, movement and walls each have all-or-nothing sections. Memory use must remain stable as actions are repeated. Bonuses are considered only when mandatory requirements are satisfied.

Configuration coverage must include duplicate/unknown keys, missing or invalid texture paths, wrong filename extensions and invalid map layouts. Rendering coverage must include cardinal spawns, all four wall faces, changed textures and floor/ceiling colours. Controls must include movement, turning, close/ESC and noisy key input.

## Environment and initial limitations

Available: `cc`, `clang`, `make`, `norminette`, `valgrind`, `timeout`, `strace`, Python 3, `xwd`, `xwininfo`.
No `Xvfb`, `Xephyr` or `xvfb-run` was found.
The documented `DISPLAY=:1` is the user's live desktop. Headless tests must not silently be presented as real-window verification. Real-display coverage remains pending.
The user granted desktop-test permission on 2026-10-08. However, `xdpyinfo -display :1` cannot open it, and a direct connection to `/tmp/.X11-unix/X1` fails with `EPERM` (`Operation not permitted`) in this sandbox. No live window or pointer-control test ran. Permission is no longer pending; execution access is the blocker. No sandbox bypass was attempted.

LeakSanitizer fails in this execution environment with its fatal ptrace-related diagnostic. The first sanitizer run is retained as an environment failure, not a program failure. Reusing the same instrumented binaries with `ASAN_OPTIONS=detect_leaks=0:halt_on_error=1` gives 28/28 passes for address/undefined/float-cast checks. Leak coverage comes from separate direct Valgrind runs; no LeakSanitizer pass is claimed.

## Findings

### Confirmed project defect

**P-01 — Medium, bonus: farther open-door frames disappear through nearer openings.** `srcs_bonus/render/door_bonus.c:24–25` discards every door hit after the first; `raycast_bonus.c:166–167` draws only that retained overlay. On the closed map below, open both doors and view north from `(2.5,6.5)`:

```text
11111
10001
10D01
10001
10D01
10001
10N01
11111
```

The actual shipped `door_open.xpm` is transparent at the nearer sample for screen pixel `(640,260)`, while the farther frame is opaque `0x383838`. The renderer shows ceiling `0x112233` instead. Nineteen center-column pixels (rows 258–276) lose the farther frame. The two-door column is byte-identical to the near-door-only column. This is an owned rendering defect, not a MiniLibX defect; no mandatory crash/leak consequence is claimed.

Reproduction links unchanged project rendering, validation, player setup and door toggling into a small in-memory harness; only the graphics blit is replaced with a no-op. Legal positions are set directly, so this is not claimed as an end-to-end keyboard replay. The expected pixels use analytical door distances and the project's own overlay routine in far-to-near order. Fix direction: retain/composite all visible open-door intersections in owned code. Evidence and exact build/run commands: `reviews/door-repro.md`, `probes/multiple_doors/probe.c`, `shipped.stdout`, `shipped.columns.csv`. No fix applied.

### Confirmed build/tooling findings

**B-01 — Low: `make norm` falsely reports success when Norminette is unavailable.** `Makefile:162` captures output without checking the command status. Reproduction in the audit copy: `PATH=/usr/bin:/bin make norm` exits **0**, prints `norminette: not found`, then `norm clean`. This does not mean the current source violates Norm: direct installed Norminette passes all 94 files. Recommendation: check the tool exit status as well as diagnostics. Evidence: `evidence/build/14-norm-missing-tool.log`.

**B-02 — Informational under the school's fixed-library policy: changed MiniLibX sources do not rebuild the library.** `Makefile:138` gives `minilibx/libmlx.a` no source/header prerequisites. Before the fixed-library clarification, the audit touched only the mtime of `minilibx/mlx_xpm.c` in the temporary copy, then restored it; no vendor contents were changed. `make all bonus` exited 0 but changed neither the archive nor either binary. Since vendor editing is forbidden, this is a reproducible build limitation, not a requested vendor fix or a current submission blocker. Project headers/libft rebuild correctly and a clean build succeeds. Evidence: `evidence/build/results.json`, check `13-vendor-source-expected`.

### Confirmed error-handling and dependency findings

**P-02 — Medium, both parsers: matching I/O failures can accept an unread scene suffix.** `srcs/parse/parse.c:65–74` and `srcs_bonus/parse/parse_bonus.c:65–74` count bytes until `read()` stops, without distinguishing EOF from error. GNL also returns NULL on read failure. A valid 4096-byte scene prefix followed by `INVALID_SUFFIX` is correctly rejected on a normal read (rc 1). With an audit-only read wrapper returning `EIO` at offset 4096 in both passes, both actual parsers accept the prefix and return 0. The two byte counts agree even though reading failed twice. This requires an I/O failure or comparable changing input, not an ordinary malformed regular file. Fix direction: propagate pre-scan read errors as hard errors rather than deferring them; preserve an explicit read-error outcome where feasible. No fix applied. Evidence: `dependency_probes.py`, `evidence/dependency/*-read-failure.*`, `*-full-read-control.*`, `read_failure.c`. The wrapper is restricted by fixture inode; project sources remain unchanged.

**D-01 — High-impact dependency limitation: malformed XPM headers can crash school MiniLibX before returning NULL.** `minilibx/mlx_xpm.c:165–168` accesses four tokens without validating their presence. An XPM whose first quoted string is just `"1"` causes SIGSEGV in `strtol`/`atoi` reading address 0. A `"0"` control returns NULL normally. Direct calls to the unchanged bundled loader reproduce this; Valgrind traces the invalid read through `mlx_int_parse_xpm` and `mlx_xpm_file_to_image`. A zeroed context was supplied because these malformed-header branches occur before any image/display access; this is a loader-level reproduction, not a completed real-window cub3D run.

Both variants pass configured files to this API at `srcs/init/textures.c:25–26` / `srcs_bonus/init/textures_bonus.c:25–26`, so their NULL check cannot handle a loader crash. Do **not** modify school MiniLibX. The possible owned-code mitigation is to validate supported XPM structure and safe dimensions before invoking it, then emit `Error` for unsupported/malformed data. This small-header failure does not require enormous allocations. Other statically suspect malformed raster/dimension cases have not been dynamically exhausted and are not counted as additional confirmed defects. Evidence: `evidence/dependency/short-header.xpm`, `xpm_header_driver.c`, `xpm-short-header.*`, `xpm-short-valgrind.stderr`. Core dumps were disabled.

**D-02 — Unverified portability limitation:** owned pixel access reads/writes four bytes although offsets use `bpp/8`. MiniLibX supports lower-depth TrueColor visuals; 16-bit output could be incorrect. No depth-16 server was available, and no defect in the normal 24-bit-depth/32-bpp path is claimed. Do not change vendor code; any support decision/format guard belongs in the project.

### Confirmed tester defects and coverage gaps

The main `--all` result is green, but the following weaknesses were independently demonstrated or established by complete code inspection. They are tester findings, not proof that the current corresponding game feature is broken.

| ID / severity | Location and problem | Evidence / correction direction |
|---|---|---|
| T-01 Medium | `tester/run.sh:49–75`: advertised `--bonus` mode never initializes its headless binaries | Unmodified isolated run: **14 passed, 74 failed**, rc 1; early checks execute an empty binary (127). Build the needed binaries before entering bonus-only sections |
| T-02 Medium | `tester/bonus/30_mouse.sh:150–161`: mouse/arrow mismatch becomes a note followed by `ok` | Negating only the mouse rotation passes all **7** checks in the tested prefix. Independent hashes prove right motion becomes the normal left view. Require matching direction and bounded angle/pixel error |
| T-03 Medium | `tester/mandatory/90_eval.sh:121–125`: five snapshots are mistaken for five redraws | A draw-once mutant passes both selected redraw checks; independent `MLX_REPORT` records **one blit** for five ticks. Measure actual redraws and independently provoke loss of window contents |
| T-04 Medium | `tester/mandatory/50_memory.sh:178–185`: far-wall fixture faces the nearby wall | Every ray has distance **0.5**. Changing only N to S gives center distance **1999.5**, reaching the intended zero-height-before-clamp case. This audit's independent 3005-wide sanitizer scene covers that boundary |
| T-05 Medium | `tester/lib/common.sh:238–251`: rejection helper accepts lone `Error`, stdout-only output and exit 2/123 | Exact helper accepts all three invalid contracts; proper positive and missing-Error negative controls work. Check stderr, an explicit explanation, and the documented exit contract separately |
| T-06 Medium, static | `tester/mandatory/90_eval.sh:443–447`: bonus map-parity fixtures lack required DO/OD | Map-level faults can fail at missing configuration before bonus map validation. Add valid bonus headers to each intended map-error fixture |
| T-07 Medium, static | `tester/bonus/20_minimap.sh:209–219`: northward marker drift is checked only on x | Measure y displacement and the marker's actual offset from viewport center; separate tile-scroll checks do not prove marker placement |
| T-08 Coverage limit | `tools/x11_probe.c:192–203`: only final size is checked | A refused intermediate shrink can leave pixels untouched. Confirm actual shrink before restoration; uniform starting patches cannot prove repaint |
| T-09 Coverage limit | Flat path-colored graphics stub | Main suite cannot detect actual wall texel mirroring/scaling or alpha-keyed multi-door layering. Asset parsing checks file content, not how the renderer samples it |

Mutation evidence and exact standalone commands are in `harness_probes/run.py`, `harness_probes/artifacts/`, and `reviews/harness.md`. Mutants are separate `/tmp` files; original and frozen sources were not edited.

To supplement T-09, this audit linked the unchanged mandatory renderer into a separate in-memory texture probe: **16 cases / 120 literal pixel assertions passed**. A 7×5 coordinate-encoded texture and padded strides exercise four cardinal faces, both horizontal mirror directions, all five vertical texture rows, near-wall clipping and floor/ceiling boundaries. An isolated fixed-texel mutant fails all **104 texture assertions**, while its 16 background controls still pass. Expected samples are hand-computable cardinal intersections, not another implementation of the DDA. This is bounded sampling coverage, not an exhaustive off-axis, every-format or real-X test. Evidence: `reviews/wall-texture-repro.md`, `probes/wall_texture/summary.json` and pixel CSVs.

Additional inspected limitations: the nominal corner memory fixture stops at `(2.29,2.08)` from `(2.5,2.5)`, far from the boundary at 1 (other wall/corner tests partly compensate); allowed-function checking omits bonus objects and uses a broad allowlist (this audit independently checked both symbol closures); malformed-color matrix primarily covers F (this audit checked both F/C); many frame runs lack local timeout/status checks; fd helper checks total count rather than descriptor identity; allocation-event equality does not prove live-memory stability; some bonus inventory/footprint lines report declared constants or unconditional claims. These limits are distinguished from the independently passing checks above.

**Allocation-test suspicion resolved, not a confirmed defect.** The existing sweep counts 117 mandatory / 123 bonus `malloc` calls without snapshots and 119 / 125 with snapshots. The extra calls are exclusively the snapshot FILE allocation and its stdio buffer, after all project allocations. Failing the FILE allocation produces no PPM; failing the buffer allocation still produces an identical PPM. No project allocation is omitted or renumbered. Although the preload also affects `timeout`, controls at failure positions 1–125 (plus 220–225) all reach the child on this machine, and `exec` resets the child's counter. Thus no false pass/failure from this arrangement was demonstrated; the preliminary P2 concern in historical reviewer notes is explicitly withdrawn. Restricting instrumentation to the child would still reduce wrapper dependence. Evidence: `harness_probes/artifacts/oom-baseline-counts.json`, `oom-tail-injections.json`, related trace/control logs and the final section of `reviews/harness.md`.

### Visualizer and documentation

All project deep dives, tester/visualizer documentation and visualizer sources were read. Reproductions are in `probes/docs_visualizer/summary.json`, with stdout/stderr and fixtures; full review: `reviews/docs-visualizer.md`.

| ID / severity | Confirmed auxiliary defect | Observed behavior |
|---|---|---|
| V-01 Medium | `visualizer/run.sh:83` overrides explicit w/h/plane options with appended defaults | `plane=0.20` still prints 0.66 / about 67° through wrapper; direct Python prints 0.20 / about 23°. Explicit 64×48 likewise becomes 1280×720 |
| V-02 Medium | `visualizer/lib/cubview.py:138` omits doors from closure checks | Map `11D11 / 1N001 / 11111` is reported sealed although opening its boundary door creates a hole and the actual bonus parser rejects it |
| V-03 Low | `cubview.py:475–481` infers hit axis from the overwritten DO texture name | Eastward door trace correctly shows an x-line, but prose says a horizontal line / northward travel |
| V-04 Low | `cubview.py:373,411` uses Python negative floor division where C truncates toward zero | At distance 3.5, height 205, H=720: visualizer gives start row 257, actual C row 258 |
| V-05 Low | `cubview.py:179` stops DDA at 10,000 iterations without requiring a wall hit | Valid 10005-wide corridor reports floor `(10001,1)` as the wall; true wall is `(10004,1)` |
| V-06 Low | Numeric visualizer options lack validation | `step=0` produces an uncaught `ValueError` traceback |

Documentation corrections to consider, without modifying those files in this audit: tester README promises exact exit 1 and says file maps accept runtime `d`; parsing deep dive omits retained `row_len` and describes six texture paths even for mandatory four; stale "twelve fixtures" anchor now points to a "fifteen fixtures" heading; blanket claims that an open map must hang contradict bounds-as-wall checks; geometric coverage claims exceed the flat-texture/fixture-specific oracles. These do not change the subject's v11 requirements or establish additional game failures.

## Results and evidence ledger

| ID | Check | Result | Evidence |
|---|---|---|---|
| SETUP-01 | Read evaluation scale | Complete | Full cached scale read before source/build review |
| SETUP-02 | Isolate project and shared tools | Complete | Three matching manifests; paths above |
| SETUP-03 | Check original tracked files | Complete | 397 tracked files; none missing |
| STATIC-01 | Mandatory and bonus project code | Complete | Both headers; 36 project C files; parser/main/cleanup and render/events/init review notes |
| STATIC-02 | Reachable libft and relevant MLX | Complete | 14 transitively linked libft C files; MLX loader/image/window/event boundary family; archive-symbol verification remains in build gate |
| STATIC-03 | Build rules, maps and documentation | Complete for declared scope | Project/library Makefiles, all 17 shipped maps, all 9 project deep dives, project/vendor README, tester/visualizer code and documentation read; coverage details in reviewer notes |
| BUILD-01 | Clean mandatory and bonus builds | Pass | `make --trace all bonus`, rc 0; all 83 observed owned/libft compile/link commands contain `-Wall -Wextra -Werror` |
| BUILD-02 | Direct Norminette | Pass | 94 `OK!` files; rc 0, `evidence/build/05-norm.log` |
| BUILD-03 | No relink and dependency rebuilds | Pass except B-02 | Nanosecond binary/object/archive mtimes unchanged on repeated make; both project headers and libft source edits rebuild correctly |
| BUILD-04 | `clean`, `fclean`, `re`, bonus targets | Pass | Commands rc 0; expected binary/archive/build-directory states verified in isolated copy |
| BUILD-05 | Undefined symbols, both binaries and owned objects | Pass | Both `nm -u` outputs inspected; reachable libft closure is exactly the 14 reviewed files. Owned external calls are allowed C/math/MLX functions; `_GLOBAL_OFFSET_TABLE_` and `__stack_chk_fail` are compiler-generated. Other X11/libc imports originate in MiniLibX |
| BEHAV-01 | Independent parser/CLI/headless matrix | Pass | `behavior.py`; 600 cases plus 4 successful probe builds, `evidence/behavior/results.json`. 246 map fixtures per variant compared to a separate void-flood oracle; F/C boundary and malformed-number matrices, missing/duplicate fields, NUL input, argc/extension failures, shipped maps and no-display errors |
| ASSET-01 | Shipped XPM structure | Pass | All 10 files have consistent dimensions, palette and raster references; `evidence/behavior/assets.json`. This is structural validation, not real-window rendering verification |
| DYNAMIC-01 | Address/UB/float-cast sanitizers | Pass, bounded scope | 28 scenarios across both variants: shipped maps, a real >3000-cell ray, near-wall/corner movement, event replay, init/window/frame/partial-texture failures and bad maps. All reachable libft C files instrumented. `evidence/dynamic/sanitizer-results.json`; leak detector disabled for stated environment limitation |
| DYNAMIC-02 | Direct Valgrind memory and descriptors | Pass | 14 scenarios, both variants; normal/event/error/partial-init cleanup. `--leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --track-fds=yes --error-exitcode=97`; 0 errors, all heap freed, only 3 standard fds. Actual binary passed directly, no wrapper under Valgrind |
| TESTER-01 | Full existing suite | 366 pass / 0 fail / 2 skip | `bash tester/run.sh --all`, rc 0, 322.63s, `evidence/tester/full-all.log`. DISPLAY unset; skipped real-X checks are not passes. Suite ran alone, with outer process-group timeout and all writes inside isolated copy/scratch |
| RENDER-01 | Multiple open-door layering | Defect reproduced | P-01; both controlled texture and shipped OD pixels |
| IO-01 | Scene read-error propagation | Defect reproduced | Both variants accept valid prefix after two simulated EIO results; ordinary full-read controls reject suffix |
| DEP-01 | Malformed vendor XPM header | Dependency crash reproduced | Loader-level SIGSEGV and Valgrind NULL-read trace; immutable school library, project-boundary mitigation only |
| TESTER-02 | Mutation and helper negative controls | Gaps confirmed | T-01 through T-05 reproduced independently; T-06 through T-09 inspected, qualified above |
| VIS-01 | Visualizer standalone checks | 6 auxiliary defects | V-01 through V-06, exact fixtures/outputs retained |
| RENDER-02 | Coordinate-encoded wall texture sampling | Pass with negative control | 16 cases / 120 assertions pass; fixed-texel mutant correctly fails 104 texture assertions; stride/clipping/cardinal UV scope as described above |
| PERF-01 | Headless timing samples | Within suite budgets | Full-suite log: 60 frames in 600 ms; mandatory 300×300 map about 10 ms/frame, bonus about 12 ms/frame. These are local headless timings, not proof of real desktop frame rate or subjective smoothness |
| DRIFT-01 | Original and frozen file manifests | Unchanged | All 399 original files excluding this report match baseline hashes, sizes and modes; frozen pristine also matches. `evidence/drift-check.json` |
| OOM-01 | Existing allocation sweep and detector review | Pass with qualified scope | Suite: mandatory 117 points (110 errors / 7 unchanged), bonus 123 (114 errors / 9 unchanged). Additional traces establish no omitted project malloc point; snapshot-only tail and wrapper controls documented above |

## Verdict and remaining verification boundaries

The reviewed snapshot compiles cleanly, meets the checked Norm/function/build requirements, and passes the stated normal/malformed-input and memory checks. It is **not defect-free**: P-01 and P-02 are reproduced owned-code issues, D-01 is a reproduced immutable dependency failure with an exposed project input path, and the tester's green totals overstate several behaviors. Prioritize malformed-texture handling and honest test assertions, then parser read-error propagation and bonus door layering, according to the intended evaluation scope. No grade is predicted.

Actual window expose/minimize/restore/resize, real keyboard auto-repeat and queued mouse behavior, close-button interaction, native XPM/image rendering, real-X resource usage and subjective smoothness remain unverified because the sandbox rejects the X socket connection. Stub-driven callback tests are not a substitute for these checks. Loader-header tests and direct rendering probes establish only their stated boundaries. Lower-depth/endian graphics portability is unverified. The executable is single-threaded, so thread-race tools are not applicable to owned code. Extreme multi-gigabyte scenes, file-replacement races and every allocation failure inside external X11/vendor internals were not exhaustively tested.

The bonus implements collision, minimap, doors and mouse rotation; animated sprites are not implemented and are an optional omitted bonus feature, not a mandatory defect. No bonus-score guarantee is made.

All changes were confined to this authorized report and `/tmp` artifacts. The existing suite cleaned its working copy on exit. Original `Defense/`, sources, libraries, Makefiles, assets and other documentation were not modified; no commit, push, network fetch or dependency installation occurred. Detailed reviewer checkpoints remain in `reviews/parser.md`, `render.md`, `harness.md`, `docs-visualizer.md`, `door-repro.md` and `wall-texture-repro.md`. Completed tests should not be rerun merely because a session was reset.
