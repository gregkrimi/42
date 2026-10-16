# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    00_build.sh                                        :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 00 — the build, and the rules that make a build gradeable.
#
#  The sheet opens with this and it is pass/fail for the whole defence:
#  "Check that the project compiles well (without re-link) when you execute the
#  make command and that the executable name is cub3D.  If not, use the invalid
#  compilation flag at the end of the scale."
#
#  A relink is not cosmetic.  It means the Makefile's dependency graph is
#  wrong, and the grader sees it in one command: `make` twice in a row, with
#  nothing changed, must do nothing the second time.

section "The Makefile compiles cub3D, cleanly and without relinking"

make fclean >/dev/null 2>&1

if make >"$T/make.log" 2>&1; then
	ok "make succeeds"
else
	ko "make failed" "$(tail -3 "$T/make.log")"
fi

if [ -x ./cub3D ]; then
	ok "the executable is named cub3D, as the subject requires"
else
	ko "no executable named cub3D" "the sheet's first item fails on this"
fi

#  A second `make` with nothing changed must relink nothing. Comparing the
#  binary's modification time is the check the grader actually performs.
#
#  TO THE NANOSECOND (%.9Y), and only if there is a binary to compare.  These
#  read whole seconds (%Y) until 2026-10-06, and a link takes a fraction of
#  one: a Makefile planted to relink on EVERY make passed "does not relink"
#  in 10 trials out of 10, because both links landed in the same second.  And
#  with no ./cub3D at all, an empty time equalled an empty time.
c3_before=$(stat -c %.9Y ./cub3D 2>/dev/null)
make >"$T/make2.log" 2>&1
c3_after=$(stat -c %.9Y ./cub3D 2>/dev/null)
if [ -n "$c3_before" ] && [ "$c3_before" = "$c3_after" ]; then
	ok "a second make does not relink"
else
	ko "make relinks when nothing changed" "$(tail -3 "$T/make2.log")"
fi

#  An EDITED libft must reach the binary.  A `$(LIBFT):` rule with no
#  prerequisites is never re-run once libft.a exists, so a changed libft source
#  used to leave cub3D linked against the stale archive (found by a partner's
#  audit, 2026-09-28).  touch changes only the timestamp, which is all make reads.
c3_before=$(stat -c %.9Y ./cub3D 2>/dev/null)
sleep 1
touch libft/ft_strlen.c
make >"$T/make3.log" 2>&1
c3_after=$(stat -c %.9Y ./cub3D 2>/dev/null)
if [ -n "$c3_before" ] && [ "$c3_before" != "$c3_after" ]; then
	ok "editing a libft source rebuilds libft and relinks cub3D"
else
	ko "an edited libft source does not reach cub3D" \
		"make said: $(tail -1 "$T/make3.log")"
fi
c3_before=$(stat -c %.9Y ./cub3D 2>/dev/null)
make >"$T/make4.log" 2>&1
c3_after=$(stat -c %.9Y ./cub3D 2>/dev/null)
if [ -n "$c3_before" ] && [ "$c3_before" = "$c3_after" ]; then
	ok "after that rebuild, a further make relinks nothing"
else
	ko "tracking libft made every make relink" "$(tail -2 "$T/make4.log")"
fi

if make bonus >"$T/makeb.log" 2>&1 && [ -x ./cub3D_bonus ]; then
	ok "make bonus builds the bonus binary"
else
	ko "make bonus failed" "$(tail -3 "$T/makeb.log")"
fi

section "A fresh clone builds on the first make"

