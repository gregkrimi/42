# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    50_memory.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 50 — memory, descriptors, and X resources.
#
#  The sheet, twice:
#
#    "You must also verify the absence of memory leaks.  Any memory allocated
#     on the heap must be properly freed before the end of execution."
#    "Check that there are no memory leaks.  You can use the top or leaks
#     command in another shell to monitor that the memory use is stable.  The
#     memory used must not increase each time an action is made."
#
#  THE SECOND ONE IS THE HARDER CLAIM.  A program can free everything at exit
#  and still allocate a frame's worth of memory every time a key is pressed;
#  the grader watching `top` would see the number climb.  Valgrind at exit
#  cannot see that at all — it is not a leak, it is growth.  So this section
#  measures both: nothing lost at exit, and nothing gained per action.
#
#  WHY THE HEADLESS BUILD.  Under a real MiniLibX, mlx_init allocates a display
#  connection that Xlib never fully releases, and every run reports tens of
#  kilobytes "still reachable" that are not the project's fault.  The stub
#  replaces all of it with plain malloc, so what valgrind reports is the
#  project's own bookkeeping and nothing else.
#
#  WHY NOT `env` OR `sh -c`.  tester_lib's vg_guard refuses a wrapper, and
#  rightly: valgrind would measure `env`, which never leaks, and every run
#  would come back spotless.  c3_vg exports into this shell instead, so the
#  program itself is the process under the tool.

section "Nothing is leaked on the normal path"

c3_scene m50 '111111111
100000001
100010001
100000001
100000001
1000N0001
111111111
' >/dev/null

c3_vg "a clean run (parse, render, close) leaks nothing" "" 1 \
	"$CUB" "$T/m50.cub"
c3_vg "a run that renders 20 frames leaks nothing" "" 20 \
	"$CUB" "$T/m50.cub"
c3_vg "a run driven by every movement key leaks nothing" \
	"$C3_W,$C3_A,$C3_S,$C3_D,$C3_LEFT,$C3_RIGHT" 3 "$CUB" "$T/m50.cub"
c3_vg "a run ending in ESC leaks nothing" "$C3_W,$C3_ESC" 1 \
	"$CUB" "$T/m50.cub"

section "Nothing is leaked on the error paths"

#  EVERY ERROR PATH IS A TEARDOWN PATH, and they are the ones that leak.
#  error_exit is reached with the game half-built — some texture paths duped
#  and some not, the map allocated but no window yet — so each failure frees a
#  different subset. A single "it does not leak" measured on the success path
#  would say nothing about any of them.
c3_leak_err()
{
	c3_vg "$1" "" 1 "$CUB" "$2"
}

printf '%s\n' "$C3_HDR" | grep -v '^EA ' > "$T/l_missing.cub"
printf '111\n1N1\n111\n' >> "$T/l_missing.cub"
c3_leak_err "a missing element frees everything parsed so far" \
	"$T/l_missing.cub"

{ printf '%s\n' "$C3_HDR"; printf 'NO ./textures/north.xpm\n'; \
	printf '111\n1N1\n111\n'; } > "$T/l_dup.cub"
c3_leak_err "a duplicate element frees the path already duped" "$T/l_dup.cub"

{ printf '%s\n' "$C3_HDR" | sed 's|./textures/north.xpm|./nope.xpm|'; \
	printf '111\n1N1\n111\n'; } > "$T/l_tex.cub"
c3_leak_err "a failed texture load frees the map and the other textures" \
	"$T/l_tex.cub"

c3_scene l_open '1111
1001
1N00
1111
' >/dev/null
c3_leak_err "an unclosed map frees the grid built so far" "$T/l_open.cub"

c3_scene l_two '1111
1NS1
1111
' >/dev/null
c3_leak_err "two players frees the grid" "$T/l_two.cub"

c3_scene l_char '1111
1x01
1N01
1111
' >/dev/null
c3_leak_err "a bad map character frees the grid" "$T/l_char.cub"

{ printf '%s\n' "$C3_HDR" | sed 's|^F 220,100,0|F 300,0,0|'; \
	printf '111\n1N1\n111\n'; } > "$T/l_col.cub"
c3_leak_err "an out-of-range colour frees the paths already duped" \
	"$T/l_col.cub"

printf '%s\n' "$C3_HDR" > "$T/l_gap.cub"
printf '111\n1N1\n111\n\n111\n101\n111\n' >> "$T/l_gap.cub"
c3_leak_err "a blank line inside the map frees the grid" "$T/l_gap.cub"

