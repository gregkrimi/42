# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    90_eval.sh                                         :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 90 — the evaluation sheet, item by item.
#
#  The earlier sections test the project.  This one walks the grading scale in
#  its own order, so that a defence can be rehearsed against exactly what will
#  be asked — and so that the items a script CANNOT stand in for are named out
#  loud rather than quietly skipped.
#
#  Several blocks of this sheet are all-or-nothing: "Execute the N following
#  tests.  If at least one fails, this means that no points will be awarded for
#  this section."  Those are marked as such.

section "Eval sheet — Executable name (pass/fail for the whole defence)"

make >/dev/null 2>&1
if [ -x ./cub3D ]; then
	ok "SHEET: the executable is named cub3D"
else
	ko "SHEET: no executable named cub3D" \
		"the scale's invalid-compilation flag applies"
fi

#  To the nanosecond, and only with a binary to compare: whole seconds let a
#  Makefile that relinks on every make pass 10 times out of 10 (2026-10-06;
#  see section 00).
c3_t0=$(stat -c %.9Y ./cub3D 2>/dev/null)
make >/dev/null 2>&1
if [ -n "$c3_t0" ] && [ "$c3_t0" = "$(stat -c %.9Y ./cub3D 2>/dev/null)" ]
then
	ok "SHEET: make does not relink"
else
	ko "SHEET: make relinks" "the scale's invalid-compilation flag applies"
fi

section "Eval sheet — Configuration file (pass/fail for the whole defence)"

#  "Check that you can configure ALL the following elements in the
#   configuration file.  The formating has to be as described in the subject."
c3_scene s90 '1111111
1000001
1000001
100N001
1000001
1111111
' >/dev/null

for c3_id in NO SO WE EA F C; do
	if grep -q "^$c3_id " "$T/s90.cub"; then
		ok "SHEET: $c3_id can be set in the scene file"
	else
		ko "SHEET: $c3_id is not settable" "the fixture is wrong"
	fi
done
c3_acc "$T/s90.cub" "SHEET: the map can be set in the scene file"

#  "Also, check that the program returns an error and exits properly when the
#   configuration file is misconfigured (for example an unknown key, double
#   keys, an invalid path..) or if the filename doesn't end with the .cub
#   extension.  If not, the defense is over..."
{ printf '%s\n' "$C3_HDR"; printf 'ZZ ./x.xpm\n'; \
	printf '111\n1N1\n111\n'; } > "$T/s90_unknown.cub"
c3_rej "$T/s90_unknown.cub" "SHEET: an unknown key is an error"

{ printf '%s\n' "$C3_HDR"; printf 'NO ./textures/north.xpm\n'; \
	printf '111\n1N1\n111\n'; } > "$T/s90_double.cub"
c3_rej "$T/s90_double.cub" "SHEET: double keys are an error"

{ printf '%s\n' "$C3_HDR" | sed 's|./textures/north.xpm|/no/such/file.xpm|'; \
	printf '111\n1N1\n111\n'; } > "$T/s90_path.cub"
c3_rej "$T/s90_path.cub" "SHEET: an invalid path is an error"

cp "$T/s90.cub" "$T/s90.scene"
c3_rej "$T/s90.scene" "SHEET: a filename not ending in .cub is an error"

section "Eval sheet — Technical elements of the display (all-or-nothing)"

#  "A window must open at the launch of the program."
c3_win=$(c3_stub_line "$T/s90.cub")
if printf '%s' "$c3_win" | grep -qE 'windows=[1-9]'; then
	ok "SHEET: a window opens at launch"
else
	ko "SHEET: no window was opened" "$c3_win"
fi

#  "An image representing the inside of a maze must be displayed inside the
#   window."  Displayed means BLITTED, not merely drawn into an image the
#   program then forgets to put on screen — a distinction that is invisible in
#   a screenshot of a correct program and obvious in one of a broken one.
if printf '%s' "$c3_win" | grep -qE 'blits=[1-9]'; then
	ok "SHEET: the image is put to the window (blits > 0)"
else
	ko "SHEET: nothing was blitted to the window" "$c3_win"
fi