#  What a grader actually has: the git-tracked files and nothing else -- no
#  libmlx.a, no objects.  One `make all bonus` must succeed.  MiniLibX's own
#  configure also builds its test program, which links -lbsd, under `set -e`:
#  on a machine without libbsd-dev the first make used to fail AFTER libmlx.a
#  was built, with the reason sent to /dev/null (a partner's audit hit exactly
#  that).  The Makefile now builds only the library, so the test program must
#  NOT appear -- that is what proves the -lbsd consumer is out of the path.
c3_fresh="$T/fresh"
rm -rf "$c3_fresh"
mkdir -p "$c3_fresh"
if git -C "$PROJECT_DIR" ls-files -z >/dev/null 2>&1; then
	git -C "$PROJECT_DIR" ls-files -z | (cd "$PROJECT_DIR" && tar --null -T - -cf -) \
		| tar -xf - -C "$c3_fresh"
	if [ -e "$c3_fresh/minilibx/libmlx.a" ]; then
		note "libmlx.a is tracked in git; the fresh-clone check is weaker"
	fi
	if (cd "$c3_fresh" && make all bonus >"$T/fresh.log" 2>&1) \
		&& [ -x "$c3_fresh/cub3D" ] && [ -x "$c3_fresh/cub3D_bonus" ]; then
		ok "a fresh clone builds cub3D and cub3D_bonus on the first make"
	else
		ko "a fresh clone does not build on the first make" \
			"$(tail -3 "$T/fresh.log" | tr '\n' '|')"
	fi
	if [ ! -e "$c3_fresh/minilibx/test/mlx-test" ]; then
		ok "MiniLibX is built as a library only (its -lbsd test program is \
not built)"
	else
		ko "the build compiles MiniLibX's test program" \
			"it links -lbsd: without libbsd-dev the first make fails"
	fi
	#  The first build's own log, where MiniLibX's -Wunused-result warning
	#  would surface if its output were simply un-silenced.
	if grep -qiE 'warning:' "$T/fresh.log"; then
		ko "the first build prints compiler warnings" \
			"$(grep -iE 'warning:' "$T/fresh.log" | head -2 | tr '\n' '|')"
	else
		ok "the first build's output shows no compiler warnings"
	fi
else
	skip "fresh-clone build" "the project is not in a git work tree"
fi
rm -rf "$c3_fresh"

section "The Makefile has the rules and the flags the subject names"

#  "$(NAME)" is the rule that builds the program, however it is spelled:
#  $(NAME):, ${NAME}: or the literal cub3D: are the same rule to make.
c3_has_rule()
{
	awk -v r="$1" 'index($0, r) == 1 \
		&& substr($0, length(r) + 1) ~ /^[ \t]*:/ {f = 1} END {exit !f}' Makefile
}
if c3_has_rule '$(NAME)' || c3_has_rule '${NAME}' || c3_has_rule 'cub3D'; then
	ok "Makefile defines the \$(NAME) rule that builds cub3D"
else
	ko "Makefile has no \$(NAME) rule" \
		"the subject lists \$(NAME), all, clean, fclean, re and bonus"
fi
for c3_rule in all clean fclean re bonus; do
	if c3_has_rule "$c3_rule"; then
		ok "Makefile defines the '$c3_rule' rule"
	else
		ko "Makefile has no '$c3_rule' rule" \
			"the subject lists \$(NAME), all, clean, fclean, re and bonus"
	fi
done

#  THE FLAGS ON THE COMMANDS, NOT IN THE FILE.  These used to grep the
#  Makefile's text, so "-Werror" in a comment — or in a variable no rule uses —
#  passed.  `make -n` from a clean tree prints every compile command the build
#  would run (libft's included: the recipe that calls its Makefile is run even
#  under -n, and the sub-make inherits -n), and every one of them is checked.
make fclean >/dev/null 2>&1
make -n all bonus >"$T/dry.log" 2>&1
c3_ncc=$(grep -cE ' -c ' "$T/dry.log")
for c3_flag in -Wall -Wextra -Werror; do
	c3_miss=$(grep -E ' -c ' "$T/dry.log" | grep -cv -- " $c3_flag\b")
	if [ "$c3_ncc" -gt 0 ] && [ "$c3_miss" -eq 0 ]; then
		ok "every one of the $c3_ncc compile commands passes $c3_flag"
	elif [ "$c3_ncc" -eq 0 ]; then
		ko "no compile command to inspect" \
			"make -n printed none — nothing was measured"
	else
		ko "$c3_miss of $c3_ncc compile commands lack $c3_flag" \
			"$(grep -E ' -c ' "$T/dry.log" | grep -v -- " $c3_flag\b" | head -1)"
	fi
done
c3_notcc=$(grep -E ' -c ' "$T/dry.log" | grep -cvE '^cc ')
if [ "$c3_ncc" -gt 0 ] && [ "$c3_notcc" -eq 0 ]; then
	ok "every compile command runs cc, as the subject requires"