c3_leak_err "a missing file leaks nothing" "$T/absent_50.cub"

#  Aborting the parse part-way leaves get_next_line holding a static buffer for
#  the descriptor. drain_fd exists to read to EOF so that buffer is released —
#  this is the check that says so, and a large file is used so the abort really
#  does happen with data still unread.
python3 - "$T/l_big.cub" <<'PY'
import sys
hdr = ("NO ./textures/north.xpm\nSO ./textures/south.xpm\n"
       "WE ./textures/west.xpm\nEA ./textures/east.xpm\n"
       "F 900,0,0\nC 30,30,80\n\n")
open(sys.argv[1], 'w').write(hdr + ('1' * 200 + '\n') * 500)
PY
c3_leak_err "an abort with 100 kB still unread releases the reader's buffer" \
	"$T/l_big.cub"

section "A failed allocation is reported, never papered over"

#  Every malloc of one run is made to fail in turn — see c3_oom for the rule
#  and the defect behind it.  The scene's bytes matter, not just its shape:
#  where get_next_line's 42-byte reads split the lines decides which failure
#  drops which rows.  These are the bytes of maps/bonus.cub with the two door
#  lines blanked (blank lines between elements are legal) and the door walled
#  in; on the code before the fix, failing malloc #62 or #67 rendered a map
#  that was not this one, with exit 0.
printf '%s\n' 'NO ./textures/north.xpm' 'SO ./textures/south.xpm' \
	'WE ./textures/west.xpm' 'EA ./textures/east.xpm' \
	'                      ' '                           ' '' \
	'F 113,113,113' 'C 56,56,56' '' '111111111111111' \
	'100000010000001' '100000010000001' '100000010000001' \
	'100000010000001' '1000N0010000001' '100000010000001' \
	'100000010000001' '100000010000001' '100000010000001' \
	'111111111111111' > "$T/oom.cub"
c3_oom "every failed allocation is an Error or changes nothing on screen" \
	"$CUB" "$T/oom.cub"

section "No invalid read or write while drawing"

#  The frame buffer is ordinary heap memory under the stub, so valgrind polices
#  every pixel. A strip that escapes the image — the classic raycaster bug at a
#  wall corner, where the strip height overflows an int — is an invalid write
#  here instead of silent corruption of X's shared memory, which is invisible.
#
#  Standing ON a wall boundary is the case that produces it: the perpendicular
#  distance goes to zero and the strip height to infinity.
c3_scene m50_edge '11111
10001
10N01
10001
11111
' >/dev/null
c3_vg "walking into a corner writes no pixel outside the image" \
	"$C3_W,$C3_W,$C3_W,$C3_A,$C3_A,$C3_A,$C3_W,$C3_W,$C3_W" 2 \
	"$CUB" "$T/m50_edge.cub"

#  A very long, very narrow map puts the far wall hundreds of cells away, which
#  is where lineheight underflows to zero and the texture step becomes
#  infinite. The subject's "must not quit unexpectedly" covers this.
python3 - "$T/m50_long.cub" <<'PY'
import sys
hdr = ("NO ./textures/north.xpm\nSO ./textures/south.xpm\n"
       "WE ./textures/west.xpm\nEA ./textures/east.xpm\n"
       "F 220,100,0\nC 30,30,80\n\n")
rows = ['111']
rows += ['101'] * 2000
#  Facing SOUTH, down the corridor. It used to be N on row 1, which faces the
#  wall half a cell away: every ray measured 0.5 and the far-wall case was
#  never reached (2026-10-12).
rows[1] = '1S1'
rows.append('111')
open(sys.argv[1], 'w').write(hdr + '\n'.join(rows) + '\n')
PY
c3_vg "a wall 2000 cells away is drawn without an invalid access" "" 1 \
	"$CUB" "$T/m50_long.cub"

section "Exactly three descriptors remain open"

#  The scene file is opened with open() and must be closed on every path,
#  including the ones that abort mid-parse. --track-fds is the only way to see
#  it: a leaked descriptor costs no memory and valgrind's leak report is silent
#  about it.
c3_fds "a clean run closes the scene file" "" 1 "$CUB" "$T/m50.cub"
c3_fds "an aborted parse still closes the scene file" "" 1 \
	"$CUB" "$T/l_col.cub"
c3_fds "a failed texture load closes the scene file" "" 1 \
	"$CUB" "$T/l_tex.cub"
c3_fds "an abort with data unread closes the scene file" "" 1 \
	"$CUB" "$T/l_big.cub"

