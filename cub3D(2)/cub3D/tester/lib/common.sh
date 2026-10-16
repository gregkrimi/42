# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    common.sh                                          :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Helpers shared by every cub3D section.
#
#  cub3D prints nothing on success.  It opens a window, draws, and waits.  So
#  unlike a filter or a shell there is no output to diff, and unlike so_long
#  there is not even a move counter — the entire product of a correct run is
#  PIXELS.  Three things make it testable:
#
#    * tools/mlx_stub.c — the shared headless MiniLibX.  The frame buffer
#      becomes ordinary heap memory, so valgrind polices every pixel write and
#      a strip that escapes the image is an invalid write rather than silent
#      corruption of X's shared memory.  Frames dump as PPM.  Keys, motion and
#      the close button replay through the project's real hooks.
#
#    * Each texture renders as a distinct FLAT COLOUR, hashed from its path
#      (the stub does not decode XPM).  That is what turns "which compass face
#      is drawn in column 640" into a lookup — see lib/frame.py.
#
#    * lib/expect.py — a SECOND RAYCASTER, written from the algorithm.  Every
#      geometric claim in this suite is checked against it rather than against
#      the project's own numbers, because a tester that reads the project's
#      answer back agrees with the project by construction and can never fail
#      for a real reason.

#  ---------------------------------------------------------------------------
#  Keycodes, as X11 defines them and the project's header repeats.
#
#  Copied rather than parsed out of includes/cub3d.h on purpose: a tester that
#  reads the project's own constants could not notice a keymap that no longer
#  matches what the subject requires (left/right arrows, W A S D, ESC). Z and Q
#  are the ZQSD aliases of W and A that the eval sheet also accepts.
#  ---------------------------------------------------------------------------
C3_ESC=65307
C3_W=119
C3_A=97
C3_S=115
C3_D=100
C3_Z=122
C3_Q=113
C3_LEFT=65361
C3_RIGHT=65363

#  cub3D exits 0 (a clean run) or 1 (Error) and nothing else, so under
#  valgrind any higher status is a crash and must fail the check — see
#  VG_MAX_RC in tools/tester_lib.sh.  Without it, a run that segfaulted
#  passed "leaks nothing": the invalid write those checks exist to catch is
#  exactly the kind that ends in a segfault.
VG_MAX_RC=1

#  ---------------------------------------------------------------------------
#  Window geometry and field of view, read FROM the project's header.
#
#  These three are the opposite case from the keycodes: the subject does not
#  specify a window size, and the camera-plane length is the author's choice of
#  field of view.  Hard-coding them here would make the oracle test a
#  preference rather than a requirement, and would break the suite on any
#  legitimate change.  So they are read, and lib/expect.py takes them as
#  parameters — while deriving everything the subject DOES specify itself.
#  ---------------------------------------------------------------------------
c3_geometry()
{
	C3_WIN_W=$(grep -oE '^# define WIN_W [0-9]+' includes/cub3d.h \
		| grep -oE '[0-9]+')
	C3_WIN_H=$(grep -oE '^# define WIN_H [0-9]+' includes/cub3d.h \
		| grep -oE '[0-9]+')
	C3_PLANE=$(grep -oE 'planex = 0\.[0-9]+' srcs/parse/parse_player.c \
		| head -1 | grep -oE '0\.[0-9]+')
	[ -n "$C3_WIN_W" ] && [ -n "$C3_WIN_H" ] && [ -n "$C3_PLANE" ]
}

#  ---------------------------------------------------------------------------
#  c3_build_headless — link the project against the MiniLibX stub.
#
#  Not `make`: the stub replaces the real MiniLibX, so the link line is built
#  by hand.  -w because the stub is not the project's code and its warnings are
#  not the project's problem; the real Makefile is compiled with
#  -Wall -Wextra -Werror and that is checked separately in section 00.
#
#  Sets $CUB (mandatory) and $CUBB (bonus).  Every later section needs them, so
#  a failure here is fatal rather than one red line among many.
#  ---------------------------------------------------------------------------
c3_build_headless()
{
	make -C libft >/dev/null 2>&1
	if cc -w -Iincludes -Ilibft -Iminilibx srcs/*.c srcs/*/*.c "$STUB" \
		libft/libft.a -lm -o "$T/cub" 2>"$T/build.log"; then
		ok "the mandatory sources link against the headless MiniLibX stub"
		CUB="$T/cub"
	else
		ko "the mandatory sources did not link against the stub" \
			"$(head -3 "$T/build.log")"
		return 1
	fi
	if cc -w -Iincludes -Ilibft -Iminilibx srcs_bonus/*.c srcs_bonus/*/*.c \
		"$STUB" libft/libft.a -lm -o "$T/cub_bonus" 2>"$T/build_b.log"; then
		ok "the bonus sources link against the headless MiniLibX stub"
		CUBB="$T/cub_bonus"
	else
		ko "the bonus sources did not link against the stub" \
			"$(head -3 "$T/build_b.log")"
		return 1
	fi
	return 0
}