else
	ko "not every compile command runs cc" \
		"$(grep -E ' -c ' "$T/dry.log" | grep -vE '^cc ' | head -1)"
fi

#  The subject: "If your project allows you to use your libft, you must copy
#  its sources and its associated Makefile into a libft folder. Your project's
#  Makefile must compile the library by using its Makefile."
if [ -f libft/Makefile ] && grep -q 'MAKE) -C $(LIBFT_DIR)' Makefile; then
	ok "libft is vendored and built through its own Makefile"
else
	ko "libft is not built through its own Makefile" \
		"the subject requires the project's Makefile to call libft's"
fi

section "fclean removes everything the build produced"

make fclean >/dev/null 2>&1
if [ ! -e ./cub3D ] && [ ! -e ./cub3D_bonus ] && [ ! -e build ]; then
	ok "fclean removes both binaries and the object tree"
else
	ko "fclean left build output behind" \
		"$(ls -d cub3D cub3D_bonus build 2>/dev/null | tr '\n' ' ')"
fi

if [ ! -e libft/libft.a ]; then
	ok "fclean also cleans the vendored libft"
else
	ko "fclean left libft/libft.a behind" \
		"a recursive fclean is what the subject's clean rules mean"
fi

#  MiniLibX is built by this Makefile too, so its objects and archives are
#  build output like any other.  They are git-ignored, which is why this was
#  missed: after fclean `git status` looked clean while minilibx/obj/,
#  libmlx.a and libmlx_Linux.a were all still there for a grader to `ls`.
c3_left=$(ls -d minilibx/obj minilibx/libmlx.a minilibx/libmlx_Linux.a \
	2>/dev/null | tr '\n' ' ')
if [ -z "$c3_left" ]; then
	ok "fclean also removes what it built in minilibx/"
else
	ko "fclean left MiniLibX build output behind" "$c3_left"
fi

section "The sources pass the Norm"

if ! command -v norminette >/dev/null 2>&1; then
	skip "norminette" "norminette is not installed"
else
	#  The subject: "If you have bonus files/functions, they are included in
	#  the norm check, and you will receive a 0 if there is a norm error."
	#  So srcs_bonus/ is checked in the same breath as srcs/, not separately.
	#  libft is included too: it is the project's code, a grader runs the Norm
	#  over the whole repository, and this check once left it out -- so libft
	#  Norm errors could sit behind a green line.
	#
	#  An error count of zero is only clean if norminette really LOOKED: a
	#  broken install that prints nothing counts no errors too.  So every .c
	#  and .h under those four directories must come back "OK!".
	c3_norm=$(norminette srcs srcs_bonus includes libft 2>&1 | grep -c ': Error')
	c3_nok=$(norminette srcs srcs_bonus includes libft 2>&1 | grep -c ': OK!')
	c3_nfiles=$(find srcs srcs_bonus includes libft -name '*.[ch]' | wc -l)
	if [ "$c3_nok" -ne "$c3_nfiles" ] && [ "${c3_norm:-1}" -eq 0 ]; then
		ko "norminette passed only $c3_nok of $c3_nfiles files" \
			"and reported no error — it did not check them all"
	elif [ "${c3_norm:-1}" -eq 0 ]; then
		ok "norminette is clean over srcs/, srcs_bonus/, includes/ and libft/ \
($c3_nok files)"
	else
		ko "norminette reports $c3_norm error(s)" \
			"$(norminette srcs srcs_bonus includes libft 2>&1 | grep ': Error' \
				| head -3 | tr '\n' '|')"
	fi
fi

section "Only the functions the subject allows are called"

