# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    10_config.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 10 — the scene file.
#
#  The sheet makes this pass/fail for the entire defence:
#
#    "Also, check that the program returns an error and exits properly when the
#     configuration file is misconfigured (for example an unknown key, double
#     keys, an invalid path..) or if the filename doesn't end with the .cub
#     extension.  If not, the defense is over and use the appropriate flag
#     incomplete work, crash..."
#
#  So every check here asks the same three things at once: does it refuse, does
#  it exit 1, and does it print "Error\n" first — the subject's exact words:
#  'the program must exit properly and return "Error\n" followed by an explicit
#  error message of your choice'.  c3_rej distinguishes ACCEPTED from CRASHED
#  from "refused but said the wrong thing", because they are three different
#  problems and only one of them is a parser bug.

section "The argument itself"

c3_scene ok10 '111
1N1
111
' >/dev/null

#  $CUB, not ./cub3D. Under --section 10 the build section never ran, so
#  ./cub3D may not exist at all — and a check that runs a missing program
#  reports the shell's "not found" as the program's behaviour, which is a
#  failure invented by the harness.
c3_rej_args()
{
	local out rc
	out=$(timeout 10 "$CUB" "$@" 2>&1)
	rc=$?
	#  The FIRST line, exactly "Error", as c3_rej requires.  This used to grep
	#  for ^Error on any line, so "Errors" or text printed first passed — the
	#  weakness fixed in c3_rej on 2026-10-06 and missed in this copy of it.
	if [ "$rc" -eq 1 ] && [ "$(printf '%s\n' "$out" | head -1)" = "Error" ]
	then
		ok "$C3_DESC"
	elif [ "$rc" -ge 124 ]; then
		ko "$C3_DESC" "exit $rc — hung or crashed"
	else
		ko "$C3_DESC" "exit $rc: $(printf '%s' "$out" | head -1)"
	fi
}

C3_DESC="no argument is refused"; c3_rej_args
C3_DESC="two arguments are refused"; c3_rej_args "$T/ok10.cub" "$T/ok10.cub"
C3_DESC="three arguments are refused"; c3_rej_args a b c
C3_DESC="an empty argument is refused"; c3_rej_args ""

#  "or if the filename doesn't end with the .cub extension"
cp "$T/ok10.cub" "$T/ok10.txt"
cp "$T/ok10.cub" "$T/ok10.cub.bak"
cp "$T/ok10.cub" "$T/.cub"
c3_rej "$T/ok10.txt" "a .txt scene is refused (wrong extension)"
c3_rej "$T/ok10.cub.bak" "a .cub.bak scene is refused (extension not last)"
c3_rej "$T/.cub" "a file named exactly \".cub\" is refused (no name before it)"
c3_rej "$T/does_not_exist.cub" "a missing file is refused"
c3_rej "$T" "a directory is refused"

#  A directory whose NAME ends in .cub passes the extension test and then
#  fails to read. open() succeeds on a directory on Linux and read() returns
#  EISDIR, so this is the one case where the extension check and the open both
#  wave it through and only the empty result catches it.
mkdir -p "$T/adir.cub"
c3_rej "$T/adir.cub" "a directory named *.cub is refused"

section "Every element the sheet names can be configured"

#  The sheet lists them one by one: NO, EA, SO, WE, F, C and the map. A scene
#  missing any single one must be refused — which is also how each identifier
#  is proven to be READ rather than ignored.
c3_missing()
{
	printf '%s\n' "$C3_HDR" | grep -v "^$1 " > "$T/miss_$1.cub"
	printf '111\n1N1\n111\n' >> "$T/miss_$1.cub"
	c3_rej "$T/miss_$1.cub" "a scene with no $1 element is refused"
}

for c3_id in NO SO WE EA F C; do
	c3_missing "$c3_id"
done

#  ...and the map itself.
printf '%s\n' "$C3_HDR" > "$T/miss_map.cub"
c3_rej "$T/miss_map.cub" "a scene with no map is refused"

