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
#  cub3D tester — entry point.
#
#  cub3D prints nothing when it works.  It opens a window, raycasts, and waits
#  for input.  So the only product of a correct run is PIXELS, and the only
#  honest way to check pixels is to compute what they should be with a second,
#  independent implementation — which is what lib/expect.py is.
#
#  MANDATORY AND BONUS ARE SEPARATE BINARIES here (srcs/ and srcs_bonus/, two
#  Makefile targets), and they take DIFFERENT scene formats: the bonus adds the
#  DO and OD door textures, so a mandatory scene is rejected by the bonus
#  binary and vice versa.  Each part therefore builds its own fixtures.
#
#  Usage:
#      ./tester/run.sh              mandatory only
#      ./tester/run.sh --bonus      bonus only
#      ./tester/run.sh --all        both
#      ./tester/run.sh -s 20        one section
#      ./tester/run.sh --help

set -u

TESTER_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$TESTER_DIR")"
REPO_ROOT="$(cd "$PROJECT_DIR/../.." && pwd)"

# shellcheck source=/dev/null
source "$REPO_ROOT/tools/tester_lib.sh"
STUB="$REPO_ROOT/tools/mlx_stub.c"

T="$(tmpdir)"
cd "$PROJECT_DIR" || exit 2
need Makefile includes/cub3d.h srcs/main.c maps textures libft minilibx

# shellcheck source=/dev/null
source "$TESTER_DIR/lib/common.sh"

#  Declared here so that `set -u` gives a readable error rather than an
#  unbound-variable abort if a section is somehow reached before the build.
CUB=""
CUBB=""
C3_WIN_W=""
C3_WIN_H=""
C3_PLANE=""

tl_parse_args "$@"

tl_header "cub3D tester" \
	"a raycaster's only output is pixels, so every geometric claim is \
checked against a second raycaster"

if ! c3_geometry; then
	printf 'could not read WIN_W/WIN_H/plane from the project sources\n' >&2
	exit 2
fi

#  With --section the build section may not run, and it is the build section
#  that produces the headless binaries every other section needs. The same
#  holds for --bonus: the build section is mandatory/00, so a bonus-only run
#  used to start with no binaries at all (14 passed, 74 failed, every bonus
#  check running an empty path).
if { [ -n "$TL_SECTION" ] && [ "$TL_SECTION" != "00" ]; } \
	|| [ "$TL_RUN_MANDATORY" != 1 ]; then
	c3_build_headless || { summary; exit $TESTER_RC; }
fi

if [ "$TL_RUN_MANDATORY" = 1 ]; then
	tl_run_part "$TESTER_DIR/mandatory" "MANDATORY — cub3D"
fi
if [ "$TL_RUN_BONUS" = 1 ]; then
	tl_run_part "$TESTER_DIR/bonus" "BONUS — doors, minimap, mouse-look"
fi

make fclean >/dev/null 2>&1
summary
exit $TESTER_RC
