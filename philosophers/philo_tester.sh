#!/usr/bin/env bash

# Generic tester for 42 "philosophers" mandatory project.
# - Designed to be reusable across student repositories.
# - Validates behavior from the subject without enforcing exact error messages.
# - Focuses on parsing, log format, termination rules, and basic stability.

set -u

detect_default_target_dir() {
	if [[ -d "philo" ]]; then
		printf "philo\n"
	elif [[ -d "philo2" ]]; then
		printf "philo2\n"
	else
		printf ".\n"
	fi
}

TARGET_DIR="$(detect_default_target_dir)"
BIN_NAME="philo"
RUN_HELGRIND=0
RUN_LEAKS=0

usage() {
	cat <<'EOF'
Usage: ./philo_tester.sh [options]

Options:
  -d, --dir <path>      Project directory containing Makefile (default: auto-detect)
  -b, --bin <name>      Binary name (default: philo)
  --helgrind            Run an optional helgrind race check
  --leaks               Run an optional valgrind leak check
  -h, --help            Show this help

Examples:
  ./philo_tester.sh
  ./philo_tester.sh -d philo2
  ./philo_tester.sh -d /path/to/philo --helgrind --leaks
EOF
}

while [[ $# -gt 0 ]]; do
	case "$1" in
		-d|--dir)
			if [[ $# -lt 2 ]]; then
				echo "Missing value for $1"
				exit 2
			fi
			TARGET_DIR="$2"
			shift 2
			;;
		-b|--bin)
			if [[ $# -lt 2 ]]; then
				echo "Missing value for $1"
				exit 2
			fi
			BIN_NAME="$2"
			shift 2
			;;
		--helgrind)
			RUN_HELGRIND=1
			shift
			;;
		--leaks)
			RUN_LEAKS=1
			shift
			;;
		-h|--help)
			usage
			exit 0
			;;
		*)
			echo "Unknown option: $1"
			usage
			exit 2
			;;
	esac
done

if [[ -t 1 ]]; then
	C_RESET=$'\033[0m'
	C_RED=$'\033[31m'
	C_GREEN=$'\033[32m'
	C_YELLOW=$'\033[33m'
	C_BLUE=$'\033[34m'
else
	C_RESET=""
	C_RED=""
	C_GREEN=""
	C_YELLOW=""
	C_BLUE=""
fi

PASS_COUNT=0
FAIL_COUNT=0
WARN_COUNT=0

pass() {
	printf "%s[PASS]%s %s\n" "$C_GREEN" "$C_RESET" "$1"
	PASS_COUNT=$((PASS_COUNT + 1))
}

fail() {
	printf "%s[FAIL]%s %s\n" "$C_RED" "$C_RESET" "$1"
	FAIL_COUNT=$((FAIL_COUNT + 1))
}

warn() {
	printf "%s[WARN]%s %s\n" "$C_YELLOW" "$C_RESET" "$1"
	WARN_COUNT=$((WARN_COUNT + 1))
}

info() {
	printf "%s[INFO]%s %s\n" "$C_BLUE" "$C_RESET" "$1"
}

section() {
	printf "\n%s== %s ==%s\n" "$C_BLUE" "$1" "$C_RESET"
}

if [[ ! -d "$TARGET_DIR" ]]; then
	echo "Target directory not found: $TARGET_DIR"
	exit 2
fi

BIN_PATH="$TARGET_DIR/$BIN_NAME"
MAKEFILE_PATH="$TARGET_DIR/Makefile"

TMP_DIR="$(mktemp -d)"
CASE_OUT="$TMP_DIR/stdout.txt"
CASE_ERR="$TMP_DIR/stderr.txt"
HG_ERR="$TMP_DIR/helgrind.err"
LEAK_ERR="$TMP_DIR/leaks.err"
trap 'rm -rf "$TMP_DIR"' EXIT

run_program() {
	local timeout_s="$1"
	shift
	: >"$CASE_OUT"
	: >"$CASE_ERR"
	timeout "$timeout_s" "$BIN_PATH" "$@" >"$CASE_OUT" 2>"$CASE_ERR"
	CASE_EC=$?
}

case_output_is_empty() {
	if [[ ! -s "$CASE_OUT" && ! -s "$CASE_ERR" ]]; then
		return 0
	fi
	return 1
}