section "Duplicate and unknown keys"

#  "an unknown key, double keys"
for c3_id in NO SO WE EA F C; do
	{ printf '%s\n' "$C3_HDR"; grep "^$c3_id " <<< "$C3_HDR"; \
		printf '111\n1N1\n111\n'; } > "$T/dup_$c3_id.cub"
	c3_rej "$T/dup_$c3_id.cub" "a duplicated $c3_id element is refused"
done

{ printf '%s\n' "$C3_HDR"; printf 'XX ./textures/north.xpm\n'; \
	printf '111\n1N1\n111\n'; } > "$T/unknown.cub"
c3_rej "$T/unknown.cub" "an unknown key (XX) is refused"

#  An identifier that is a PREFIX of a real one, and one that is a real one
#  with something glued on. Both must be refused, and for the right reason:
#  is_element_line requires whitespace after the identifier, so "NOPE" is not
#  an element — it becomes the first map line and fails there.
{ printf '%s\n' "$C3_HDR"; printf 'NOPE ./textures/north.xpm\n'; \
	printf '111\n1N1\n111\n'; } > "$T/glued.cub"
c3_rej "$T/glued.cub" "an identifier with a suffix (NOPE) is refused"

{ printf 'N ./textures/north.xpm\n'; printf '%s\n' "$C3_HDR"; \
	printf '111\n1N1\n111\n'; } > "$T/short.cub"
c3_rej "$T/short.cub" "a one-letter texture identifier (N) is refused"

section "Texture paths"

#  "an invalid path" — and this one has to reach the LOADER, not the parser:
#  the path is syntactically fine, the file simply is not there.
{ printf '%s\n' "$C3_HDR" | sed 's|./textures/north.xpm|./textures/nope.xpm|'; \
	printf '111\n1N1\n111\n'; } > "$T/nopath.cub"
c3_rej "$T/nopath.cub" "a texture path that does not exist is refused"

#  A path pointing at something that is not an XPM at all.
{ printf '%s\n' "$C3_HDR" | sed 's|./textures/north.xpm|./Makefile|'; \
	printf '111\n1N1\n111\n'; } > "$T/notxpm.cub"
c3_rej "$T/notxpm.cub" "a texture path pointing at a non-XPM file is refused"

{ printf '%s\n' "$C3_HDR" | sed 's|NO ./textures/north.xpm|NO|'; \
	printf '111\n1N1\n111\n'; } > "$T/emptypath.cub"
c3_rej "$T/emptypath.cub" "a texture identifier with no path is refused"

{ printf '%s\n' "$C3_HDR" | sed 's|NO ./textures/north.xpm|NO   |'; \
	printf '111\n1N1\n111\n'; } > "$T/wspath.cub"
c3_rej "$T/wspath.cub" "a texture identifier followed only by spaces is refused"

section "Floor and ceiling colours"

c3_color()
{
	{ printf '%s\n' "$C3_HDR" | sed "s|^F 220,100,0|F $1|"; \
		printf '111\n1N1\n111\n'; } > "$T/col.cub"
	c3_rej "$T/col.cub" "floor colour \"$1\" is refused"
}

#  "R,G,B colors in range [0,255]" — so the boundaries matter in both
#  directions, and the FORMAT matters as much as the range.
c3_color '256,0,0'
c3_color '0,256,0'
c3_color '0,0,256'
c3_color '-1,0,0'
c3_color '+1,0,0'
c3_color '1,2'
c3_color '1,2,3,4'
c3_color '1,,3'
c3_color 'a,b,c'
c3_color '1,2,x'
c3_color '1.5,2,3'
c3_color ''
c3_color '999999999999,0,0'

#  ...and the legal extremes must be ACCEPTED, or the range check is just a
#  rejection machine. A check that only ever refuses proves nothing about
#  where the boundary is.
c3_accept_color()
{
	{ printf '%s\n' "$C3_HDR" | sed "s|^F 220,100,0|F $1|"; \
		printf '111\n1N1\n111\n'; } > "$T/colok.cub"
	c3_acc "$T/colok.cub" "floor colour \"$1\" is accepted"
}

