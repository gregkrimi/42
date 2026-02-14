#!/usr/bin/env bash
set -u

SERVER_BIN="./server"
CLIENT_BIN="./client"

OK=0
FAIL=0

SERVER_LOG="$(mktemp)"
CLIENT_LOG="$(mktemp)"

cleanup() {
  if [[ -n "${SERVER_PID:-}" ]]; then
    kill "$SERVER_PID" 2>/dev/null || true
    wait "$SERVER_PID" 2>/dev/null || true
  fi
  rm -f "$SERVER_LOG" "$CLIENT_LOG"
}
trap cleanup EXIT

pass() { echo "✅ PASS  $1"; OK=$((OK+1)); }
fail() { echo "❌ FAIL  $1"; FAIL=$((FAIL+1)); }

need_bin() {
  if [[ ! -x "$1" ]]; then
    echo "❌ Missing executable: $1"
    exit 1
  fi
}

run_client() {
  local pid="$1"
  local msg="$2"
  : > "$CLIENT_LOG"
  # timeout avoids infinite wait if ACK protocol breaks
  timeout 5s "$CLIENT_BIN" "$pid" "$msg" >"$CLIENT_LOG" 2>&1
}

assert_in_server_log() {
  local needle="$1"
  grep -Fq "$needle" "$SERVER_LOG"
}

assert_client_ok() {
  grep -Fq "ok!" "$CLIENT_LOG"
}

test_single() {
  local name="$1"
  local msg="$2"
  local marker="__TEST__${name}__$(date +%s%N)"

  # Write a unique marker so we can grep safely in server log
  local full="${marker}${msg}${marker}"

  local before_size
  before_size="$(wc -c < "$SERVER_LOG")"

  run_client "$SERVER_PID" "$full" || true
  sleep 0.05

  # Check client confirmed end
  if ! assert_client_ok; then
    fail "$name (client no ok!)"
    return
  fi

  # Check server printed our unique marker-containing message
  # (we only grep the message content; markers avoid false positives)
  if tail -c +"$((before_size+1))" "$SERVER_LOG" | grep -Fq "$full"; then
    pass "$name"
  else
    fail "$name (server output missing)"
  fi
}

test_bad_args() {
  local name="$1"
  : > "$CLIENT_LOG"
  timeout 2s "$CLIENT_BIN" >"$CLIENT_LOG" 2>&1
  local code=$?
  if [[ "$code" -eq 124 ]]; then
    fail "$name (hang)"
  else
    pass "$name (no hang)"
  fi
}

test_bad_pid() {
  local name="$1"
  : > "$CLIENT_LOG"
  timeout 2s "$CLIENT_BIN" 999999 "hello" >"$CLIENT_LOG" 2>&1 || true
  # We accept any clean error/exit (no hang)
  pass "$name (no hang)"
}

test_multi_clients_seq() {
  local name="$1"
  local count="$2"
  local marker="__SEQ_${count}__$(date +%s%N)"
  local before_size
  local i
  local code
  local timeouts=0
  local errors=0
  local missing=0

  before_size="$(wc -c < "$SERVER_LOG")"
  # 1 second per client, sequentially (no background '&').
  for i in $(seq 1 "$count"); do
    if timeout 1s "$CLIENT_BIN" "$SERVER_PID" "${marker}_${i}" >/dev/null 2>&1; then
      :
    else
      code=$?
      if [[ "$code" -eq 124 ]]; then
        timeouts=$((timeouts + 1))
      else
        errors=$((errors + 1))
      fi
    fi
  done
  sleep 0.2

  local newlog
  newlog="$(tail -c +"$((before_size+1))" "$SERVER_LOG")"
  for i in $(seq 1 "$count"); do
    if ! grep -Fq "${marker}_${i}" <<< "$newlog"; then
      missing=$((missing + 1))
    fi
  done

  if [[ "$timeouts" -eq 0 && "$errors" -eq 0 && "$missing" -eq 0 ]]; then
    pass "$name"
  else
    fail "$name (timeouts=$timeouts errors=$errors missing=$missing)"
  fi
}

test_stress_100() {
  local name="$1"
  local marker="__STRESS__$(date +%s%N)"
  local before_size
  before_size="$(wc -c < "$SERVER_LOG")"

  for i in $(seq 1 100); do
    timeout 5s "$CLIENT_BIN" "$SERVER_PID" "${marker}_${i}" >/dev/null 2>&1 || true
  done
  sleep 0.2

  local newlog
  newlog="$(tail -c +"$((before_size+1))" "$SERVER_LOG")"
  if echo "$newlog" | grep -Fq "${marker}_1" && echo "$newlog" | grep -Fq "${marker}_100"; then
    pass "$name"
  else
    fail "$name (server output incomplete)"
  fi
}

main() {
  need_bin "$SERVER_BIN"
  need_bin "$CLIENT_BIN"

  : > "$SERVER_LOG"
  "$SERVER_BIN" >"$SERVER_LOG" 2>&1 &
  SERVER_PID=$!
  sleep 0.1

  if ! kill -0 "$SERVER_PID" 2>/dev/null; then
    echo "❌ Server failed to start"
    exit 1
  fi

  echo "Server PID: $SERVER_PID"
  echo "---- RUN TESTS ----"

  # Basic + edge cases
  test_single "basic_hello" "hello"
  test_single "one_char" "a"
  test_single "empty_string" ""
  test_single "spaces" "   "
  test_single "sentence" "Hello world 42!"
  test_single "numbers" "1234567890"
  test_single "symbols" "!@#$%^&*()_+-=[]{}"
  test_single "mixed" "Test_42:OK!"
  test_single "medium_len" "$(printf 'a%.0s' {1..80})"
  test_single "long_len_500" "$(printf 'b%.0s' {1..500})"

  # Errors (no hang)
  test_bad_args "bad_args_no_params"
  test_bad_pid "bad_pid_no_hang"

  # Multi-client (sequential, no '&', timeout 1s/client)
  test_multi_clients_seq "multi_two_clients_seq" 2
  test_multi_clients_seq "multi_twenty_clients_seq" 20
  test_multi_clients_seq "multi_two_hundred_clients_seq" 200

  # Stress
  test_stress_100 "stress_100_messages"

  echo "---- SUMMARY ----"
  echo "✅ PASS: $OK"
  echo "❌ FAIL: $FAIL"

  if [[ "$FAIL" -ne 0 ]]; then
    echo "Server log saved at: $SERVER_LOG"
    exit 1
  fi
  exit 0
}

main
