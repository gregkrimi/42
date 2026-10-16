# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    10_doors.sh                                        :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Bonus section 10 — "Doors which can open and close."
#
#  The subject allows the scene format to change for the bonus: "You are
#  allowed to use other functions or add symbols on the map to complete the
#  bonus part as long as their use is justified during your evaluation.  You
#  are also allowed to modify the expected scene file format to fit your
#  needs."  This build adds 'D' (closed) and 'd' (open) to the map and the DO
#  and OD texture identifiers to the header.
#
#  A door is the bonus with the most ways to go quietly wrong, because all of
#  them still look like a door:
#    * it opens but never closes,
#    * it closes on top of the player, trapping them inside a wall,
#    * it blocks rays when open, or lets them through when shut,
#    * it can be operated through a wall from the next room.
#  Each of those is a separate check below.

section "The bonus scene format"

c3_bscene()
{
	printf '%s\n%s' "$C3_HDR_BONUS" "$2" > "$T/$1.cub"
}

c3_bscene door10 '1111111
1000001
100D001
1000001
100N001
1111111
'
c3_acc "$T/door10.cub" "a scene with DO and OD textures and a D cell is \
accepted" "$CUBB"

#  The two new identifiers must be required, exactly like the four original
#  ones — otherwise a scene missing them would render a door with no texture.
for c3_id in DO OD; do
	printf '%s\n' "$C3_HDR_BONUS" | grep -v "^$c3_id " > "$T/b_miss.cub"
	printf '1111111\n100D001\n100N001\n1111111\n' >> "$T/b_miss.cub"
	c3_rej "$T/b_miss.cub" "a bonus scene with no $c3_id element is refused" \
		"$CUBB"
done

#  A mandatory scene (no DO/OD) must be refused by the bonus binary, which is
#  the same requirement stated from the other side.
printf '%s\n111\n1N1\n111\n' "$C3_HDR" > "$T/b_mand.cub"
c3_rej "$T/b_mand.cub" "a mandatory scene is refused by the bonus binary" \
	"$CUBB"

#  'd' IS A RUNTIME STATE, NOT A SCENE CHARACTER, and the validator says so:
#  check_cell accepts CH_DOOR but not CH_DOOR_OPEN, so a scene file that
#  declares 'd' is refused.
#
#  That is a design choice the subject explicitly permits ("you are allowed to
#  ... add symbols on the map"), and it is self-consistent: a file declares a
#  door, and open/closed is something that happens while the program runs.  The
#  check asserts the behaviour that exists rather than the one an outsider
#  might assume — an earlier version of this section asserted the opposite and
#  failed a program that is right.
c3_bscene door_open10 '1111111
1000001
100d001
1000001
100N001
1111111
'
c3_rej "$T/door_open10.cub" "a scene declaring an already-open door 'd' is \
refused ('d' is a runtime state, not a map character)" "$CUBB"

#  A DOOR MUST BE ENCLOSED LIKE FLOOR, because the map is only read with every
#  door closed and the player can open any of them.  Open, a door is floor to
#  the player and to the rays, so a door on the outer wall is a hole to the
#  void.  This section used to say the opposite ("a closed door on the border
#  is fine") and tested a door that was not on the border at all, so nothing
#  ever put a door on the edge.  The audit of 2026-09-28 did: the scene was
#  accepted, and opening that door let a ray leave the grid, where the bonus
#  pick_texture read grid[-1] — SIGSEGV on the real binary under real X, the
#  one failure the sheet scores 0 for the whole defence.  Each side is its own
#  check, since each reaches a different out-of-range read (row -1, row
#  height, column -1, past the row's end).
c3_bscene door_inwall '1111111
1000001
1111D11
100N001
1111111
'
c3_acc "$T/door_inwall.cub" "a door set in an interior wall, floor on both \
sides, is accepted" "$CUBB"
c3_bscene door_top '111D111
100N001
1111111
'
c3_rej "$T/door_top.cub" "a door on the TOP border is refused (opened, it is \
a hole to row -1)" "$CUBB"
c3_bscene door_bottom '1111111
100N001
111D111
'
c3_rej "$T/door_bottom.cub" "a door on the BOTTOM border is refused" "$CUBB"
c3_bscene door_left '1111
D0N1
1111
'
c3_rej "$T/door_left.cub" "a door on the LEFT border is refused" "$CUBB"
c3_bscene door_right '1111
1N0D
1111
'
c3_rej "$T/door_right.cub" "a door on the RIGHT border is refused" "$CUBB"
c3_bscene door_short '1111
1N0D
111
'
c3_rej "$T/door_short.cub" "a door above the missing end of a shorter row is \
refused" "$CUBB"
#  The only thing touching that space is the door itself, so this fails only
#  if the door's own neighbours are checked -- not the floor's.
c3_bscene door_space '1111111
1000001
100N001
1110111
111D111
111 111
1111111
'
c3_rej "$T/door_space.cub" "a door whose only exposure is a space is refused" \
	"$CUBB"

