#!/usr/bin/env bash
# scripts/run-demo.sh: OrcEngine Demo Runner for Linux/macOS

set -eo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

PRESET="linux-debug"
TIMEOUT_SEC=0
FAIL_ON_ERROR_LOG=0
EXPECTED_LOG_PATTERNS=()

while [[ $# -gt 0 ]]; do
    case "$1" in
        --preset|-Preset)
            PRESET="$2"
            shift 2
            ;;
        --timeout|-TimeoutSeconds)
            TIMEOUT_SEC="$2"
            shift 2
            ;;
        --fail-on-error|-FailOnErrorLog)
            FAIL_ON_ERROR_LOG=1
            shift
            ;;
        --expect-log-pattern|-ExpectLogPattern)
            EXPECTED_LOG_PATTERNS+=("$2")
            shift 2
            ;;
        *)
            shift
            ;;
    esac
done

BUILD_DIR="$REPO_ROOT/build/$PRESET"
EXE="$BUILD_DIR/TestProject"

printf "\n\033[36m=== OrcEngine Demo Runner ===\033[0m\n"
printf "\033[90mWorking Directory: %s\033[0m\n\n" "$BUILD_DIR"

if [ ! -f "$EXE" ]; then
    printf "\033[31mExecutable 'TestProject' not found in %s\033[0m\n" "$BUILD_DIR"
    printf "\033[33mPlease build first using: ./scripts/build.sh --preset %s\033[0m\n" "$PRESET"
    exit 1
fi

if [ -z "$DOTNET_ROOT" ]; then
    if [ -d "/usr/share/dotnet" ]; then
        export DOTNET_ROOT="/usr/share/dotnet"
        export PATH="$DOTNET_ROOT:$PATH"
    elif [ -d "$HOME/.local/share/JetBrains/Toolbox/apps/rider/lib/ReSharperHost/linux-x64/dotnet" ]; then
        export DOTNET_ROOT="$HOME/.local/share/JetBrains/Toolbox/apps/rider/lib/ReSharperHost/linux-x64/dotnet"
        export PATH="$DOTNET_ROOT:$PATH"
    elif [ -d "$HOME/.local/share/JetBrains/Toolbox/apps/clion/plugins/clion-radler/DotFiles/linux-x64/dotnet" ]; then
        export DOTNET_ROOT="$HOME/.local/share/JetBrains/Toolbox/apps/clion/plugins/clion-radler/DotFiles/linux-x64/dotnet"
        export PATH="$DOTNET_ROOT:$PATH"
    fi
fi

LOG_FILE="$BUILD_DIR/logs/TestProject.log"

# Clean stale log file before launch (Logger::init creates/truncates on start)
rm -f "$LOG_FILE"

printf "\033[32mLaunching TestProject...\033[0m\n"
(
    cd "$BUILD_DIR"
    if [ "$TIMEOUT_SEC" -gt 0 ]; then
        SMOKE_SEC=$(( TIMEOUT_SEC - 2 ))
        if [ "$SMOKE_SEC" -lt 1 ]; then
            SMOKE_SEC=1
        fi
        export ORC_SMOKE_TEST_SECONDS="$SMOKE_SEC"
        printf "\033[90mRunning with %d second(s) timeout (ORC_SMOKE_TEST_SECONDS=%d)...\033[0m\n" "$TIMEOUT_SEC" "$SMOKE_SEC"
        set +e
        timeout "$TIMEOUT_SEC" ./TestProject
        STATUS=$?
        set -e
        if [ "$STATUS" -eq 124 ]; then
            printf "\033[31mProcess timed out after %d second(s) instead of shutting down gracefully via Window::close().\033[0m\n" "$TIMEOUT_SEC"
            exit 124
        elif [ "$STATUS" -ne 0 ]; then
            printf "\033[31mProcess exited with non-zero code: %d\033[0m\n" "$STATUS"
            exit "$STATUS"
        fi
    else
        ./TestProject
    fi
)

HAS_LOG_ERRORS=0
APPENDED_LOG_CONTENT=""
if [ -f "$LOG_FILE" ]; then
    APPENDED_LOG_CONTENT=$(cat "$LOG_FILE")

    printf "\n\033[36m=== TestProject Log Output ===\033[0m\n"
    echo "$APPENDED_LOG_CONTENT" | tail -n 20 | while IFS= read -r line; do
        if echo "$line" | grep -iqE '\[(error|critical)\]|fatal|crash|assert'; then
            printf "\033[31m  %s\033[0m\n" "$line"
        else
            printf "\033[90m  %s\033[0m\n" "$line"
        fi
    done

    if echo "$APPENDED_LOG_CONTENT" | grep -iqE '\[(error|critical)\]|fatal|crash|assert'; then
        HAS_LOG_ERRORS=1
    fi
fi

if [ "$FAIL_ON_ERROR_LOG" -eq 1 ] && [ "$HAS_LOG_ERRORS" -eq 1 ]; then
    printf "\n\033[31mErrors found in TestProject.log!\033[0m\n"
    exit 1
fi

MISSING_PATTERNS=0
for pattern in "${EXPECTED_LOG_PATTERNS[@]}"; do
    if ! echo "$APPENDED_LOG_CONTENT" | grep -Fq "$pattern"; then
        printf "\033[31mMissing expected log pattern: '%s'\033[0m\n" "$pattern"
        MISSING_PATTERNS=1
    else
        printf "\033[32mFound expected log pattern: '%s'\033[0m\n" "$pattern"
    fi
done

if [ "$MISSING_PATTERNS" -eq 1 ]; then
    printf "\n\033[31mRequired log patterns missing from TestProject.log!\033[0m\n"
    exit 1
fi

printf "\n\033[32mDemo run completed successfully.\033[0m\n"
exit 0