c3_snap "s90" "$T/s90.cub"
c3_n90=$(c3_frame colors "$T/s90000.ppm" | wc -l)
if [ "${c3_n90:-0}" -ge 3 ]; then
	ok "SHEET: the image has walls, floor and ceiling ($c3_n90 colours)"
else
	ko "SHEET: the image is flat" "$c3_n90 colour(s) — no maze is shown"
fi

#  "Hide all or part of the window ... then minimize the windows and maximize
#   it back.  In all cases, the content of the window must remain consistent."
#
#  A redraw is what makes that true, and the mechanism is a loop hook: the
#  frame is recomputed continuously rather than painted once at start-up.  A
#  program that draws only in response to a key would come back blank from a
#  minimise, and that is checkable here — render_frame must run on its own.
#  Counted from the stub's own blit counter, not from the snapshot files: the
#  stub writes one snapshot per loop tick whether or not anything was drawn,
#  so a program that drew once passed with five identical files (2026-10-12).
c3_snap "s90b" "$T/s90.cub" "" 5
c3_frames=$(MLX_REPORT=1 MLX_LOOPS=5 "$CUB" "$T/s90.cub" 2>&1 >/dev/null \
	| grep -o 'blits=[0-9]*' | head -1 | cut -d= -f2)
if [ "${c3_frames:-0}" -ge 5 ]; then
	ok "SHEET: the frame is redrawn continuously ($c3_frames frames from a \
5-tick loop), so an expose repaints consistently"
else
	ko "SHEET: the program does not redraw on its own" \
		"only $c3_frames frame(s) — a minimise/restore would leave it stale"
fi

#  ...and every one of those redraws must be IDENTICAL when nothing moved.
#  A loop hook that accumulates state would drift, and the grader would see the
#  window change while they were not touching it.
c3_drift=0
for c3_f in "$T/s90b"*.ppm; do
	cmp -s "$T/s90b000.ppm" "$c3_f" || c3_drift=$((c3_drift + 1))
done
if [ "$c3_drift" -eq 0 ]; then
	ok "SHEET: repeated redraws are identical when nothing moves"
else
	ko "SHEET: $c3_drift redraw(s) differ with no input" \
		"the view drifts on its own"
fi

section "Eval sheet — User basic events (all-or-nothing)"

c3_rc=$(MLX_KEYS="$C3_ESC" "$CUB" "$T/s90.cub" >/dev/null 2>&1; echo $?)
if [ "$c3_rc" -eq 0 ]; then
	ok "SHEET: ESC closes the window and exits cleanly"
else
	ko "SHEET: ESC exited with status $c3_rc" "a clean exit is status 0"
fi

c3_rc=$("$CUB" "$T/s90.cub" >/dev/null 2>&1; echo $?)
if [ "$c3_rc" -eq 0 ]; then
	ok "SHEET: the red cross closes the window and exits cleanly"
else
	ko "SHEET: the destroy hook exited with status $c3_rc" "must be 0"
fi

#  "Press the four movement keys ... Each key press must render a visible
#   result on the window".
c3_scene s90m '111111111
100000001
100010001
100000001
100000001
1000N0001
111111111
' >/dev/null
for c3_k in "$C3_W" "$C3_A" "$C3_S" "$C3_D"; do
	rm -f "$T/s90k"*.ppm
	MLX_SNAP="$T/s90k" MLX_KEYS="$c3_k" MLX_LOOPS=1 "$CUB" "$T/s90m.cub" \
		>/dev/null 2>&1
	if [ -f "$T/s90k001.ppm" ] \
		&& ! cmp -s "$T/s90k000.ppm" "$T/s90k001.ppm"; then
		ok "SHEET: key $c3_k renders a visible result"
	else
		ko "SHEET: key $c3_k rendered no visible result" \
			"the frame is unchanged"
	fi
done

section "Eval sheet — Movements (all-or-nothing)"

#  "The player's spawning orientation on the first image must be in accordance
#   with the configuration file, test for each cardinal orientation."
#
#  Checked against the oracle rather than by eye: each spawn character must
#  produce exactly the set of wall faces a player facing that way would see.
#  A swapped N/S would still render a plausible maze.
for c3_d in N S E W; do
	c3_scene "s90_$c3_d" "$(printf '111111111
