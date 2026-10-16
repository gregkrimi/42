# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    20_map.sh                                          :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 20 — the map grid.
#
#  Four rules, quoted from the subject:
#
#    "The map must be composed of only 6 possible characters: 0 for an empty
#     space, 1 for a wall, and N,S,E or W for the player's start position and
#     spawning orientation."
#    "The map must be closed/surrounded by walls, if not the program must
#     return an error."
#    "The map must be parsed as it looks in the file.  Spaces are a valid part
#     of the map and are up to you to handle.  You must be able to parse any
#     kind of map, as long as it respects the rules of the map."
#    "Except for the map content which always has to be the last..."
#
#  The closure rule is the one with teeth, and the reason is worth stating: a
#  ray that escapes an unsealed map never hits anything, so the DDA loop never
#  terminates.  An open map is not a cosmetic complaint — it is a hang.

section "The six legal characters, and nothing else"

c3_map_rej()
{
	c3_scene "m20" "$2" >/dev/null
	c3_rej "$T/m20.cub" "$1"
}

c3_map_acc()
{
	c3_scene "m20" "$2" >/dev/null
	c3_acc "$T/m20.cub" "$1"
}

c3_map_acc "a minimal 3x3 map with one player is accepted" '111
1N1
111
'

for c3_ch in 2 9 x X A Z . - '#' '*' '@' '/' '\' '"'; do
	c3_map_rej "the character '$c3_ch' in the map is refused" "111
1${c3_ch}1
1N1
111
"
done

#  A tab is not a space. The subject lists spaces as valid map content and says
#  nothing about tabs, and a tab that reached the grid would occupy one cell
#  while looking like eight — so the map would not be "as it looks in the file"
#  for anybody reading it.
c3_map_rej "a tab inside the map is refused" '1111
1'"$(printf '\t')"'N1
1111
'

#  A carriage return: a file saved on Windows. It must be an error, not a
#  crash and not a silently mangled last column.
printf '%s\n' "$C3_HDR" > "$T/crlf.cub"
printf '111\r\n1N1\r\n111\r\n' >> "$T/crlf.cub"
c3_rej "$T/crlf.cub" "a CRLF map is refused rather than mis-parsed"

section "The map must be closed"

c3_map_rej "a map with a hole in the top wall is refused" '1101
1001
1N01
1111
'
c3_map_rej "a map with a hole in the bottom wall is refused" '1111
1001
1N01
1101
'
c3_map_rej "a map with a hole in the left wall is refused" '1111
1001
0N01
1111
'
c3_map_rej "a map with a hole in the right wall is refused" '1111
1000
1N01
1111
'
c3_map_rej "a walkable cell on the very first row is refused" '1N11
1001
1111
'
c3_map_rej "a walkable cell on the very last row is refused" '1111
1001
1N11
'
c3_map_rej "a ragged row that ends beside floor is refused" '11111
100
1N001
11111
'
c3_map_rej "a space beside floor is refused (space is the void)" '11111
1 001
1N001
11111
'
c3_map_rej "a space directly above floor is refused" '11111
11 11
1N001
11111
'
#  The other half of the rule.  This check was named "a space diagonally is
#  fine but orthogonally is not" and only ever tested the orthogonal case, so
#  a validator that also sealed the DIAGONALS — refusing legal maps — passed.
#  Here the space at row 1 touches floor only at a corner.
c3_map_acc "a space touching floor only diagonally is accepted" '11111
1 111
110N1
11111
'

#  Spaces are legal map content when they are not adjacent to anything
#  walkable — an L-shaped or offset map is exactly what the subject means by
#  "you must be able to parse any kind of map".
c3_map_acc "an offset map padded with spaces is accepted" '  111
  1N1
11111
10001
11111
'
c3_map_acc "an L-shaped map is accepted" '1111
1001
100111
1N0001
111111
'
c3_map_acc "a map with interior pillars is accepted" '1111111
1000001
1010101
100N001
1010101
1000001
1111111
'

section "Exactly one player, in one of four orientations"

c3_map_rej "a map with no player is refused" '111
101
111
'
c3_map_rej "a map with two players is refused" '1111
1NS1
1111
'
c3_map_rej "a map with two players far apart is refused" '11111
1N001
10001
1000E
11111
'