section "Every MiniLibX resource is released"

#  X RESOURCES ARE INVISIBLE TO VALGRIND.  An image the project never destroys
#  leaks nothing on the heap under the stub, and nothing valgrind can name
#  under the real library either — but it is a resource the X server holds, and
#  the sheet's "exits cleanly" means letting go of it.  The stub counts
#  created/destroyed for images and windows and reports the pair at exit.
c3_report=$(c3_stub_line "$T/m50.cub")
if printf '%s' "$c3_report" | grep -qE 'images=([0-9]+)/\1 '; then
	ok "every image created is destroyed ($(printf '%s' "$c3_report" \
		| grep -oE 'images=[0-9]+/[0-9]+'))"
else
	ko "images are created and not destroyed" "$c3_report"
fi
if printf '%s' "$c3_report" | grep -qE 'windows=([0-9]+)/\1'; then
	ok "every window created is destroyed"
else
	ko "the window is not destroyed" "$c3_report"
fi
if printf '%s' "$c3_report" | grep -q 'display_destroyed=1'; then
	ok "the display connection is closed"
else
	ko "the display connection is never closed" "$c3_report"
fi

#  THE COUNT MUST NOT BE VACUOUS.  images=0/0 satisfies "created equals
#  destroyed" while proving nothing, and this suite has been caught by exactly
#  that before (so_long's teardown check passed on a run that made no images).
#  Five is the real number here: the frame buffer plus four wall textures.
c3_made=$(printf '%s' "$c3_report" | grep -oE 'images=[0-9]+' \
	| grep -oE '[0-9]+')
if [ "${c3_made:-0}" -ge 5 ]; then
	ok "$c3_made images were actually created (frame + 4 textures)"
else
	ko "only ${c3_made:-0} images were created" \
		"the balance check above is vacuous at this count"
fi

section "Memory does not grow with the number of actions"

#  "The memory used must not increase each time an action is made."
#
#  This is a different property from "leaks nothing at exit", and valgrind's
#  leak report cannot see it: memory that is still held when the program ends
#  is reported once whether one frame was drawn or a thousand.  The measurement
#  that can see it is the TOTAL NUMBER OF ALLOCATIONS — if rendering a frame
#  mallocs, the count rises with the frame count.
if ! command -v valgrind >/dev/null 2>&1; then
	skip "allocation growth" "valgrind is not installed"
else
	c3_a1=$(MLX_LOOPS=1 valgrind --leak-check=summary "$CUB" "$T/m50.cub" \
		2>&1 >/dev/null | grep -oP 'total heap usage: \K[0-9,]+' | tr -d ',')
	c3_a200=$(MLX_LOOPS=200 valgrind --leak-check=summary "$CUB" \
		"$T/m50.cub" 2>&1 >/dev/null \
		| grep -oP 'total heap usage: \K[0-9,]+' | tr -d ',')
	if [ -z "$c3_a1" ] || [ -z "$c3_a200" ]; then
		skip "allocation growth" \
			"valgrind did not print a heap summary — measurement unavailable"
	elif [ "$c3_a1" = "$c3_a200" ]; then
		ok "200 rendered frames allocate exactly as many times as 1 \
($c3_a1 allocations) — the render loop allocates nothing"
	else
		ko "rendering more frames allocates more" \
			"1 frame: $c3_a1 allocs, 200 frames: $c3_a200 — memory use grows \
with every action"
	fi

	c3_k1=$(MLX_LOOPS=1 MLX_KEYS="$C3_W" valgrind --leak-check=summary \
		"$CUB" "$T/m50.cub" 2>&1 >/dev/null \
		| grep -oP 'total heap usage: \K[0-9,]+' | tr -d ',')
	c3_k50=$(MLX_LOOPS=1 MLX_KEYS="$(c3_repeat "$C3_W" 50)" \
		valgrind --leak-check=summary \
		"$CUB" "$T/m50.cub" 2>&1 >/dev/null \
		| grep -oP 'total heap usage: \K[0-9,]+' | tr -d ',')
	if [ -z "$c3_k1" ] || [ -z "$c3_k50" ]; then
		skip "allocation growth per key" "no heap summary"
	elif [ "$c3_k1" = "$c3_k50" ]; then
		ok "50 key presses allocate exactly as many times as 1 ($c3_k1) — \
handling an action allocates nothing"
	else
		ko "each key press allocates" \
			"1 key: $c3_k1 allocs, 50 keys: $c3_k50"
	fi
fi