log_line_count() {
	awk 'NF{c++} END{print c+0}' "$CASE_OUT"
}

death_count() {
	awk '$0 ~ /^[0-9]+ [0-9]+ died$/ {c++} END{print c+0}' "$CASE_OUT"
}

check_log_format() {
	local n_philos="$1"
	local bad_line

	bad_line="$(awk '
		NF && $0 !~ /^[0-9]+ [0-9]+ (has taken a fork|is eating|is sleeping|is thinking|died)$/ {
			printf("line %d: %s\n", NR, $0);
			exit 1;
		}
	' "$CASE_OUT")"
	if [[ -n "$bad_line" ]]; then
		fail "Invalid log format ($bad_line)"
		return 1
	fi

	bad_line="$(awk -v n="$n_philos" '
		NF && ($2 < 1 || $2 > n) {
			printf("line %d: invalid philosopher id %s\n", NR, $2);
			exit 1;
		}
	' "$CASE_OUT")"
	if [[ -n "$bad_line" ]]; then
		fail "Out-of-range philosopher id ($bad_line)"
		return 1
	fi
	return 0
}

check_no_lines_after_death() {
	local count_after
	count_after="$(awk '
		$0 ~ /^[0-9]+ [0-9]+ died$/ {seen=1; next}
		seen && NF {count++}
		END {print count+0}
	' "$CASE_OUT")"
	if (( count_after > 0 )); then
		warn "Found $count_after line(s) after death message"
	else
		pass "No extra lines after death message"
	fi
}

test_invalid_input() {
	local label="$1"
	shift
	run_program "2s" "$@"
	if [[ $CASE_EC -eq 124 ]]; then
		fail "$label: program timed out on invalid input"
		return
	fi
	if [[ $CASE_EC -eq 0 ]]; then
		fail "$label: expected non-zero exit code on invalid input"
		return
	fi
	if case_output_is_empty; then
		warn "$label: invalid input returned non-zero but produced no output"
	else
		pass "$label"
	fi
}

test_single_philo() {
	run_program "4s" 1 800 200 200
	if [[ $CASE_EC -eq 124 ]]; then
		fail "single philo: timed out"
		return
	fi
	if ! check_log_format 1; then
		return
	fi
	local d eat fork
	d="$(death_count)"
	eat="$(awk '/ is eating$/ {c++} END{print c+0}' "$CASE_OUT")"
	fork="$(awk '/ has taken a fork$/ {c++} END{print c+0}' "$CASE_OUT")"
	if (( d != 1 )); then
		fail "single philo: expected exactly 1 death, got $d"
		return
	fi
	if (( eat != 0 )); then
		fail "single philo: should not eat with one fork"
		return
	fi
	if (( fork < 1 )); then
		fail "single philo: expected at least one fork log"
		return
	fi
	pass "single philo behavior"
}

test_death_stop_case() {
	run_program "5s" 3 310 200 200
	if [[ $CASE_EC -eq 124 ]]; then
		fail "death case: timed out"
		return
	fi
	if ! check_log_format 3; then
		return
	fi
	local d
	d="$(death_count)"
	if (( d != 1 )); then
		fail "death case: expected exactly 1 death, got $d"
		return
	fi
	pass "death detection + stop"
	check_no_lines_after_death
}

test_must_eat_case() {
	local n=3
	local must=2
	local missing

	run_program "8s" "$n" 1200 100 100 "$must"
	if [[ $CASE_EC -eq 124 ]]; then
		fail "must_eat case: timed out (should stop)"
		return
	fi
	if ! check_log_format "$n"; then
		return
	fi
	if (( "$(death_count)" > 0 )); then
		fail "must_eat case: unexpected death before stop"
		return
	fi
	missing="$(awk -v n="$n" -v must="$must" '
		$0 ~ /^[0-9]+ [0-9]+ is eating$/ {c[$2]++}
		END {
			for (i = 1; i <= n; i++) {
				if (c[i] < must) {
					printf("id=%d ate=%d ", i, c[i] + 0);
					bad = 1;
				}
			}
			if (bad) exit 1;
		}
	' "$CASE_OUT" 2>/dev/null || true)"
	if [[ -n "$missing" ]]; then
		fail "must_eat case: some philosophers did not reach meal target ($missing)"
		return
	fi
	pass "must_eat stop behavior"
}