100000001
100010001
100000001
100000001
1000N0001
111111111
' | tr 'N' "$c3_d")" >/dev/null
	c3_snap "s90f_$c3_d" "$T/s90_$c3_d.cub"
	c3_g=$(c3_faces "$T/s90f_${c3_d}000.ppm" "$T/s90_$c3_d.cub")
	c3_e=$(c3_faces_expected "$T/s90_$c3_d.cub")
	if [ -z "$c3_e" ]; then
		ko "SHEET: spawning $c3_d faces the right way" \
			"the oracle predicted nothing — nothing was measured"
	elif [ "$c3_g" = "$c3_e" ]; then
		ok "SHEET: spawning $c3_d faces the right way (sees $c3_g)"
	else
		ko "SHEET: spawning $c3_d faces the wrong way" \
			"expected [$c3_e], got [$c3_g]"
	fi
done

#  "Press the left arrow then the right arrow ... W then S ... A then D" — each
#  pair must return the view to where it started.
c3_pair()
{
	rm -f "$T/s90p"*.ppm
	MLX_SNAP="$T/s90p" MLX_KEYS="$2" MLX_LOOPS=1 "$CUB" "$T/s90m.cub" \
		>/dev/null 2>&1
	if [ -f "$T/s90p002.ppm" ] \
		&& ! cmp -s "$T/s90p000.ppm" "$T/s90p001.ppm" \
		&& cmp -s "$T/s90p000.ppm" "$T/s90p002.ppm"; then
		ok "SHEET: $1"
	else
		ko "SHEET: $1" "the pair did not move and come back"
	fi
}
c3_pair "left then right rotates back" "$C3_LEFT,$C3_RIGHT"
c3_pair "W then S returns in a straight line" "$C3_W,$C3_S"
c3_pair "A then D returns in a straight line" "$C3_A,$C3_D"

#  "During those four movements, was the display smooth?"
#
#  Smooth is a human word, and the closest machine version is: how long does
#  one frame take.  60 frames per second is 16.7 ms; anything under that is
#  "playable" by the sheet's standard.
#  The run must also SUCCEED: a binary that crashes at start-up, or a scene
#  the parser refuses, "renders 60 frames" in a few milliseconds, and this
#  timed the exit instead of the frames (2026-10-06).
c3_t=$(date +%s%N)
MLX_LOOPS=60 "$CUB" "$T/s90m.cub" >/dev/null 2>&1
c3_trc=$?
c3_ms=$(( ($(date +%s%N) - c3_t) / 1000000 ))
c3_per=$(( c3_ms / 60 ))
if [ "$c3_trc" -ne 0 ]; then
	ko "SHEET: the timed 60-frame run did not succeed" \
		"exit $c3_trc — the time measured is not the frames' time"
elif [ "$c3_per" -le 16 ]; then
	ok "SHEET: 60 frames in ${c3_ms} ms — ${c3_per} ms each, above 60 fps"
else
	ko "SHEET: a frame takes ${c3_per} ms" "below 60 fps; the sheet asks \
whether the display is smooth"
fi

