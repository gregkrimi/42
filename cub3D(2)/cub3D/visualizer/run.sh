#!/usr/bin/env bash
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    run.sh                                             :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  cub3D visualizer — see what a scene means before running it.

set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$HERE")"

usage()
{
	cat <<'EOF'

cub3D visualizer — the arithmetic a .cub file does not show you

  ./visualizer/run.sh [mode] <scene.cub> [options]

what to draw
  --map        (default)  the grid, the player, and every cell open to the
                          void marked — the "closed/surrounded by walls" rule,
                          drawn instead of reported
  --rays                  a top-down fan of rays from the player to the walls,
                          each shaded by the compass face it ends on
  --columns               the screen column by column: which face, how far,
                          how tall the strip
  --view                  the first-person view rendered in the terminal
  --dda <col=N>           one ray's march, step by step, and why it picked the
                          face it did

options
  --no-color
  n=<N>        --rays: how many rays to cast          (default 41)
  step=<N>     --columns: sample every Nth column     (default WIN_W/32)
  col=<N>      --dda: which screen column to trace    (default WIN_W/2)
  cols=<N>     --view: terminal width                 (default 100)
  lines=<N>    --view: terminal height                (default 28)
  plane=<F>    camera-plane length, i.e. the field of view
  w=<N> h=<N>  window size

examples
  ./visualizer/run.sh maps/test.cub
        is the map sealed, where does the player start, do the textures exist

  ./visualizer/run.sh --rays maps/rooms.cub
        what the 66-degree field of view actually reaches

  ./visualizer/run.sh --dda maps/test.cub col=640
        one ray, step by step, and the face rule spelled out

EOF
}

if [ $# -eq 0 ] || [ "${1:-}" = "--help" ] || [ "${1:-}" = "-h" ]; then
	usage
	exit 0
fi

#  The window size and the field of view are read FROM the project's own
#  header, because the subject specifies neither: a window may be any size and
#  the camera-plane length is the author's choice.  A visualizer that
#  hard-coded them would be drawing a preference.  Everything the subject DOES
#  specify — the DDA, the perpendicular distance, the face rule — cubview.py
#  derives itself.
C3_W=$(grep -oE '^# define WIN_W [0-9]+' "$PROJECT_DIR/includes/cub3d.h" \
	2>/dev/null | grep -oE '[0-9]+')
C3_H=$(grep -oE '^# define WIN_H [0-9]+' "$PROJECT_DIR/includes/cub3d.h" \
	2>/dev/null | grep -oE '[0-9]+')
C3_P=$(grep -oE 'planex = 0\.[0-9]+' \
	"$PROJECT_DIR/srcs/parse/parse_player.c" 2>/dev/null \
	| head -1 | grep -oE '0\.[0-9]+')

#  Handed over as environment defaults, not appended as arguments: cubview.py
#  lets the LAST w=/h=/plane= win, so appended project values silently
#  replaced the user's own.
export CUBVIEW_W="$C3_W" CUBVIEW_H="$C3_H" CUBVIEW_PLANE="$C3_P"

cd "$PROJECT_DIR" || exit 2
exec python3 "$HERE/lib/cubview.py" "$@"
