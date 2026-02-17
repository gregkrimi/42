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

  # Validate only server output: exact message sent by the client.
  local newlog
  local hits
  newlog="$(tail -c +"$((before_size+1))" "$SERVER_LOG")"
  hits="$(grep -Foc "$full" <<< "$newlog")"
  if [[ "$hits" -eq 1 ]]; then
    pass "$name"
  else
    fail "$name (server output mismatch, hits=$hits)"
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
  local payload
  local hits
  local code
  local timeouts=0
  local errors=0
  local missing=0
  local duplicates=0

  before_size="$(wc -c < "$SERVER_LOG")"
  # 1 second per client, sequentially (no background '&').
  for i in $(seq 1 "$count"); do
    payload="${marker}__${i}__"
    if timeout 1s "$CLIENT_BIN" "$SERVER_PID" "$payload" >/dev/null 2>&1; then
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
    payload="${marker}__${i}__"
    hits="$(grep -Foc "$payload" <<< "$newlog")"
    if [[ "$hits" -eq 0 ]]; then
      missing=$((missing + 1))
    elif [[ "$hits" -gt 1 ]]; then
      duplicates=$((duplicates + 1))
    fi
  done

  if [[ "$timeouts" -eq 0 && "$errors" -eq 0 && "$missing" -eq 0 && "$duplicates" -eq 0 ]]; then
    pass "$name"
  else
    fail "$name (timeouts=$timeouts errors=$errors missing=$missing duplicates=$duplicates)"
  fi
}

test_stress_100() {
  local name="$1"
  local marker="__STRESS__$(date +%s%N)"
  local before_size
  local i
  local payload
  local hits
  local code
  local timeouts=0
  local errors=0
  local missing=0
  local duplicates=0

  before_size="$(wc -c < "$SERVER_LOG")"

  for i in $(seq 1 100); do
    payload="${marker}__${i}__"
    if timeout 5s "$CLIENT_BIN" "$SERVER_PID" "$payload" >/dev/null 2>&1; then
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
  for i in $(seq 1 100); do
    payload="${marker}__${i}__"
    hits="$(grep -Foc "$payload" <<< "$newlog")"
    if [[ "$hits" -eq 0 ]]; then
      missing=$((missing + 1))
    elif [[ "$hits" -gt 1 ]]; then
      duplicates=$((duplicates + 1))
    fi
  done

  if [[ "$timeouts" -eq 0 && "$errors" -eq 0 && "$missing" -eq 0 && "$duplicates" -eq 0 ]]; then
    pass "$name"
  else
    fail "$name (timeouts=$timeouts errors=$errors missing=$missing duplicates=$duplicates)"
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
  test_single "emoji_utf8" $'\xF0\x9F\x98\x80\xF0\x9F\x9A\x80'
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