c3_accept_color '0,0,0'
c3_accept_color '255,255,255'
c3_accept_color '  10 , 20 , 30  '
c3_accept_color '000,001,255'

section "Layout freedom the subject grants"

#  "Except for the map content which always has to be the last, each type of
#   element can be set in any order in the file."
printf 'C 30,30,80\nF 220,100,0\nEA ./textures/east.xpm\nWE ./textures/west.xpm\nSO ./textures/south.xpm\nNO ./textures/north.xpm\n\n111\n1N1\n111\n' \
	> "$T/reorder.cub"
c3_acc "$T/reorder.cub" "elements in any order are accepted"

#  "Except for the map content, each type of element can be separated by one or
#   more empty lines."
printf 'NO ./textures/north.xpm\n\n\n\nSO ./textures/south.xpm\n\nWE ./textures/west.xpm\n\n\nEA ./textures/east.xpm\n\nF 220,100,0\n\n\n\n\nC 30,30,80\n\n\n111\n1N1\n111\n' \
	> "$T/blanks.cub"
c3_acc "$T/blanks.cub" "many blank lines between elements are accepted"

#  "Except for the map, each type of information from an element can be
#   separated by one or more spaces."
printf 'NO      ./textures/north.xpm\nSO\t./textures/south.xpm\nWE   ./textures/west.xpm\nEA ./textures/east.xpm\nF    220,  100 ,0\nC 30,30,80\n\n111\n1N1\n111\n' \
	> "$T/spacing.cub"
c3_acc "$T/spacing.cub" "extra spaces and tabs inside an element are accepted"

#  A file that does not end with a newline is a real thing an editor produces,
#  and the last map row must still be read.
printf 'NO ./textures/north.xpm\nSO ./textures/south.xpm\nWE ./textures/west.xpm\nEA ./textures/east.xpm\nF 220,100,0\nC 30,30,80\n\n111\n1N1\n111' \
	> "$T/nonewline.cub"
c3_acc "$T/nonewline.cub" "a file with no trailing newline is accepted"

section "A NUL byte in the scene is refused"

#  A .cub file is text, and get_next_line cannot represent a NUL: it joins each
#  read chunk with ft_strjoin, which stops at the first '\0', so the rest of
#  that chunk silently vanished.  "11111\0INVALID" was read as "11111" (a
#  partner's audit, 2026-09-28) -- and, worse, a NUL could hide a whole unclosed
#  stretch of map, which was then accepted.  Written with printf, because a
#  shell variable cannot hold a NUL.  Each case goes through BOTH binaries: the
#  bonus has its own parse_bonus.c.
c3_nul()
{
	local name="$1" body="$2" desc="$3"
	printf "$C3_NUL_HDR$body" > "$T/$name.cub"
	printf "$C3_NUL_BHDR$C3_NUL_HDR$body" > "$T/${name}_b.cub"
	c3_rej "$T/$name.cub" "$desc"
	c3_rej "$T/${name}_b.cub" "PARITY: the bonus binary also refuses it ($name)" \
		"$CUBB"
}
C3_NUL_HDR='NO ./textures/north.xpm\nSO ./textures/south.xpm\nWE ./textures/west.xpm\nEA ./textures/east.xpm\nF 220,100,0\nC 30,30,80\n\n'
C3_NUL_BHDR='DO ./textures/door.xpm\nOD ./textures/door_open.xpm\n'
c3_nul nul_row '11111\n10N01\n10001\n11111\0INVALID\n' \
	"a NUL inside the last map row is refused (it used to hide 'INVALID')"
c3_nul nul_hides '11111\n10N01\n11111\n\0  garbage\n10000\n' \
	"a NUL hiding an unclosed stretch of map is refused"
c3_nul nul_tail '11111\n10N01\n10001\n11111\n\0' \
	"a NUL after an otherwise valid scene is refused"