#  THE ALLOWED LIST, AND WHY THIS IS READ OFF THE OBJECT FILES.
#
#  The subject permits: open, close, read, write, printf, malloc, free, perror,
#  strerror, exit, gettimeofday, the math library, and MiniLibX.  A grep over
#  the sources would trip over the word in a comment and would miss a call the
#  compiler emits on its own.  The symbol table is the fact.
#
#  THE LINKED BINARY IS THE WRONG PLACE TO READ IT.  `nm -u ./cub3D` here lists
#  72 symbols including calloc, getenv, gethostname, lseek, mmap and munmap —
#  every one of them pulled in by MiniLibX and X11, none of them the project's.
#  Judging the student on those would be a fabricated failure.  The project's
#  OWN objects are the right scope, with the symbols they define among
#  themselves subtracted so a cross-file call is not mistaken for an import.
#
#  libft/libft.a is in scope too.  It is the project's own code — the subject
#  has it copied into the repository — and a forbidden call made from inside
#  a libft function is still the project making it.  It was left out until
#  2026-10-06, so a strdup or a printf hidden in libft would have passed.
make >/dev/null 2>&1
c3_objs=$(ls build/srcs/*.o build/srcs/*/*.o 2>/dev/null | tr '\n' ' ')
if [ -z "$c3_objs" ] || [ ! -f libft/libft.a ]; then
	ko "no object files to inspect" \
		"the build did not produce build/srcs and libft/libft.a"
else
	c3_objs="$c3_objs libft/libft.a"
	c3_def=$(nm --defined-only $c3_objs 2>/dev/null \
		| awk 'NF==3 {print $3}' | sort -u)
	c3_und=$(nm -u $c3_objs 2>/dev/null \
		| awk 'NF==2 && $1 == "U" {print $2}' | sed 's/@.*//' | sort -u)
	#  A MEASUREMENT THAT FOUND NOTHING IS NOT A PASS.
	#
	#  The first version of this check ran `nm -u --defined-only=no`, which is
	#  not a legal flag combination.  nm printed its usage to stderr, the
	#  redirection swallowed it, the symbol list came back empty, and the
	#  check reported "no function outside the subject's list" — green, and
	#  measuring nothing at all.  An empty list now fails.
	if [ -z "$c3_und" ]; then
		ko "the symbol scan returned nothing" \
			"nm produced no undefined symbols — the measurement is broken, \
not clean"
	else
		c3_bad=""
		for c3_s in $c3_und; do
			printf '%s\n' "$c3_def" | grep -qx "$c3_s" && continue
			case "$c3_s" in
				open|open64|close|read|write|printf|malloc|free|perror \
				|strerror|exit|gettimeofday|_exit) ;;
				sin|cos|tan|atan|atan2|fabs|floor|ceil|sqrt|pow|round \
				|fmod) ;;
				mlx_*|ft_*|get_next_line) ;;
				_GLOBAL_OFFSET_TABLE_|__stack_chk_fail) ;;
				*) c3_bad="$c3_bad $c3_s" ;;
			esac
		done
		c3_n=$(printf '%s\n' "$c3_und" | wc -l)
		if [ -z "$c3_bad" ]; then
			ok "all $c3_n symbols the project's objects and libft.a import \
are allowed (libc, MiniLibX or math)"
		else
			ko "the project calls function(s) the subject does not allow" \
				"outside the list:$c3_bad"
		fi
	fi

	#  THE DETECTOR MUST BE ABLE TO SAY NO.
	#
	#  A green column above means nothing unless the same code goes red on an
	#  object that really does call something forbidden.  This compiles one
	#  that calls strdup and system, scans it alongside the project's objects,
	#  and requires both names to come back.
	printf '#include <stdlib.h>\n#include <string.h>\n'\
'void c3_probe(void) { char *p = strdup("x"); (void)system("true"); free(p); }\n' \
		> "$T/forbidden.c"
	if cc -w -c "$T/forbidden.c" -o "$T/forbidden.o" 2>/dev/null; then
		c3_probe=$(nm -u "$T/forbidden.o" 2>/dev/null \
			| awk 'NF==2 && $1 == "U" {print $2}' | sed 's/@.*//' | sort -u)
		if printf '%s\n' "$c3_probe" | grep -qx strdup \
			&& printf '%s\n' "$c3_probe" | grep -qx system; then
			ok "the symbol scan detects strdup and system in a probe object \
(it can say no)"
		else
			ko "the symbol scan missed a deliberately forbidden call" \
				"saw: $(printf '%s' "$c3_probe" | tr '\n' ' ')"
		fi
	else
		skip "symbol-scan validation" "the probe object did not compile"
	fi
fi

section "The project links against the headless MiniLibX"

c3_build_headless