#  ---------------------------------------------------------------------------
#  c3_scene — write a scene file from a header set and a map body.
#
#    c3_scene <name> <body>            mandatory header (4 textures + F + C)
#    c3_scene_bonus <name> <body>      adds the two door textures
#
#  Textures are referenced by RELATIVE path, so every run happens from the
#  project root; the scene itself lives in $T and is passed absolutely.
#  ---------------------------------------------------------------------------
C3_HDR='NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm
F 220,100,0
C 30,30,80
'
C3_HDR_BONUS='NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm
DO ./textures/door.xpm
OD ./textures/door_open.xpm
F 220,100,0
C 30,30,80
'

c3_scene()
{
	printf '%s\n%s' "$C3_HDR" "$2" > "$T/$1.cub"
	printf '%s' "$T/$1.cub"
}

c3_scene_bonus()
{
	printf '%s\n%s' "$C3_HDR_BONUS" "$2" > "$T/$1.cub"
	printf '%s' "$T/$1.cub"
}

#  ---------------------------------------------------------------------------
#  c3_run / c3_snap — run the program headless.
#
#  MLX_LOOPS is how many times the loop hook (render_frame) runs; MLX_KEYS and
#  MLX_EVENTS replay input through the project's real hooks.  MLX_SNAP dumps
#  one PPM per frame boundary, numbered from 000.
#
#  Every run ends by firing the destroy hook, which is how the project reaches
#  its own teardown — so a leak in the exit path is reachable here, which it
#  would not be under a real mlx_loop that never returns.
#  ---------------------------------------------------------------------------
c3_run()
{
	MLX_REPORT=1 "$CUB" "$1" 2>&1
}

c3_snap()
{
	rm -f "$T/$1"*.ppm
	MLX_SNAP="$T/$1" MLX_KEYS="${3:-}" MLX_LOOPS="${4:-1}" \
		"${5:-$CUB}" "$2" >/dev/null 2>&1
	[ -f "$T/${1}000.ppm" ]
}

c3_frame()
{
	python3 "$TESTER_DIR/lib/frame.py" "$@"
}

#  c3_differ — compare two frames: 0 if both exist and DIFFER, 1 if they are
#  identical, 2 if either is missing.  `cmp` alone answers "different" for a
#  missing file too, so every "the frame changed" check built on a bare cmp
#  passed when no frame was written at all — and one of them, the door-blocking
#  check, deleted its own reference frame and could never fail (2026-10-06).
#  Callers must treat 2 as "nothing was measured", never as a pass.
c3_differ()
{
	[ -f "$1" ] && [ -f "$2" ] || return 2
	cmp -s "$1" "$2" && return 1
	return 0
}

#  c3_xpm — read the SHIPPED textures' real pixels (the stub never does); see
#  lib/xpm.py for why the swap checks need it.
c3_xpm()
{
	python3 "$TESTER_DIR/lib/xpm.py" "$@"
}

c3_expect()
{
	python3 "$TESTER_DIR/lib/expect.py" "$@"
}

#  ---------------------------------------------------------------------------
#  c3_faces — the set of compass faces actually drawn in a frame.
#
#  Printed sorted and space-separated ("EA SO WE") so a check can compare it
#  to what the oracle predicts for the same scene, as one string.
#  ---------------------------------------------------------------------------
c3_faces()
{
	c3_frame faces "$1" "$2" | awk '$2 != "-" {print $2}' | sort -u \
		| tr '\n' ' ' | sed 's/ $//'
}