test_death_timing_single() {
	local death_ts

	run_program "4s" 1 800 200 200
	if [[ $CASE_EC -eq 124 ]]; then
		fail "death timing: timed out"
		return
	fi
	death_ts="$(awk '/^[0-9]+ [0-9]+ died$/ {print $1; exit}' "$CASE_OUT")"
	if [[ -z "$death_ts" ]]; then
		fail "death timing: no death line found"
		return
	fi
	if (( death_ts < 760 || death_ts > 900 )); then
		warn "death timing: death at ${death_ts}ms (expected around 800ms)"
	else
		pass "death timing sanity (${death_ts}ms)"
	fi
}

run_stress_profile() {
	local label="$1"
	local runs="$2"
	local timeout_s="$3"
	local expectation="$4"
	local n="$5"
	local t_die="$6"
	local t_eat="$7"
	local t_sleep="$8"
	local use_must="$9"
	local must="${10:-}"
	local i
	local timed_out=0
	local nonzero=0
	local died=0
	local margin

	margin=$((t_die - (t_eat + t_sleep)))
	if [[ "$use_must" == "yes" ]]; then
		info "stress[$label]: runs=$runs args='$n $t_die $t_eat $t_sleep $must' margin=t_die-(eat+sleep)=${margin}ms"
	else
		info "stress[$label]: runs=$runs args='$n $t_die $t_eat $t_sleep' margin=t_die-(eat+sleep)=${margin}ms"
	fi

	for i in $(seq 1 "$runs"); do
		if [[ "$use_must" == "yes" ]]; then
			run_program "$timeout_s" "$n" "$t_die" "$t_eat" "$t_sleep" "$must"
		else
			run_program "$timeout_s" "$n" "$t_die" "$t_eat" "$t_sleep"
		fi
		if [[ $CASE_EC -eq 124 ]]; then
			timed_out=$((timed_out + 1))
			continue
		fi
		if [[ $CASE_EC -ne 0 ]]; then
			nonzero=$((nonzero + 1))
		fi
		if (( "$(death_count)" > 0 )); then
			died=$((died + 1))
		fi
	done

	if (( timed_out > 0 )); then
		case "$expectation" in
			no_death|strict_no_death|expect_death|all_death)
				fail "stress[$label]: timeout in $timed_out/$runs runs"
				return
				;;
			*)
				warn "stress[$label]: timeout in $timed_out/$runs runs (accepted for this profile)"
				;;
		esac
	fi
	if (( nonzero > 0 )); then
		warn "stress[$label]: non-zero exit in $nonzero/$runs runs"
	fi

	case "$expectation" in
		no_death)
			if (( died > 0 )); then
				warn "stress[$label]: deaths in $died/$runs runs"
			else
				pass "stress[$label]: 0 death in $runs runs"
			fi
			;;
		allow_death)
			if (( died > 0 )); then
				warn "stress[$label]: deaths in $died/$runs runs (accepted for tight profile)"
			else
				pass "stress[$label]: 0 death in $runs runs"
			fi
			;;
		expect_death)
			if (( died > 0 )); then
				pass "stress[$label]: death observed in $died/$runs runs"
			else
				warn "stress[$label]: no death observed in tight death profile"
			fi
			;;
		strict_no_death)
			if (( died > 0 )); then
				fail "stress[$label]: deaths in $died/$runs runs"
			else
				pass "stress[$label]: 0 death in $runs runs"
			fi
			;;
		all_death)
			if (( died == runs )); then
				pass "stress[$label]: death in all $runs runs"
			else
				fail "stress[$label]: expected death in all runs, got $died/$runs"
			fi
			;;
		*)
			warn "stress[$label]: unknown expectation '$expectation'"
			;;
	esac
}

run_stress_profiles() {
	# From less constrained to more constrained.
	run_stress_profile "relaxed_must_eat" 4 8s no_death 5 1500 200 200 yes 3
	run_stress_profile "comfortable_must_eat" 6 8s no_death 5 1200 200 200 yes 3
	run_stress_profile "eat_sleep_100ms" 8 8s no_death 5 700 50 50 yes 3
	run_stress_profile "balanced_must_eat" 8 8s no_death 5 1000 200 200 yes 3
	run_stress_profile "tight_must_eat" 10 8s allow_death 5 800 200 200 yes 3
	run_stress_profile "very_tight_death" 8 4s strict_no_death 3 420 200 200 no
	run_stress_profile "margin_0_all_death" 8 4s all_death 3 400 200 200 no
}