section "A door opens and closes"

#  The door is directly north of the player, who spawns facing north.
c3_bscene toggle '1111111
1000001
1000001
100D001
100N001
1111111
'

c3_dsnap()
{
	rm -f "$T/d10"*.ppm
	MLX_SNAP="$T/d10" MLX_KEYS="$1" MLX_LOOPS=1 "$CUBB" "$T/toggle.cub" \
		>/dev/null 2>&1
}

c3_dsnap "$C3_SPACE"
if [ ! -f "$T/d10001.ppm" ]; then
	ko "pressing space produced no second frame" "the replay did not run"
elif cmp -s "$T/d10000.ppm" "$T/d10001.ppm"; then
	ko "pressing space in front of a door changes nothing" \
		"the door does not open"
else
	ok "pressing space in front of a door changes the view (it opens)"
fi

c3_dsnap "$C3_SPACE,$C3_SPACE"
#  The first press must have changed the view too: a key that does nothing
#  also "returns to where it started" (the round-trip checks in section 40
#  require the same).
if [ -f "$T/d10002.ppm" ] && ! cmp -s "$T/d10000.ppm" "$T/d10001.ppm" \
	&& cmp -s "$T/d10000.ppm" "$T/d10002.ppm"; then
	ok "pressing space twice closes the door again (the view returns)"
else
	ko "the door does not close again" \
		"open and close must both work — a door that only opens is a wall \
that vanishes"
fi

#  'E' is accepted as well as space, and must do exactly the same thing.
c3_dsnap "$C3_E"
c3_e_open=$(md5sum < "$T/d10001.ppm" 2>/dev/null | cut -d' ' -f1)
c3_dsnap "$C3_SPACE"
c3_sp_open=$(md5sum < "$T/d10001.ppm" 2>/dev/null | cut -d' ' -f1)
if [ -n "$c3_e_open" ] && [ "$c3_e_open" = "$c3_sp_open" ]; then
	ok "E and space open the same door identically"
else
	ko "E and space differ" "both are advertised as the door key"
fi

section "An open door shows the open texture, and admits the player"

#  THE DOOR MUST BE IN THE PLAYER'S OWN COLUMN.
#
#  toggle_door targets the cell one unit along the facing direction, so a door
#  one column over is not reachable and pressing the key does nothing.  The
#  first version of this section put the D at index 3 and the N at index 4 —
#  every door check below then measured a key press that correctly did nothing,
#  and reported the door as broken.
c3_bscene through '111111111
100000001
100000001
1111D1111
100000001
1000N0001
111111111
'

#  Which texture the door column draws is the observable that separates "the
#  door opened" from "something changed".  frame.py's colour table covers DO
#  and OD as well as the four walls, so this reads the identifier straight off
#  the pixel.
c3_doorface()
{
	rm -f "$T/df"*.ppm
	MLX_SNAP="$T/df" MLX_KEYS="$1" MLX_LOOPS=1 "$CUBB" "$T/through.cub" \
		>/dev/null 2>&1
	c3_frame faces "$(ls "$T/df"*.ppm | tail -1)" "$T/through.cub" \
		| awk -v c="$((C3_WIN_W / 2))" '$1 == c {print $2}'
}