c3_faces_expected()
{
	c3_expect faces "$1" "$C3_WIN_W" "$C3_WIN_H" "$C3_PLANE" \
		| awk '{print $1}' | sort -u | tr '\n' ' ' | sed 's/ $//'
}

#  ---------------------------------------------------------------------------
#  c3_rej — a scene that must be REJECTED.
#
#  Three different failures are distinguished, because they are not the same
#  problem and a single "did not reject" would hide which one happened:
#    exit 1 + "Error" on stderr's first line + a message on the second
#                                 correct
#    exit 0                       the scene was ACCEPTED
#    exit 124 and up              a hang or crash (139 is a segfault, 134 an
#                                 abort) — the subject scores that a 0
#    exit 2..123                  not the documented contract
#    "Error" on stdout, or alone  not "Error\n" + an explicit message
#  ---------------------------------------------------------------------------
c3_rej()
{
	local out rc bin
	bin="${3:-$CUB}"
	#  stderr alone: stdout is kept apart (2026-10-12) — this used to merge the
	#  two, so an "Error" printed on stdout passed.
	out=$(timeout 10 "$bin" "$1" 2>&1 >/dev/null)
	rc=$?
	if [ "$rc" -eq 0 ]; then
		ko "$2" "the scene was ACCEPTED (exit 0) — it must be refused"
	elif [ "$rc" -ge 124 ]; then
		ko "$2" "exit $rc — the program hung or crashed instead of refusing"
	elif [ "$rc" -ne 1 ]; then
		#  The documented contract is exit 1; 2..123 used to pass.
		ko "$2" "exit $rc — a refusal must exit 1"
	elif [ "$(printf '%s\n' "$out" | head -1)" != "Error" ]; then
		#  The FIRST line, exactly: "Error\n" followed by a message is what
		#  the subject asks for.  This used to accept "Error" on any line, so
		#  output with something printed before it passed (2026-10-06).
		ko "$2" "exit $rc but stderr did not start with \"Error\": $(
			printf '%s' "$out" | head -1)"
	elif [ -z "$(printf '%s\n' "$out" | sed -n '2p')" ]; then
		#  ...and "followed by an explicit error message": a lone "Error"
		#  used to pass.
		ko "$2" "\"Error\" with no explanation on the next line"
	else
		ok "$2"
	fi
}

#  ---------------------------------------------------------------------------
#  c3_acc — a scene that must be ACCEPTED and must render.
#
#  Rendering is part of the assertion: a scene the parser waves through but
#  that produces no frame is not accepted in any useful sense.
#  ---------------------------------------------------------------------------
c3_acc()
{
	local bin rc
	bin="${3:-$CUB}"
	#  A frame alone is not acceptance: a run that rendered and then crashed
	#  in teardown (double free, segfault) used to pass here, and the sheet
	#  scores any crash as 0.  The exit status is part of the assertion
	#  (2026-10-06).
	rm -f "$T/acc"*.ppm
	MLX_SNAP="$T/acc" MLX_LOOPS=1 timeout 30 "$bin" "$1" >/dev/null 2>&1
	rc=$?
	if [ ! -f "$T/acc000.ppm" ]; then
		ko "$2" "the scene did not render a frame (exit $rc)"
	elif [ "$rc" -ne 0 ]; then
		ko "$2" "it rendered, then exited $rc — an accepted scene must exit \
cleanly"
	else
		ok "$2"
	fi
}

#  ---------------------------------------------------------------------------
#  c3_stub_line — the stub's resource report for one run.
#
#  "images=5/5 windows=1/1 display_destroyed=1" is an X-resource leak check
#  that valgrind cannot perform: mlx_destroy_image failing to be called leaks
#  nothing on the heap here, but it is still a resource the real library would
#  hold.  The counts are created/destroyed, so they must be equal.
#  ---------------------------------------------------------------------------
c3_stub_line()
{
	MLX_REPORT=1 MLX_LOOPS="${3:-1}" MLX_KEYS="${4:-}" \
		"${2:-$CUB}" "$1" 2>&1 >/dev/null | grep '^MLXSTUB images' | head -1
}

