#!/usr/bin/env bash
set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

# Detect binary (finance.exe on Windows, finance on macOS/Linux)
if [ -x "$ROOT_DIR/finance.exe" ]; then
    BIN="$ROOT_DIR/finance.exe"
elif [ -x "$ROOT_DIR/finance" ]; then
    BIN="$ROOT_DIR/finance"
else
    echo "Binary not found. Building with make..."
    (cd "$ROOT_DIR" && make) || exit 1
    if [ -x "$ROOT_DIR/finance.exe" ]; then
        BIN="$ROOT_DIR/finance.exe"
    else
        BIN="$ROOT_DIR/finance"
    fi
fi

PASS=0
FAIL=0

strip_ansi() {
    sed -e 's/\x1b\[[0-9;]*[a-zA-Z]//g' -e 's/\r//g'
}

check_expected() {
    local tc="$1"
    local out_file="$2"
    local exp_file="$3"
    local ok=1

    while IFS= read -r rule || [ -n "$rule" ]; do
        rule="${rule%$'\r'}"
        [ -z "$rule" ] && continue
        case "$rule" in
            !*)
                local pat="${rule#!}"
                if grep -Fq -- "$pat" "$out_file"; then
                    echo "  [ERR] $tc: forbidden text appeared -> $pat"
                    ok=0
                fi
                ;;
            =*)
                local rest="${rule#=}"
                local want_cnt="${rest%%:*}"
                local pat="${rest#*:}"
                local got_cnt
                got_cnt=$(grep -Fc -- "$pat" "$out_file" || true)
                if [ "$got_cnt" -ne "$want_cnt" ]; then
                    echo "  [ERR] $tc: expected $want_cnt occurrence(s) of '$pat', got $got_cnt"
                    ok=0
                fi
                ;;
            *)
                if ! grep -Fq -- "$rule" "$out_file"; then
                    echo "  [ERR] $tc: missing expected text -> $rule"
                    ok=0
                fi
                ;;
        esac
    done < "$exp_file"

    return $((1 - ok))
}

run_single() {
    local tc="$1"
    local workdir
    workdir="$(mktemp -d)"
    local out_file="$workdir/out.txt"

    # Special pre-setup for TC-40 (corrupt/truncated binary files)
    if [ "$tc" = "tc40" ]; then
        mkdir -p "$workdir/data"
        printf '\x05\x00\x00\x00\xAB' > "$workdir/data/tx.bin"
        printf '\xFF\xFF\x00' > "$workdir/data/account.bin"
    fi

    (cd "$workdir" && "$BIN" < "$SCRIPT_DIR/inputs/${tc}.txt" 2>/dev/null) | strip_ansi > "$out_file"
    local rc=${PIPESTATUS[0]}

    local ok=1
    if [ "$rc" -ne 0 ]; then
        echo "  [ERR] $tc: non-zero exit code ($rc)"
        ok=0
    fi
    if ! check_expected "$tc" "$out_file" "$SCRIPT_DIR/expected/${tc}.txt"; then
        ok=0
    fi

    # Extra assertion for TC-05: plain-text password must NOT appear in data/account.bin
    if [ "$tc" = "tc05" ]; then
        if [ ! -f "$workdir/data/account.bin" ]; then
            echo "  [ERR] $tc: data/account.bin was not created"
            ok=0
        elif grep -Fq -- "abc123" "$workdir/data/account.bin"; then
            echo "  [ERR] $tc: plain-text password found in data/account.bin"
            ok=0
        fi
    fi

    # Extra assertion for TC-39: data/ directory & wallet.bin created from scratch
    if [ "$tc" = "tc39" ]; then
        if [ ! -f "$workdir/data/wallet.bin" ]; then
            echo "  [ERR] $tc: data/wallet.bin was not created when data/ was missing"
            ok=0
        fi
    fi

    rm -rf "$workdir"

    if [ "$ok" -eq 1 ]; then
        echo "[PASS] $tc"
        PASS=$((PASS + 1))
    else
        echo "[FAIL] $tc"
        FAIL=$((FAIL + 1))
    fi
}

run_two_phase() {
    local tc="$1"
    local workdir
    workdir="$(mktemp -d)"
    local out1="$workdir/out1.txt"
    local out2="$workdir/out2.txt"

    (cd "$workdir" && "$BIN" < "$SCRIPT_DIR/inputs/${tc}_1.txt" 2>/dev/null) | strip_ansi > "$out1"
    local rc1=${PIPESTATUS[0]}
    (cd "$workdir" && "$BIN" < "$SCRIPT_DIR/inputs/${tc}_2.txt" 2>/dev/null) | strip_ansi > "$out2"
    local rc2=${PIPESTATUS[0]}

    local ok=1
    if [ "$rc1" -ne 0 ] || [ "$rc2" -ne 0 ]; then
        echo "  [ERR] $tc: non-zero exit code (rc1=$rc1, rc2=$rc2)"
        ok=0
    fi
    if ! check_expected "${tc}_1" "$out1" "$SCRIPT_DIR/expected/${tc}_1.txt"; then
        ok=0
    fi
    if ! check_expected "${tc}_2" "$out2" "$SCRIPT_DIR/expected/${tc}_2.txt"; then
        ok=0
    fi

    rm -rf "$workdir"

    if [ "$ok" -eq 1 ]; then
        echo "[PASS] $tc"
        PASS=$((PASS + 1))
    else
        echo "[FAIL] $tc"
        FAIL=$((FAIL + 1))
    fi
}

echo "Running 46 end-to-end test cases against: $BIN"
echo "------------------------------------------------------------"

for i in $(seq -w 1 46); do
    tc="tc${i}"
    if [ "$tc" = "tc21" ] || [ "$tc" = "tc38" ] || [ "$tc" = "tc45" ]; then
        run_two_phase "$tc"
    else
        run_single "$tc"
    fi
done

echo "------------------------------------------------------------"
echo "Summary: $PASS passed, $FAIL failed (Total: $((PASS + FAIL)))"
[ "$FAIL" -eq 0 ]
