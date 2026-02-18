#!/usr/bin/env python3
import argparse
import itertools
import math
import os
import random
import re
import shutil
import subprocess
import sys
import time

DEFAULT_MIN_N = 1
DEFAULT_MAX_N = 5
DEFAULT_TIMEOUT = 3.0
DEFAULT_PERF_SAMPLES = 5
DEFAULT_PERF_RANGE = 100000
DEFAULT_SCALE_SAMPLES = 3
DEFAULT_LEAK_TIMEOUT = 20.0

INT_MIN = -2147483648
INT_MAX = 2147483647

COLOR_RESET = "\033[0m"
COLOR_GREEN = "\033[32m"
COLOR_RED = "\033[31m"
COLOR_YELLOW = "\033[33m"


def colorize(text, color, enable):
    if not enable:
        return text
    return f"{color}{text}{COLOR_RESET}"


def status_text(ok, color, good="OK", bad="FAIL"):
    return colorize(good if ok else bad, COLOR_GREEN if ok else COLOR_RED, color)


def run_cmd(cmd, input_text=None, timeout=DEFAULT_TIMEOUT):
    try:
        res = subprocess.run(
            cmd,
            input=input_text,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            timeout=timeout,
        )
        return res, None
    except subprocess.TimeoutExpired:
        return None, "TIMEOUT"


def ensure_binary(path, build):
    if os.path.exists(path):
        return True
    if not build:
        print(f"Missing {path}. Run `make` or use --build.", file=sys.stderr)
        return False
    print("Building with `make`...")
    res, err = run_cmd(["make"], timeout=60.0)
    if err:
        print("Build timed out.", file=sys.stderr)
        return False
    if res.returncode != 0:
        print("Build failed.", file=sys.stderr)
        return False
    return os.path.exists(path)


def ops_count(output):
    return sum(1 for line in output.splitlines() if line.strip())


def check_valid_case(args, checker_path, timeout):
    ps, err = run_cmd(["./push_swap"] + args, timeout=timeout)
    if err:
        return False, f"push_swap {err}", None
    if "Error" in ps.stderr:
        return False, f"push_swap_error: {ps.stderr.strip()}", ps
    chk, err = run_cmd([checker_path] + args, input_text=ps.stdout, timeout=timeout)
    if err:
        return False, f"checker {err}", ps
    out = chk.stdout.strip()
    if out != "OK":
        detail = out if out else "EMPTY"
        if chk.stderr.strip():
            detail = f"{detail} err={chk.stderr.strip()}"
        return False, f"checker_out={detail}", ps
    return True, "OK", ps


def check_invalid_case(args, timeout):
    ps, err = run_cmd(["./push_swap"] + args, timeout=timeout)
    if err:
        return False, f"push_swap {err}"
    combined = (ps.stderr + ps.stdout).strip()
    if "Error" in combined:
        return True, "Error"
    return False, f"expected Error, got: {combined or 'EMPTY'}"


def check_invalid_case_strict(args, timeout):
    ps, err = run_cmd(["./push_swap"] + args, timeout=timeout)
    if err:
        return False, f"push_swap {err}"
    if ps.stdout != "":
        return False, f"unexpected stdout: {ps.stdout.strip() or 'NONEMPTY'}"
    if ps.stderr != "Error\n":
        return False, f"stderr: {ps.stderr.strip() or 'EMPTY'}"
    return True, "Error"


def check_no_params(timeout):
    ps, err = run_cmd(["./push_swap"], timeout=timeout)
    if err:
        return False, f"push_swap {err}"
    if ps.stdout != "" or ps.stderr != "":
        return False, "expected no output"
    return True, "OK"


def parse_valgrind(stderr):
    stats = {}
    if "All heap blocks were freed -- no leaks are possible" in stderr:
        stats["definitely"] = 0
        stats["indirectly"] = 0
        stats["possibly"] = 0
        stats["still reachable"] = 0
        m = re.search(r"ERROR SUMMARY:\s+([\d,]+)\s+errors", stderr)
        stats["errors"] = int(m.group(1).replace(",", "")) if m else None
        return stats
    kinds = [
        "definitely lost",
        "indirectly lost",
        "possibly lost",
        "still reachable",
        "suppressed",
    ]
    found_any = False
    for kind in kinds:
        m = re.search(
            rf"{re.escape(kind)}:\s+([\d,]+)\s+bytes in\s+([\d,]+)\s+blocks",
            stderr,
        )
        if m:
            found_any = True
            key = kind.replace(" lost", "")
            stats[key] = int(m.group(1).replace(",", ""))
    if not found_any:
        return None
    m = re.search(r"ERROR SUMMARY:\s+([\d,]+)\s+errors", stderr)
    stats["errors"] = int(m.group(1).replace(",", "")) if m else None
    for key in ["definitely", "indirectly", "possibly", "still reachable"]:
        stats.setdefault(key, 0)
    return stats