#  ---------------------------------------------------------------------------
#  c3_vg / c3_fds — valgrind with the stub's environment set.
#
#  The MLX_* variables have to reach the program, and `env A=B ./prog` cannot
#  be used: vg_guard refuses a wrapper, and rightly so — valgrind would then be
#  measuring `env`, which never leaks, and every run would come back spotless.
#  Exporting into this shell and letting the subshell inherit puts the program
#  itself under the tool with no wrapper in between.
#
#    c3_vg "<description>" "<keys>" "<loops>" <binary> <scene>
#  ---------------------------------------------------------------------------
c3_vg()
{
	local desc="$1" keys="$2" loops="$3"
	shift 3
	export MLX_KEYS="$keys" MLX_LOOPS="$loops"
	vg_clean "$desc" "$@"
	unset MLX_KEYS MLX_LOOPS
}

c3_fds()
{
	local desc="$1" keys="$2" loops="$3"
	shift 3
	export MLX_KEYS="$keys" MLX_LOOPS="$loops"
	fds_clean "$desc" "$@"
	unset MLX_KEYS MLX_LOOPS
}

#  ---------------------------------------------------------------------------
#  c3_oom <desc> <binary> <scene> — fail every allocation of one run, in turn.
#
#  An LD_PRELOAD shim makes the Nth malloc return NULL (FAIL_AT=N), for every
#  N the run makes.  Each run must then do one of two things:
#
#    * exit 1 with "Error" first — the failure was noticed and reported; or
#    * exit 0 having drawn EXACTLY the frame an uninjected run draws — the
#      failure hit something that recovers (libc's stdio falls back to an
#      unbuffered stream), so nothing the user sees changed.
#
#  Anything else fails: a crash, a hang, or exit 0 with a DIFFERENT picture.
#  That last one is the defect this exists for.  get_next_line answers NULL
#  both at end of file and when a malloc inside it fails, and a failed copy in
#  gnl_save_rest dropped the rest of its buffer while the next call carried on
#  reading the fd — rows vanished from the middle of the map, the shorter map
#  was still closed, and the program rendered a scene that was not the file's
#  with exit 0.  Found on 2026-10-06 by injection; nothing in this suite could
#  reach it, because nothing made an allocation fail.
#
#  Two guards keep the check from passing on nothing: the run must make at
#  least one allocation and draw a reference frame, and at least one injected
#  failure must come back as "Error" — if none does, the shim never took
#  effect and every "unchanged render" would be a run nothing was done to.
#  ---------------------------------------------------------------------------
c3_oom_shim()
{
	[ -f "$T/c3_oom.so" ] && return 0
	cat > "$T/c3_oom.c" <<'SHIM'
#define _GNU_SOURCE
#include <stdlib.h>
#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>
static long	g_n;
static long	g_at = -1;
static int	g_init;
static void	*(*g_real)(size_t);
void	*malloc(size_t size)
{
	if (!g_real)
		g_real = (void *(*)(size_t))dlsym(RTLD_NEXT, "malloc");
	if (!g_init && (g_init = 1) && getenv("FAIL_AT"))
		g_at = atol(getenv("FAIL_AT"));
	if (++g_n == g_at)
		return (NULL);
	return (g_real(size));
}
__attribute__((destructor)) static void	report(void)
{
	char	buf[64];
	int		len;

	if (!getenv("C3_OOM_COUNT"))
		return ;
	len = snprintf(buf, sizeof(buf), "C3_MALLOCS=%ld\n", g_n);
	if (write(2, buf, len) < 0)
		return ;
}
SHIM
	cc -shared -fPIC -o "$T/c3_oom.so" "$T/c3_oom.c" -ldl 2>/dev/null
}