#  SIX STEPS, NOT TWO.  toggle_door looks at the cell exactly one unit along
#  the facing direction, so the door only responds once the player is within
#  one cell of it.  Spawning at y = 5.5 with the door in row 3, the target is
#  row 3 only while y is in [4.0, 5.0) — and MOVE_SPEED is 0.105, so it takes
#  five steps to get there.  Two steps aims the key at the empty cell between
#  them, the door correctly ignores it, and the check would report a working
#  door as broken.
c3_near=$(c3_repeat "$C3_W" 6)
c3_shut=$(c3_doorface "$c3_near")
c3_open=$(c3_doorface "$c3_near,$C3_SPACE")
if [ "$c3_shut" = "DO" ]; then
	ok "a closed door draws the DO texture in the column facing it"
else
	ko "a closed door does not draw the DO texture" "it drew: ${c3_shut:-nothing}"
fi
if [ "$c3_open" = "OD" ]; then
	ok "an opened door draws the OD texture in the same column"
else
	ko "an opened door does not draw the OD texture" \
		"it drew: ${c3_open:-nothing}"
fi

#  ...and the player must be able to WALK through it, which a shut door must
#  not allow.  MOVE_SPEED is 0.105, so 30 presses is a little over 3 cells —
#  comfortably past the doorway two cells ahead.
#
#  Where they end up is read by turning round (c3_behind).  This compared the
#  two runs' final frames by md5 until 2026-10-06, which could not fail on an
#  open door that blocks: the frames differ anyway, OD against DO.  Turned
#  round, a player stopped at the shut door faces the south wall (NO); one who
#  walked through the open door faces it from the north side (OD).
c3_fwd=$(c3_repeat "$C3_W" 30)
c3_shut_back=$(c3_behind "$T/through.cub" "$c3_near,$c3_fwd")
c3_open_back=$(c3_behind "$T/through.cub" "$c3_near,$C3_SPACE,$c3_fwd")
if [ "$c3_shut_back" = "NO" ]; then
	ok "a shut door stops the player (turned round, they face the south \
wall)"
else
	ko "a shut door does not stop the player" \
		"turned round after 30 steps they see ${c3_shut_back:-no frame}, not \
the south wall (NO)"
fi
if [ "$c3_open_back" = "OD" ]; then
	ok "an open door lets the player through (turned round, they face the \
door from the far side)"
else
	ko "an open door does not let the player through" \
		"turned round after 30 steps they see ${c3_open_back:-no frame}, not \
the open door behind them (OD)"
fi

#  THE STUB CANNOT SEE THROUGH AN OPEN DOOR, and that is worth saying rather
#  than testing around.  This build draws an open door as a semi-transparent
#  overlay keyed on DOOR_ALPHA (0xFF00FF), with the wall behind showing through
#  the transparent pixels.  tools/mlx_stub.c fills each texture with one flat
#  hashed colour and never with the alpha key, so under the stub the overlay is
#  opaque and the room beyond is hidden.  What IS checkable is everything
#  above: the texture swaps, the ray still terminates, and the player passes.
note "the open door's see-through overlay needs real XPM pixels (the stub's \
flat fill never matches DOOR_ALPHA), so what is verified here is the texture \
swap and passability, not the transparency itself"

section "The open-door texture really has see-through pixels"

#  The stub cannot show the transparency (above), but the ASSET it depends on
#  can be read directly.  DOOR_ALPHA is read from the header — the project is
#  free to choose it — and the shipped door_open.xpm must contain it exactly.
#  The realistic failure is a converter writing "None" for the transparent
#  pixels: MiniLibX loads those as 0xFF000000, which is not DOOR_ALPHA, so the
#  doorway would draw black.
c3_alpha=$(grep -oE "define[[:space:]]+DOOR_ALPHA[[:space:]]+0x[0-9A-Fa-f]+" \
	includes/cub3d_bonus.h | awk '{print $3}')