for c3_dir in N S E W; do
	c3_map_acc "a map spawning $c3_dir is accepted" "11111
10001
10${c3_dir}01
10001
11111
"
done

section "Blank lines inside the map"

#  THE DEFECT THIS SECTION EXISTS FOR.
#
#  The subject reserves the empty line as an element separator and names the
#  map as the exception: "Except for the map content, each type of element can
#  be separated by one or more empty lines."  So an empty line inside the map
#  is a misconfiguration.
#
#  It was accepted before this audit, and silently: validate_map walks
#  `while (grid[i][j])`, so a zero-length row has no cells and is stepped
#  straight over, while still counting toward the height.  is_wall then reports
#  every column of it as a wall, because j is past the row's end.  The result
#  was a map split in two and rendered with a solid slab where the blank line
#  had been — accepted, drawn, and not the map in the file.
printf '%s\n' "$C3_HDR" > "$T/gap.cub"
printf '1111\n1001\n1111\n\n1111\n1N01\n1111\n' >> "$T/gap.cub"
c3_rej "$T/gap.cub" "a blank line in the middle of the map is refused"

printf '%s\n' "$C3_HDR" > "$T/gap2.cub"
printf '11111\n1N001\n\n11111\n' >> "$T/gap2.cub"
c3_rej "$T/gap2.cub" "a blank line before the closing wall is refused"

#  A row of SPACES is a different thing and stays legal: spaces are valid map
#  cells standing for void, and such a row is only void the map already allows
#  anywhere else. Rejecting it would be a rule the subject does not make.
printf '%s\n' "$C3_HDR" > "$T/sparow.cub"
printf '111\n1N1\n111\n   \n111\n101\n111\n' >> "$T/sparow.cub"
c3_acc "$T/sparow.cub" "a row of spaces inside the map is accepted (void)"

#  Trailing blank lines are what every editor leaves behind and must not be a
#  failure.
printf '%s\n' "$C3_HDR" > "$T/trail.cub"
printf '111\n1N1\n111\n\n\n\n' >> "$T/trail.cub"
c3_acc "$T/trail.cub" "trailing blank lines after the map are accepted"

section "The map is last"

#  "Except for the map content which always has to be the last" — so an element
#  line appearing after the map has begun is not an element any more. It is a
#  map row, made of characters the map does not allow, and must be refused.
printf '%s\n' "$C3_HDR" > "$T/after.cub"
printf '111\n1N1\n111\nNO ./textures/north.xpm\n' >> "$T/after.cub"
c3_rej "$T/after.cub" "an element line after the map is refused"

printf 'NO ./textures/north.xpm\n111\n1N1\n111\nSO ./textures/south.xpm\nWE ./textures/west.xpm\nEA ./textures/east.xpm\nF 220,100,0\nC 30,30,80\n' \
	> "$T/before.cub"
c3_rej "$T/before.cub" "a map before the elements are complete is refused"

section "Sizes"

#  A one-cell map cannot be sealed AND hold a player, so it must be refused;
#  the smallest legal map is 3x3.
c3_map_rej "a 1x1 map is refused" 'N
'
c3_map_rej "a map that is only walls is refused (no player)" '111
111
111
'

#  A large map must parse without a stack or a quadratic surprise. 200x200 is
#  40 000 cells; validate_map calls ft_strlen per neighbour test, so this is
#  also the section's one performance observation.
python3 - "$T/big.cub" <<'PY'
import sys
hdr = ("NO ./textures/north.xpm\nSO ./textures/south.xpm\n"
       "WE ./textures/west.xpm\nEA ./textures/east.xpm\n"
       "F 220,100,0\nC 30,30,80\n\n")
n = 200
rows = ['1' * n]
for i in range(n - 2):
    rows.append('1' + '0' * (n - 2) + '1')
rows.append('1' * n)
rows[n // 2] = '1' + '0' * (n // 2 - 1) + 'N' + '0' * (n - n // 2 - 2) + '1'
open(sys.argv[1], 'w').write(hdr + '\n'.join(rows) + '\n')
PY
c3_start=$(date +%s%N)
c3_acc "$T/big.cub" "a 200x200 map is accepted"
c3_ms=$(( ($(date +%s%N) - c3_start) / 1000000 ))
note "the 200x200 map parsed and rendered in ${c3_ms} ms"