test_many_philos_quick() {
	run_program "10s" 200 200 60 60 1
	if [[ $CASE_EC -eq 124 ]]; then
		fail "many philosophers: timed out"
		return
	fi
	if ! check_log_format 200; then
		return
	fi
	if (( "$(log_line_count)" == 0 )); then
		fail "many philosophers: no output"
		return
	fi
	pass "many philosophers quick run"
}

run_optional_helgrind() {
	if ! command -v valgrind >/dev/null 2>&1; then
		warn "helgrind requested, but valgrind is not installed"
		return
	fi
	: >"$HG_ERR"
	timeout 25s valgrind --tool=helgrind --error-exitcode=66 \
		"$BIN_PATH" 3 310 200 200 > /dev/null 2>"$HG_ERR"
	local ec=$?
	if [[ $ec -eq 124 ]]; then
		warn "helgrind timed out"
	elif [[ $ec -eq 66 ]]; then
		fail "helgrind reported race/locking issues (see $HG_ERR)"
	else
		pass "helgrind quick check"
	fi
}

run_optional_leaks() {
	if ! command -v valgrind >/dev/null 2>&1; then
		warn "leak check requested, but valgrind is not installed"
		return
	fi
	: >"$LEAK_ERR"
	timeout 25s valgrind --leak-check=full --errors-for-leak-kinds=all \
		--error-exitcode=77 "$BIN_PATH" 3 1200 100 100 1 > /dev/null 2>"$LEAK_ERR"
	local ec=$?
	if [[ $ec -eq 124 ]]; then
		warn "leak check timed out"
	elif [[ $ec -eq 77 ]]; then
		fail "valgrind leak check failed (see $LEAK_ERR)"
	else
		pass "valgrind leak check"
	fi
}

section "Build"
if [[ ! -f "$MAKEFILE_PATH" ]]; then
	fail "No Makefile found in $TARGET_DIR"
	printf "\nSummary: PASS=%d WARN=%d FAIL=%d\n" "$PASS_COUNT" "$WARN_COUNT" "$FAIL_COUNT"
	exit 1
fi

if make -C "$TARGET_DIR" re >/dev/null 2>&1; then
	pass "make re"
else
	fail "make re failed"
	printf "\nSummary: PASS=%d WARN=%d FAIL=%d\n" "$PASS_COUNT" "$WARN_COUNT" "$FAIL_COUNT"
	exit 1
fi

if [[ -x "$BIN_PATH" ]]; then
	pass "binary exists ($BIN_PATH)"
else
	fail "binary not found/executable ($BIN_PATH)"
	printf "\nSummary: PASS=%d WARN=%d FAIL=%d\n" "$PASS_COUNT" "$WARN_COUNT" "$FAIL_COUNT"
	exit 1
fi

section "Parsing Tests"
test_invalid_input "no args"
test_invalid_input "too few args" 5 800 200
test_invalid_input "too many args" 5 800 200 200 3 9
test_invalid_input "non numeric n_philo" five 800 200 200
test_invalid_input "zero n_philo" 0 800 200 200
test_invalid_input "negative time" 5 -1 200 200
test_invalid_input "zero must_eat" 5 800 200 200 0
test_invalid_input "n_philo > INT_MAX" 2147483648 800 200 200
test_invalid_input "time overflow long" 5 999999999999999999999 200 200
test_invalid_input "must_eat > INT_MAX" 5 800 200 200 2147483648

section "Runtime Tests"
test_single_philo
test_death_stop_case
test_must_eat_case
test_death_timing_single
run_stress_profiles
test_many_philos_quick

if (( RUN_HELGRIND == 1 )); then
	section "Optional Helgrind"
	run_optional_helgrind
fi

if (( RUN_LEAKS == 1 )); then
	section "Optional Leak Check"
	run_optional_leaks
fi

printf "\nSummary: PASS=%d WARN=%d FAIL=%d\n" "$PASS_COUNT" "$WARN_COUNT" "$FAIL_COUNT"
if (( FAIL_COUNT > 0 )); then
	exit 1
fi
exit 0