#  ... and on a map the grader brings, not the one this suite chose?
#
#  The check above uses a 9x7 map, and that is how a slow bound check got
#  through: is_wall measured the row with ft_strlen on every DDA step, so a
#  frame cost row length times ray length.  On a 300x300 room a frame took
#  ~250 ms (4 fps, the bonus 2 fps) while the 9x7 map stayed well under 16 ms.
#  So the same 60 frames are timed on a 300x300 room and compared with the
#  small map: a ratio, not an absolute, so a slower machine slows both sides.
c3_room300=$(python3 -c "
W = 300
print('1' * W)
for i in range(W - 2):
    print('1' + ('E' if i == W // 2 else '0') + '0' * (W - 3) + '1')
print('1' * W)")
c3_ms60()
{
	local t
	t=$(date +%s%N)
	MLX_LOOPS=60 "$1" "$2" >/dev/null 2>&1 || { echo FAIL; return; }
	echo $(( ($(date +%s%N) - t) / 1000000 / 60 ))
}
c3_scale()
{
	local small big
	small=$(c3_ms60 "$1" "$2")
	big=$(c3_ms60 "$1" "$3")
	#  A failed run is not a fast one: a 300x300 map the parser refused used
	#  to time its own rejection, a few ms, and pass (2026-10-06).
	if [ "$small" = FAIL ] || [ "$big" = FAIL ]; then
		ko "$4 the frame-time comparison could not run" \
			"a timed run did not exit 0 (9x7: $small, 300x300: $big)"
	elif [ "$big" -le $(( 3 * small + 5 )) ]; then
		ok "$4 a 300x300 map costs ${big} ms a frame (9x7: ${small} ms)"
	else
		ko "$4 a 300x300 map costs ${big} ms a frame" \
			"against ${small} ms on the 9x7 map: frame time grows with the map"
	fi
}
c3_scene s90big "$c3_room300" >/dev/null
c3_scene_bonus s90mb "$(sed -n '/^[1 ]/,$p' "$T/s90m.cub")" >/dev/null
c3_scene_bonus s90bigb "$c3_room300" >/dev/null
c3_scale "$CUB" "$T/s90m.cub" "$T/s90big.cub" "SHEET:"
c3_scale "$CUBB" "$T/s90mb.cub" "$T/s90bigb.cub" "PARITY: in the bonus binary too,"

section "Eval sheet — Walls (all-or-nothing)"

#  "The wall's texture vary depending on which compass point the wall is
#   facing."  Section 30 proves this per column against the oracle; here it is
#   restated as the sheet asks it — do the four identifiers actually reach four
#   different textures?
c3_scene s90w '111111111
100000001
100010001
100000001
100000001
1000E0001
111111111
' >/dev/null
c3_snap "s90w" "$T/s90w.cub"
c3_seen=$(c3_faces "$T/s90w000.ppm" "$T/s90w.cub")
if [ "$(printf '%s' "$c3_seen" | wc -w)" -ge 2 ]; then
	ok "SHEET: more than one wall texture is visible at once ($c3_seen)"
else
	ko "SHEET: only one texture is ever drawn" \
		"the faces do not vary: $c3_seen"
fi

#  "Check that if you modify the path of a wall texture in the configuration
#   file, it modifies the rendered texture when the program is re-executed."
#  THE EDITED TEXTURE MUST BE ONE THAT IS ACTUALLY ON SCREEN.
#
#  This fixture spawns the player facing EAST, and a player facing east never
#  sees an east-facing wall surface — they see WE and NO faces.  Editing EA
#  therefore changes nothing, correctly, and an earlier version of this check
#  reported that as "the path is ignored".
#
#  So the texture to edit is chosen from what the frame actually drew, which
#  also makes the check robust if the fixture ever changes.
c3_vis=$(printf '%s' "$c3_seen" | awk '{print $1}')
c3_oldpath=$(grep -E "^$c3_vis " "$T/s90w.cub" | awk '{print $2}')
sed "s|^$c3_vis $c3_oldpath|$c3_vis ./textures/stone.xpm|" "$T/s90w.cub" \
	> "$T/s90w2.cub"
c3_snap "s90w2" "$T/s90w2.cub"
c3_differ "$T/s90w000.ppm" "$T/s90w2000.ppm"
case $? in
	0) ok "SHEET: changing the $c3_vis texture path changes the render" ;;
	1) ko "SHEET: changing a texture path did not change the render" \
		"edited $c3_vis (which IS drawn here) and the frame is unchanged" ;;
	*) ko "SHEET: changing the $c3_vis texture path changes the render" \
		"a frame is missing — nothing was measured" ;;
esac

#  "Also check that if you set a non-existent path it raises an error."
sed 's|^EA ./textures/east.xpm|EA ./textures/ghost.xpm|' "$T/s90w.cub" \
	> "$T/s90w3.cub"
c3_rej "$T/s90w3.cub" "SHEET: a non-existent texture path raises an error"