def run_valgrind(args, timeout):
    cmd = [
        "valgrind",
        "--leak-check=full",
        "--show-leak-kinds=all",
        "--error-exitcode=42",
        "./push_swap",
    ] + args
    res, err = run_cmd(cmd, timeout=timeout)
    if err:
        return False, f"valgrind {err}"
    stats = parse_valgrind(res.stderr)
    if not stats:
        return False, "valgrind output parse error"
    leak_kinds = ["definitely", "indirectly", "possibly", "still reachable"]
    leaks_ok = all(stats[k] == 0 for k in leak_kinds)
    errors_ok = stats["errors"] in (0, None)
    if leaks_ok and errors_ok:
        return True, "no leaks"
    detail = (
        f"def={stats['definitely']} ind={stats['indirectly']} "
        f"pos={stats['possibly']} reach={stats['still reachable']} "
        f"errors={stats['errors']}"
    )
    return False, detail


def format_args(args):
    return " ".join(args)


def run_valid_permutations(
    min_n, max_n, checker_path, timeout, verbose, stop_on_fail, color
):
    ok_count = 0
    fail_count = 0
    total_count = 0
    for n in range(min_n, max_n + 1):
        values = list(range(n))
        total = math.factorial(n)
        total_count += total
        print(f"== VALID permutations n={n} total={total} ==")
        for idx, perm in enumerate(itertools.permutations(values, n), start=1):
            args = [str(v) for v in perm]
            ok, detail, ps = check_valid_case(args, checker_path, timeout)
            ops = ops_count(ps.stdout) if ps else 0
            if verbose:
                status = "OK" if ok else "KO"
                status = colorize(status, COLOR_GREEN if ok else COLOR_RED, color)
                print(
                    f"[VALID] n={n} {idx}/{total} args=\"{format_args(args)}\" "
                    f"-> {status} ops={ops} ({detail})"
                )
            if ok:
                ok_count += 1
            else:
                fail_count += 1
                if stop_on_fail:
                    return ok_count, fail_count, total_count
    return ok_count, fail_count, total_count