c3_oom()
{
	local desc="$1" bin="$2" scene="$3" n i rc out same ok1=0 ok0=0 bad=0
	local first=""

	if ! c3_oom_shim; then
		skip "$desc" "could not build the malloc-failure shim"
		return
	fi
	n=$(C3_OOM_COUNT=1 MLX_LOOPS=1 LD_PRELOAD="$T/c3_oom.so" "$bin" \
		"$scene" 2>&1 >/dev/null | sed -n 's/^C3_MALLOCS=//p')
	rm -f "$T"/oomref*.ppm
	MLX_SNAP="$T/oomref" MLX_LOOPS=1 "$bin" "$scene" >/dev/null 2>&1
	if [ -z "$n" ] || [ "$n" -lt 1 ] || [ ! -f "$T/oomref000.ppm" ]; then
		ko "$desc" "no allocation count or no reference frame — nothing \
was measured"
		return
	fi
	for i in $(seq 1 "$n"); do
		rm -f "$T"/oomrun*.ppm
		out=$(FAIL_AT=$i MLX_SNAP="$T/oomrun" MLX_LOOPS=1 \
			LD_PRELOAD="$T/c3_oom.so" timeout 20 "$bin" "$scene" 2>&1 >/dev/null)
		rc=$?
		same=0
		if [ $rc -eq 0 ]; then
			c3_differ "$T/oomref000.ppm" "$T/oomrun000.ppm"
			[ $? -eq 1 ] && same=1
		fi
		if [ $rc -eq 1 ] && [ "$(printf '%s\n' "$out" | head -1)" = "Error" ]
		then
			ok1=$((ok1 + 1))
		elif [ $same -eq 1 ]; then
			ok0=$((ok0 + 1))
		else
			bad=$((bad + 1))
			[ -z "$first" ] && first="malloc #$i: exit $rc, $( \
				[ -f "$T/oomrun000.ppm" ] && echo 'a different frame' \
				|| echo 'no frame')"
		fi
	done
	if [ "$bad" -gt 0 ]; then
		ko "$desc" "$bad of $n injected failures went wrong — first: $first"
	elif [ "$ok1" -eq 0 ]; then
		ko "$desc" "no injected failure was ever reported — the shim did not \
take effect, so nothing was tested"
	else
		ok "$desc ($n allocations: $ok1 reported, $ok0 harmless)"
	fi
}

#  Bonus-only keycodes (space and E both toggle a door).
C3_SPACE=32
C3_E=101

#  ---------------------------------------------------------------------------
#  c3_repeat <keycode> <n> — a comma-separated list of the same key, n times.
#
#  This exists because the obvious idiom is silently wrong:
#
#      printf '%s,%.0s' 119 $(seq 1 6)     ->  "119,2,4,6,"
#
#  printf reuses the format until the arguments run out, and that format has
#  TWO conversions, so it consumes the arguments in pairs — the first of each
#  pair is printed, the second discarded.  After the first iteration it is
#  printing the seq numbers, not the keycode.  Four checks in this suite were
#  replaying "119,2,4,6" and reporting a pass on it: keycodes 2, 4 and 6 are
#  not keys the program handles, so "50 presses of W" was really 1 press of W
#  and 24 presses of nothing.
#
#  The fix is a format with ONE conversion and the keycode as a literal.
#  ---------------------------------------------------------------------------
c3_repeat()
{
	local out
	out=$(printf "$1,%.0s" $(seq 1 "$2"))
	printf '%s' "${out%,}"
}

#  ---------------------------------------------------------------------------
#  c3_behind <scene> <keys> — the compass face in the centre column after the
#  keys AND a half turn, from the last frame of a bonus run ("" if no frame).
#
#  This is how the door checks tell WHERE the player ended up.  Comparing the
#  final frames of a shut-door walk and an open-door walk cannot: an opened
#  door is drawn OD and a shut one DO, so the frames differ even if the open
#  door had stopped the player like a wall — both "an open door admits the
#  player" checks passed on exactly that (2026-10-06).  Turned round, the
#  player who got through faces the door from the far side and sees OD; the
#  one stopped short of it faces the wall behind them and sees a wall face.
#  The half turn is read from the bonus ROT_SPEED, so a retuned rotation
#  fails loudly here instead of quietly looking somewhere else.
#  ---------------------------------------------------------------------------
c3_behind()
{
	local rot n last
	rot=$(grep -oE '^# define ROT_SPEED 0\.[0-9]+' includes/cub3d_bonus.h \
		| grep -oE '0\.[0-9]+')
	n=$(python3 -c "import math; print(round(math.pi / $rot))" 2>/dev/null)
	[ -n "$n" ] || return
	rm -f "$T/tb"*.ppm
	MLX_SNAP="$T/tb" MLX_KEYS="$2,$(c3_repeat "$C3_LEFT" "$n")" MLX_LOOPS=1 \
		"$CUBB" "$1" >/dev/null 2>&1
	last=$(ls "$T/tb"*.ppm 2>/dev/null | tail -1)
	[ -n "$last" ] || return
	c3_frame faces "$last" "$1" | awk -v c="$((C3_WIN_W / 2))" \
		'$1 == c {print $2}'
}