#  "Check that the floor and ceiling colors are well handled when you modify
#   them in the configuration file."
sed 's/^F 220,100,0/F 7,8,9/; s/^C 30,30,80/C 10,11,12/' "$T/s90w.cub" \
	> "$T/s90w4.cub"
c3_snap "s90w4" "$T/s90w4.cub"
c3_b=$(c3_frame bands "$T/s90w4000.ppm" "$T/s90w4.cub")
if [ "$(printf '%s\n' "$c3_b" | awk '$1=="ceiling"{print $2}')" -gt 0 ] \
	&& [ "$(printf '%s\n' "$c3_b" | awk '$1=="floor"{print $2}')" -gt 0 ]; then
	ok "SHEET: edited floor and ceiling colours both appear in the render"
else
	ko "SHEET: an edited colour does not appear" "$c3_b"
fi

section "Eval sheet — Error management (all-or-nothing)"

#  "Run the program using numerous arguments and random values.  Even if the
#   program doesn't require any arguments, it is critical that those arguments
#   don't alternate or create unhandled errors."
#  None of these is a valid scene, so "handled" means refused: exit 1 with
#  "Error" first.  Exit 0 used to pass as well — but exit 0 here is the
#  program RUNNING on a garbage argument, the opposite of handling it.
c3_arg()
{
	local rc out
	out=$(timeout 10 "$CUB" "$@" 2>&1 >/dev/null)
	rc=$?
	if [ "$rc" -ge 124 ]; then
		ko "SHEET: arguments [$*] hung or crashed" "exit $rc"
	elif [ "$rc" -ne 1 ]; then
		ko "SHEET: arguments [$*] exited with $rc" \
			"none of these is a scene: 1 with \"Error\" is the only answer"
	elif [ "$(printf '%s\n' "$out" | head -1)" != "Error" ]; then
		ko "SHEET: arguments [$*] exited 1 without \"Error\" first" \
			"$(printf '%s' "$out" | head -1)"
	else
		ok "SHEET: arguments [$*] are refused with Error"
	fi
}
c3_arg
c3_arg ""
c3_arg "  "
c3_arg "-"
c3_arg "--"
c3_arg "../../../etc/passwd"
c3_arg "$(printf 'x%.0s' $(seq 1 4000)).cub"
c3_arg "$T/s90.cub" extra
c3_arg a b c d e f g h
c3_arg $'\t\n.cub'
c3_arg "/dev/null"
c3_arg "/dev/zero"

#  /dev/zero deserves a word: it is an endless stream of NUL bytes with no
#  newline, so a reader that grows a line until '\n' will grow forever. The
#  extension check refuses it first, which is the right answer and also the
#  reason this is not a hang.