def run_valid_edge_cases(checker_path, timeout, verbose, color):
    cases = [
        ("sorted_small", ["1", "2", "3"]),
        ("reverse_small", ["3", "2", "1"]),
        ("negatives", ["-3", "0", "-1", "2"]),
        ("int_limits", [str(INT_MIN), "0", str(INT_MAX)]),
        ("single_arg_split", ["1 2 3 -4 5"]),
    ]
    ok_count = 0
    fail_count = 0
    print("== VALID edge cases ==")
    for name, args in cases:
        ok, detail, ps = check_valid_case(args, checker_path, timeout)
        ops = ops_count(ps.stdout) if ps else 0
        status = "OK" if ok else "KO"
        status = colorize(status, COLOR_GREEN if ok else COLOR_RED, color)
        if verbose:
            print(
                f"[EDGE] {name} args=\"{format_args(args)}\" "
                f"-> {status} ops={ops} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count, len(cases)


def run_invalid_cases(timeout, verbose, color):
    cases = [
        ("duplicate", ["1", "2", "2"]),
        ("alpha", ["1", "a", "2"]),
        ("sign_only_plus", ["+"]),
        ("sign_only_minus", ["-"]),
        ("overflow_pos", [str(INT_MAX + 1)]),
        ("overflow_neg", [str(INT_MIN - 1)]),
        ("empty_string", [""]),
    ]
    ok_count = 0
    fail_count = 0
    print("== INVALID input cases ==")
    for name, args in cases:
        ok, detail = check_invalid_case(args, timeout)
        status = "PASS" if ok else "FAIL"
        status = colorize(status, COLOR_GREEN if ok else COLOR_RED, color)
        if verbose:
            print(
                f"[INVALID] {name} args=\"{format_args(args)}\" "
                f"-> {status} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count, len(cases)


def check_ops_constraints(args, checker_path, timeout, min_ops=None, max_ops=None, allowed_ops=None):
    ok, detail, ps = check_valid_case(args, checker_path, timeout)
    ops = ops_count(ps.stdout) if ps else 0
    if not ok:
        return False, detail, ops
    if allowed_ops is not None and ops not in allowed_ops:
        return False, f"ops={ops} not in {sorted(allowed_ops)}", ops
    if min_ops is not None and ops < min_ops:
        return False, f"ops={ops} < {min_ops}", ops
    if max_ops is not None and ops > max_ops:
        return False, f"ops={ops} > {max_ops}", ops
    return True, "OK", ops


def random_unique_args(rng, n, lo=-50, hi=50, sorted_vals=False):
    pool = list(range(lo, hi + 1))
    vals = rng.sample(pool, n)
    if sorted_vals:
        vals.sort()
    return [str(v) for v in vals]


def run_scale_readme_checks(verbose, color):
    print("== SCALE README compliance ==")
    ok_count = 0
    fail_count = 0
    path = "README.md"
    if not os.path.exists(path):
        if verbose:
            status = status_text(False, color)
            print(f"[README] file exists -> {status} (missing README.md)")
        return 0, 1
    with open(path, "r", encoding="utf-8") as f:
        lines = f.readlines()
    first = lines[0].rstrip("\n") if lines else ""
    first_ok = (
        first.startswith("*This project has been created as part of the 42 curriculum by <")
        and first.endswith(">.*")
    )
    sections = {"Description": False, "Instructions": False, "Resources": False}
    for line in lines:
        line_stripped = line.strip()
        for key in sections:
            if line_stripped.lower().startswith(f"## {key.lower()}"):
                sections[key] = True
    text = "".join(lines).lower()
    ai_ok = any(
        re.search(pattern, text)
        for pattern in [r"\bai\b", r"\bia\b", r"chatgpt", r"gemini"]
    )

    checks = [
        ("first line format", first_ok, first),
        ("section Description", sections["Description"], "missing"),
        ("section Instructions", sections["Instructions"], "missing"),
        ("section Resources", sections["Resources"], "missing"),
        ("AI usage mention", ai_ok, "missing"),
    ]
    for name, ok, detail in checks:
        if verbose:
            status = status_text(ok, color, good="PASS", bad="FAIL")
            extra = "" if ok else f" ({detail})"
            print(f"[README] {name} -> {status}{extra}")
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count


def run_scale_error_tests(timeout, verbose, color):
    print("== SCALE error management ==")
    cases = [
        ("non_numeric", ["1", "a", "2"]),
        ("duplicate", ["1", "2", "2"]),
        ("overflow_pos", [str(INT_MAX + 1)]),
    ]
    ok_count = 0
    fail_count = 0
    for name, args in cases:
        ok, detail = check_invalid_case_strict(args, timeout)
        if verbose:
            status = status_text(ok, color, good="PASS", bad="FAIL")
            print(
                f"[ERROR] {name} args=\"{format_args(args)}\" -> {status} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    ok, detail = check_no_params(timeout)
    if verbose:
        status = status_text(ok, color, good="PASS", bad="FAIL")
        print(f"[ERROR] no_params -> {status} ({detail})")
    if ok:
        ok_count += 1
    else:
        fail_count += 1
    return ok_count, fail_count


def run_scale_identity_tests(checker_path, timeout, verbose, color, rng, samples):
    print("== SCALE identity tests (sorted input) ==")
    fixed_cases = [
        ("single", ["42"]),
        ("two_sorted", ["2", "3"]),
        ("four_sorted", ["0", "1", "2", "3"]),
        ("ten_sorted", [str(i) for i in range(10)]),
    ]
    ok_count = 0
    fail_count = 0
    for name, args in fixed_cases:
        ok, detail, ops = check_ops_constraints(
            args, checker_path, timeout, max_ops=0
        )
        if verbose:
            status = status_text(ok, color)
            print(
                f"[IDENTITY] {name} args=\"{format_args(args)}\" -> {status} ops={ops} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    for i in range(samples):
        n = rng.randint(1, 9)
        args = random_unique_args(rng, n, lo=-50, hi=50, sorted_vals=True)
        ok, detail, ops = check_ops_constraints(
            args, checker_path, timeout, max_ops=0
        )
        if verbose:
            status = status_text(ok, color)
            print(
                f"[IDENTITY] random_sorted {i + 1}/{samples} args=\"{format_args(args)}\" "
                f"-> {status} ops={ops} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count


def run_scale_simple_tests(checker_path, timeout, verbose, color, rng, samples):
    print("== SCALE simple version ==")
    ok_count = 0
    fail_count = 0
    args = ["2", "1", "0"]
    ok, detail, ops = check_ops_constraints(
        args, checker_path, timeout, allowed_ops={2, 3}
    )
    if verbose:
        status = status_text(ok, color)
        print(
            f"[SIMPLE] fixed args=\"{format_args(args)}\" -> {status} ops={ops} ({detail})"
        )
    if ok:
        ok_count += 1
    else:
        fail_count += 1
    for i in range(samples):
        n = rng.randint(1, 3)
        args = random_unique_args(rng, n, lo=-10, hi=10, sorted_vals=False)
        ok, detail, ops = check_ops_constraints(
            args, checker_path, timeout, min_ops=0, max_ops=3
        )
        if verbose:
            status = status_text(ok, color)
            print(
                f"[SIMPLE] random {i + 1}/{samples} args=\"{format_args(args)}\" "
                f"-> {status} ops={ops} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count


def run_scale_simple_tests2(checker_path, timeout, verbose, color, rng, samples):
    print("== SCALE another simple version ==")
    ok_count = 0
    fail_count = 0
    args = ["1", "5", "2", "4", "3"]
    ok, detail, ops = check_ops_constraints(
        args, checker_path, timeout, min_ops=0, max_ops=12
    )
    if verbose:
        status = status_text(ok, color)
        print(
            f"[SIMPLE2] fixed args=\"{format_args(args)}\" -> {status} ops={ops} ({detail})"
        )
    if ok:
        ok_count += 1
    else:
        fail_count += 1
    for i in range(samples):
        args = random_unique_args(rng, 5, lo=-50, hi=50, sorted_vals=False)
        ok, detail, ops = check_ops_constraints(
            args, checker_path, timeout, min_ops=0, max_ops=12
        )
        if verbose:
            status = status_text(ok, color)
            print(
                f"[SIMPLE2] random {i + 1}/{samples} args=\"{format_args(args)}\" "
                f"-> {status} ops={ops} ({detail})"
            )
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count


def score_ops_scale(n, ops):
    if n == 100:
        if ops < 700:
            return 5
        if ops < 900:
            return 4
        if ops < 1100:
            return 3
        if ops < 1300:
            return 2
        if ops < 1500:
            return 1
        return 0
    if n == 500:
        if ops < 5500:
            return 5
        if ops < 7000:
            return 4
        if ops < 8500:
            return 3
        if ops < 10000:
            return 2
        if ops < 11500:
            return 1
        return 0
    return 0


def run_scale_perf_tests(n, samples, value_range, checker_path, timeout, verbose, color, seed):
    ok_count = 0
    fail_count = 0
    best = None
    worst = None
    avg = 0.0
    print(f"== SCALE performance n={n} ==")
    for i in range(samples):
        case_seed = None if seed is None else seed + (n * 1000) + i
        ok, detail, ops, _ = run_perf_case(
            n, value_range, checker_path, timeout, case_seed
        )
        score = score_ops_scale(n, ops)
        passed = ok and score > 0
        status = status_text(passed, color)
        score_txt = colorize(
            f"score={score}", COLOR_GREEN if score > 0 else COLOR_RED, color
        )
        if verbose:
            print(
                f"[SCALE PERF] sample={i + 1}/{samples} ops={ops} {score_txt} "
                f"{status} ({detail})"
            )
        if passed:
            ok_count += 1
        else:
            fail_count += 1
        avg += ops
        best = ops if best is None else min(best, ops)
        worst = ops if worst is None else max(worst, ops)
    avg = avg / samples if samples else 0
    print(f"n={n} summary: best={best} avg={avg:.1f} worst={worst}")
    return ok_count, fail_count


def run_scale_tests(
    checker_path, timeout, verbose, color, samples, seed, value_range
):
    rng = random.Random(seed)
    total_ok = 0
    total_fail = 0

    ok, fail = run_scale_readme_checks(verbose, color)
    total_ok += ok
    total_fail += fail

    ok, fail = run_scale_error_tests(timeout, verbose, color)
    total_ok += ok
    total_fail += fail

    ok, fail = run_scale_identity_tests(
        checker_path, timeout, verbose, color, rng, samples
    )
    total_ok += ok
    total_fail += fail

    ok, fail = run_scale_simple_tests(
        checker_path, timeout, verbose, color, rng, samples
    )
    total_ok += ok
    total_fail += fail

    ok, fail = run_scale_simple_tests2(
        checker_path, timeout, verbose, color, rng, samples
    )
    total_ok += ok
    total_fail += fail

    ok, fail = run_scale_perf_tests(
        100, samples, value_range, checker_path, timeout, verbose, color, seed
    )
    total_ok += ok
    total_fail += fail

    ok, fail = run_scale_perf_tests(
        500, samples, value_range, checker_path, timeout, verbose, color, seed
    )
    total_ok += ok
    total_fail += fail

    return total_ok, total_fail


def run_leak_tests(timeout, verbose, color, seed):
    print("== MEMORY leaks ==")
    if shutil.which("valgrind") is None:
        if verbose:
            warn = colorize("SKIP", COLOR_YELLOW, color)
            print(f"[LEAK] valgrind not found -> {warn}")
        return 0, 0, True
    rng = random.Random(seed)
    cases = [
        ("sorted_small", ["1", "2", "3"]),
        ("reverse_small", ["3", "2", "1"]),
        ("mixed_small", ["2", "0", "3", "1"]),
        ("negatives", ["-3", "0", "-1", "2"]),
        ("duplicate", ["1", "2", "2"]),
        ("non_numeric", ["1", "a"]),
        ("overflow", [str(INT_MAX + 1)]),
        ("no_params", []),
        ("random_20", random_unique_args(rng, 20, lo=-1000, hi=1000)),
    ]
    ok_count = 0
    fail_count = 0
    for name, args in cases:
        ok, detail = run_valgrind(args, timeout)
        if verbose:
            status = status_text(ok, color, good="PASS", bad="FAIL")
            arg_txt = format_args(args) if args else "(no args)"
            print(f"[LEAK] {name} args=\"{arg_txt}\" -> {status} ({detail})")
        if ok:
            ok_count += 1
        else:
            fail_count += 1
    return ok_count, fail_count, False


def classify_ops(n, ops):
    if n == 100:
        if ops < 700:
            return "excellent"
        if ops < 1500:
            return "good"
        if ops < 2000:
            return "pass"
        return "fail"
    if n == 500:
        if ops < 5500:
            return "excellent"
        if ops < 8000:
            return "good"
        if ops < 12000:
            return "pass"
        return "fail"
    return "n/a"


def run_perf_case(n, value_range, checker_path, timeout, seed):
    rng = random.Random(seed)
    # Ensure unique values
    pool = list(range(-value_range, value_range + 1))
    args = [str(v) for v in rng.sample(pool, n)]
    ok, detail, ps = check_valid_case(args, checker_path, timeout)
    ops = ops_count(ps.stdout) if ps else 0
    return ok, detail, ops, args


def run_performance_benchmark(
    samples, value_range, checker_path, timeout, verbose, seed, color
):
    print("== PERFORMANCE benchmark ==")
    total_fail = 0
    for n in (100, 500):
        best = None
        worst = None
        avg = 0.0
        pass_count = 0
        print(f"-- n={n} samples={samples} range=[-{value_range},{value_range}] --")
        for i in range(samples):
            case_seed = None if seed is None else seed + (n * 1000) + i
            ok, detail, ops, _ = run_perf_case(
                n, value_range, checker_path, timeout, case_seed
            )
            label = classify_ops(n, ops)
            status = "OK" if ok else "KO"
            status = colorize(status, COLOR_GREEN if ok else COLOR_RED, color)
            label_color = COLOR_GREEN if label in ("pass", "good", "excellent") else COLOR_RED
            label = colorize(label, label_color, color)
            if verbose:
                print(
                    f"[PERF] n={n} sample={i + 1}/{samples} ops={ops} "
                    f"class={label} {status} ({detail})"
                )
            if not ok:
                total_fail += 1
            if label in ("pass", "good", "excellent"):
                pass_count += 1
            avg += ops
            best = ops if best is None else min(best, ops)
            worst = ops if worst is None else max(worst, ops)
        avg = avg / samples if samples else 0
        print(
            f"n={n} summary: best={best} avg={avg:.1f} worst={worst} "
            f"pass-rate={pass_count}/{samples}"
        )
    return total_fail


def main():
    parser = argparse.ArgumentParser(
        description="Exhaustive push_swap tester with explicit test reporting."
    )
    parser.add_argument("--min-n", type=int, default=DEFAULT_MIN_N)
    parser.add_argument("--max-n", type=int, default=DEFAULT_MAX_N)
    parser.add_argument("--timeout", type=float, default=DEFAULT_TIMEOUT)
    parser.add_argument("--checker", default="./checker_linux")
    parser.add_argument("--build", action="store_true")
    parser.add_argument("--quiet", action="store_true")
    parser.add_argument("--stop-on-fail", action="store_true")
    parser.add_argument("--no-invalid", action="store_true")
    parser.add_argument("--no-edge", action="store_true")
    parser.add_argument("--no-scale", action="store_true")
    parser.add_argument("--scale-samples", type=int, default=DEFAULT_SCALE_SAMPLES)
    parser.add_argument("--no-leaks", action="store_true")
    parser.add_argument("--leak-timeout", type=float, default=DEFAULT_LEAK_TIMEOUT)
    perf_group = parser.add_mutually_exclusive_group()
    perf_group.add_argument(
        "--perf",
        action="store_true",
        help="Run performance benchmark (default).",
    )
    perf_group.add_argument(
        "--no-perf",
        action="store_true",
        help="Skip performance benchmark.",
    )
    parser.add_argument("--perf-samples", type=int, default=DEFAULT_PERF_SAMPLES)
    parser.add_argument("--perf-range", type=int, default=DEFAULT_PERF_RANGE)
    parser.add_argument("--seed", type=int, default=None)
    parser.add_argument(
        "--no-color", action="store_true", help="Disable colored output."
    )
    args = parser.parse_args()

    verbose = not args.quiet
    color = not args.no_color and sys.stdout.isatty()

    if not ensure_binary("./push_swap", args.build):
        return 1
    if not os.path.exists(args.checker):
        print(f"Missing checker: {args.checker}", file=sys.stderr)
        return 1

    started = time.time()

    v_ok, v_fail, v_total = run_valid_permutations(
        args.min_n,
        args.max_n,
        args.checker,
        args.timeout,
        verbose,
        args.stop_on_fail,
        color,
    )

    e_ok = e_fail = e_total = 0
    if not args.no_edge:
        e_ok, e_fail, e_total = run_valid_edge_cases(
            args.checker, args.timeout, verbose, color
        )

    i_ok = i_fail = i_total = 0
    if not args.no_invalid:
        i_ok, i_fail, i_total = run_invalid_cases(args.timeout, verbose, color)

    s_ok = s_fail = 0
    if not args.no_scale:
        s_ok, s_fail = run_scale_tests(
            args.checker,
            args.timeout,
            verbose,
            color,
            args.scale_samples,
            args.seed,
            args.perf_range,
        )

    l_ok = l_fail = 0
    leak_skipped = False
    if not args.no_leaks:
        l_ok, l_fail, leak_skipped = run_leak_tests(
            args.leak_timeout, verbose, color, args.seed
        )

    perf_fail = 0
    run_perf = not args.no_perf
    if run_perf:
        perf_fail = run_performance_benchmark(
            args.perf_samples,
            args.perf_range,
            args.checker,
            args.timeout,
            verbose,
            args.seed,
            color,
        )

    elapsed = time.time() - started

    print("== SUMMARY ==")
    ok_txt = colorize("OK", COLOR_GREEN, color)
    fail_txt = colorize("FAIL", COLOR_RED, color)
    print(f"valid permutations: {v_ok}/{v_total} {ok_txt}, {v_fail} {fail_txt}")
    if not args.no_edge:
        print(f"valid edge cases: {e_ok}/{e_total} {ok_txt}, {e_fail} {fail_txt}")
    if not args.no_invalid:
        pass_txt = colorize("PASS", COLOR_GREEN, color)
        print(f"invalid inputs: {i_ok}/{i_total} {pass_txt}, {i_fail} {fail_txt}")
    if not args.no_scale:
        total_scale = s_ok + s_fail
        print(f"scale tests: {s_ok}/{total_scale} {ok_txt}, {s_fail} {fail_txt}")
    if not args.no_leaks:
        if leak_skipped:
            warn = colorize("SKIPPED", COLOR_YELLOW, color)
            print(f"memory leaks: {warn} (valgrind not found)")
        else:
            total_leaks = l_ok + l_fail
            print(f"memory leaks: {l_ok}/{total_leaks} {ok_txt}, {l_fail} {fail_txt}")
    if run_perf:
        print(f"performance: {perf_fail} checker failures")
    print(f"elapsed: {elapsed:.2f}s")

    return 0 if (v_fail + e_fail + i_fail + s_fail + l_fail + perf_fail) == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