c3_od=$(grep -E "^[[:space:]]*OD[[:space:]]" maps/bonus.cub | awk '{print $2}')
read -r c3_key c3_nonepx c3_other <<< "$(c3_xpm key "${c3_alpha#0x}" "$c3_od")"
if [ "${c3_key:-0}" -gt 0 ]; then
	ok "$c3_od has $c3_key see-through pixels in the DOOR_ALPHA colour ($c3_alpha)"
else
	ko "$c3_od has no pixel in the DOOR_ALPHA colour ($c3_alpha)" \
		"the open doorway would be drawn opaque"
fi
if [ "${c3_nonepx:-1}" -eq 0 ]; then
	ok "$c3_od declares no XPM \"None\" pixel"
else
	ko "$c3_od has $c3_nonepx \"None\" pixels" \
		"MiniLibX loads them as 0xFF000000, not DOOR_ALPHA: they draw black"
fi
if [ "${c3_other:-0}" -gt 0 ]; then
	ok "$c3_od still has $c3_other visible frame pixels"
else
	ko "$c3_od is entirely see-through" "the open door would be invisible"
fi
c3_n=$(c3_xpm faces maps/bonus.cub)
if [ "$c3_n" = 4 ]; then
	ok "PARITY: maps/bonus.cub shows four different images on its four faces"
else
	ko "PARITY: maps/bonus.cub has only $c3_n different face images" \
		"the compass rule applies to the bonus binary too"
fi

section "Walking through doors survives long, hostile sequences"

#  WHAT WAS TRIED FIRST, AND WHY IT WAS WRONG.
#
#  toggle_door refuses to close a door the player is standing in, because a
#  player inside a wall makes every ray start on solid geometry.  The obvious
#  way to check that from outside is to look for the symptom: a frame that is
#  ALL wall, with no floor and no ceiling.
#
#  That inference does not hold.  A player standing 0.2 cells from an ordinary
#  wall also fills the screen with wall — correctly.  The heuristic cannot
#  separate "inside geometry" from "very close to it", so it fails against
#  perfectly good behaviour, and it did.
#
#  The guard's trigger is also genuinely hard to reach by scripted input: the
#  target is one unit along the facing direction, which coincides with the
#  player's own cell only near a cell corner on a diagonal heading.  Rather
#  than build a brittle sequence that aims at it, this section tests what a
#  broken guard would actually produce — a crash, a hang, or an out-of-bounds
#  access while rendering from inside a wall — and says plainly that the guard
#  itself is not directly exercised.
c3_bscene inside '1111111
1000001
1000001
111D111
1000001
100N001
1111111
'

c3_hostile()
{
	if timeout 30 env MLX_KEYS="$2" MLX_LOOPS=2 "$CUBB" "$T/inside.cub" \
		>/dev/null 2>&1; then
		ok "$1"
	else
		ko "$1" "exit $? — crashed or hung"
	fi
}

c3_fwd=$(c3_repeat "$C3_W" 12)
c3_hostile "walking up to a closed door is survivable" "$c3_fwd"
c3_hostile "opening a door and walking into the doorway is survivable" \
	"$C3_SPACE,$c3_fwd"
c3_hostile "hammering the door key from inside the doorway is survivable" \
	"$C3_SPACE,$c3_fwd,$(c3_repeat "$C3_SPACE" 20)"
c3_hostile "turning on the spot in an open doorway while toggling is \
survivable" "$C3_SPACE,$c3_fwd,$C3_LEFT,$C3_SPACE,$C3_LEFT,$C3_SPACE,\
$C3_LEFT,$C3_SPACE,$C3_RIGHT,$C3_SPACE"

#  A long random-looking mixture, the closest a script gets to the sheet's
#  "roll your face on the keyboard" while standing among doors. Under valgrind,
#  so a render that briefly started inside geometry would show up as an invalid
#  access even if it did not crash.
c3_mix="$C3_SPACE"
for c3_i in $(seq 1 12); do
	c3_mix="$c3_mix,$C3_W,$C3_SPACE,$C3_LEFT,$C3_D,$C3_SPACE,$C3_S,\
$C3_RIGHT,$C3_A,$C3_SPACE"
done
c3_hostile "a 100-event mixture of moving, turning and toggling is survivable" \
	"$c3_mix"
c3_vg "the same mixture makes no invalid access and leaks nothing" \
	"$c3_mix" 2 "$CUBB" "$T/inside.cub"

#  And the guard must not refuse everything: a door the player is not standing
#  in still has to close, or "never close on the player" would be satisfied by
#  a door that never closes at all.
rm -f "$T/cl"*.ppm
MLX_SNAP="$T/cl" MLX_KEYS="$C3_SPACE,$C3_SPACE" MLX_LOOPS=1 "$CUBB" \
	"$T/toggle.cub" >/dev/null 2>&1
if [ -f "$T/cl002.ppm" ] && cmp -s "$T/cl000.ppm" "$T/cl002.ppm"; then
	ok "a door the player is NOT standing in still closes"
else
	ko "the door did not close from outside" \
		"the guard refuses more than it should"
fi

note "toggle_door's in_player_cell guard is not exercised directly: its \
trigger needs the player near a cell corner on a diagonal heading, which a \
scripted key replay cannot reach reliably. What is checked is that no \
sequence of moving and toggling crashes, hangs, or makes an invalid access."

section "A door is not operable through a wall"

#  The target is the cell one unit along the facing direction, so a door on the
#  far side of a wall must not respond. If it did, the player could open doors
#  they cannot see or reach.
c3_bscene behind '1111111
1000001
100D001
1111111
100N001
1111111
'
rm -f "$T/bh"*.ppm
MLX_SNAP="$T/bh" MLX_KEYS="$C3_SPACE" MLX_LOOPS=1 "$CUBB" "$T/behind.cub" \
	>/dev/null 2>&1
if [ -f "$T/bh001.ppm" ] && cmp -s "$T/bh000.ppm" "$T/bh001.ppm"; then
	ok "a door behind a wall does not respond to the door key"
else
	ko "a door was opened through a wall" \
		"the target cell is not checked for reachability"
fi

#  Pressing the key facing nothing at all must also be a no-op rather than a
#  crash — including when the cell ahead is outside the map.
c3_bscene nowhere '11111
10001
10N01
11111
'
rm -f "$T/nw"*.ppm
if timeout 15 env MLX_SNAP="$T/nw" \
	MLX_KEYS="$C3_SPACE,$C3_SPACE,$C3_W,$C3_SPACE,$C3_A,$C3_SPACE,$C3_S,$C3_SPACE,$C3_D,$C3_SPACE" \
	MLX_LOOPS=1 "$CUBB" "$T/nowhere.cub" >/dev/null 2>&1; then
	ok "the door key pressed at every wall of a doorless room is harmless"
else
	ko "the door key crashed in a doorless room" "exit $?"
fi

section "Doors leak nothing"

c3_vg "opening and closing doors leaks nothing" \
	"$C3_SPACE,$C3_SPACE,$C3_SPACE,$C3_W,$C3_SPACE" 3 \
	"$CUBB" "$T/toggle.cub"
c3_fds "a bonus run closes the scene file" "$C3_SPACE" 1 \
	"$CUBB" "$T/toggle.cub"

#  Every malloc of one bonus run fails in turn (c3_oom).  The bytes are those
#  of maps/bonus.cub: on the code before the fix, failing malloc #64 or #69
#  dropped rows mid-map and the bonus rendered a different scene with exit 0.
printf '%s\n' 'NO ./textures/north.xpm' 'SO ./textures/south.xpm' \
	'WE ./textures/west.xpm' 'EA ./textures/east.xpm' \
	'DO ./textures/door.xpm' 'OD ./textures/door_open.xpm' '' \
	'F 113,113,113' 'C 56,56,56' '' '111111111111111' \
	'100000010000001' '100000010000001' '100000010000001' \
	'100000010000001' '1000N00D0000001' '100000010000001' \
	'100000010000001' '100000010000001' '100000010000001' \
	'111111111111111' > "$T/oom_bonus.cub"
c3_oom "every failed bonus allocation is an Error or changes nothing on screen" \
	"$CUBB" "$T/oom_bonus.cub"

c3_brep=$(c3_stub_line "$T/toggle.cub" "$CUBB" 1 "$C3_SPACE")
if printf '%s' "$c3_brep" | grep -qE 'images=([0-9]+)/\1 '; then
	ok "every bonus image is destroyed ($(printf '%s' "$c3_brep" \
		| grep -oE 'images=[0-9]+/[0-9]+'))"
else
	ko "a bonus image is not destroyed" "$c3_brep"
fi

#  Seven, not five: the frame buffer, four wall textures, and the two door
#  textures. Asserting the number is what stops the balance check above from
#  passing vacuously on a run that loaded nothing.
c3_bmade=$(printf '%s' "$c3_brep" | grep -oE 'images=[0-9]+' \
	| grep -oE '[0-9]+')
if [ "${c3_bmade:-0}" -ge 7 ]; then
	ok "$c3_bmade bonus images created (frame + 4 walls + 2 doors)"
else
	ko "only ${c3_bmade:-0} bonus images were created" \
		"the door textures are not being loaded"
fi