#  "Modify the map.  The program must not show any strange behaviors and it
#   must stay functional if the map is well configured, if not it must raise an
#   error."  Sections 20 and 10 do this exhaustively; the sheet's phrasing is
#   restated here with the project's own shipped maps, which is what a grader
#   will actually open.
for c3_m in maps/*.cub; do
	[ -f "$c3_m" ] || continue
	c3_rc=$(timeout 15 env MLX_LOOPS=1 "$CUB" "$c3_m" >/dev/null 2>&1; echo $?)
	if [ "$c3_rc" -eq 0 ] || [ "$c3_rc" -eq 1 ]; then
		ok "SHEET: $(basename "$c3_m") is handled (exit $c3_rc)"
	else
		ko "SHEET: $(basename "$c3_m") exited with $c3_rc" \
			"neither a clean run nor a clean error"
	fi
done

for c3_m in maps/bad/*.cub; do
	[ -f "$c3_m" ] || continue
	c3_rej "$c3_m" "SHEET: maps/bad/$(basename "$c3_m") raises an error"
done

#  THE SAME SET, THROUGH THE BONUS BINARY.
#  "The evaluation of mandatory and bonus parts is conducted separately", and
#  the sheet will only look at bonuses once "your error management must be
#  flawless".  The bonus half has its own parse_validate, its own error.c and
#  its own main, so a rule tightened on one side and not the other is invisible
#  to every check above — all of which run $CUB.  Parity is a standing part of
#  the audit, and until now nothing in the suite ran the mandatory error set
#  through cub3D_bonus.
#
#  The bonus parser accepts strictly more than the mandatory one ('D'/'d'
#  doors, the DO/OD identifiers), so these files must still be refused: none of
#  them fails for a reason the bonus relaxes.
#
#  Each file gets the DO/OD lines first. Without them every one stopped at the
#  bonus's "missing element" before its map was even read, so a map rule
#  dropped from the bonus validator would have gone unseen (2026-10-12).
for c3_m in maps/bad/*.cub; do
	[ -f "$c3_m" ] || continue
	{ printf 'DO ./textures/door.xpm\nOD ./textures/door_open.xpm\n'
		cat "$c3_m"; } > "$T/parity_$(basename "$c3_m")"
	c3_rej "$T/parity_$(basename "$c3_m")" \
		"PARITY: the bonus binary also refuses maps/bad/$(basename "$c3_m")" \
		"$CUBB"
done

section "SHEET: the window's content survives being destroyed and restored"

#  THE ITEM, VERBATIM FROM THE SHEET
#    "Hide all or part of the window either by using another window or by
#     using the screen's borders, then minimize the windows and maximize it
#     back.  In all cases, the content of the window must remain consistent."
#  All-or-nothing, in the "Technical elements of the display" block.
#
#  Every one of those gestures ends the same way at the protocol level: X
#  throws the window's pixels away and asks the program for them back with an
#  Expose.  A shrink-then-regrow is the same destruction, reachable from a
#  script, so it stands in for the gesture a grader makes by hand.  cub3D
#  should pass this for a different reason than miniRT does — its
#  mlx_loop_hook repaints every frame rather than answering an Expose — and
#  that difference is worth having a check behind rather than an argument.
#
#  No display means SKIP, never a pass: an unrunnable check is an unknown.
c3_resize()
{
	local out rc
	out=$(X11_PROBE_KEY="${6:-}" bash "$REPO_ROOT/tools/x11_resize_check.sh" \
		"$PROJECT_DIR" "$2" "$3" "$4" "$5" 2>&1)
	rc=$?
	if [ "$rc" -eq 0 ]; then
		ok "$1"
	elif [ "$rc" -eq 1 ]; then
		ko "$1" "$out"
	else
		skip "$1" "$out"
	fi
}

c3_resize "the mandatory window keeps its image across a shrink and a regrow" \
	"" cub3D maps/test.cub "cub3D"
#  The bonus binary is graded separately and has its own main/init pair.
#
#  "m" first: the bonus warps the pointer into its window and turns the view on
#  any motion, so on a live desktop a hand on the mouse during the sweep rotated
#  the view between the probe's two samples — "content LOST" twice on
#  2026-09-28 for a window that repaints perfectly.  M releases mouse-look.
c3_resize "the bonus window keeps its image across a shrink and a regrow" \
	bonus cub3D_bonus maps/bonus.cub "cub3D (bonus)" m
make fclean >/dev/null 2>&1

section "What this suite cannot check, and says so"

#  Named rather than silently skipped. A check whose title claims more than its
#  body tests converts an unknown into a false green, which is worse than an
#  absent check.
note "\"Hide all or part of the window ... minimize and maximize it back\" \
is now driven for real by the section above, which destroys the window's \
pixels and asks for them back. What a script still cannot reproduce is a \
window manager's own iconify path, or a compositor that keeps a stale \
thumbnail of its own."
note "\"Roll your arm or your face on the keyboard\" is approximated in \
section 40 by replaying every keycode from 1 to 400 and 65360 to 65480 that \
the program does not handle; a physical keyboard can also \
produce key-repeat and modifier combinations this cannot."
note "\"Was the display smooth?\" is a human judgement. What is measured is \
the per-frame time under the headless stub, which has no X round-trip — so it \
is an upper bound on the project's own cost, not on what the grader will see."
note "The sheet's bonus block is scored 0-5 by a human reading the subject's \
list. tester/bonus/ tests whether each implemented bonus WORKS; how many \
points it is worth is not a machine's call."
ok "the suite's four blind spots are named above"
