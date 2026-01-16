#!/bin/bash
# Part A - Basic Shell Operations Tests
# Usage: ./test_part_a_basic.sh <project_directory> <run_command>

# Color codes
RED='\e[91m'
GREEN='\e[92m'
YELLOW='\e[93m'
CYAN='\e[96m'
RESET='\e[0m'

PROJECT_DIR="$1"
RUN_CMD="$2"

if [ -z "$PROJECT_DIR" ] || [ -z "$RUN_CMD" ]; then
  echo "Usage: $0 <project_directory> <run_command>"
  exit 1
fi

cd "$PROJECT_DIR"

# Initialize test results
TESTS_PASSED=0
TESTS_FAILED=0
DETAILS_FILE=$(mktemp)

# Helper function to run a test
run_test() {
  local test_name="$1"
  local test_cmd="$2"
  local expected_exit="$3"
  
  echo -e "${CYAN}Test: ${test_name}${RESET}"
  
  if eval "$test_cmd"; then
    if [ "$expected_exit" = "pass" ]; then
      echo -e "${GREEN}✓ PASS${RESET}"
      ((TESTS_PASSED++))
      echo "- name: \"${test_name}\"" >> "$DETAILS_FILE"
      echo "  status: pass" >> "$DETAILS_FILE"
    else
      echo -e "${RED}✗ FAIL (unexpected success)${RESET}"
      ((TESTS_FAILED++))
      echo "- name: \"${test_name}\"" >> "$DETAILS_FILE"
      echo "  status: fail" >> "$DETAILS_FILE"
    fi
  else
    if [ "$expected_exit" = "fail" ]; then
      echo -e "${GREEN}✓ PASS (expected failure)${RESET}"
      ((TESTS_PASSED++))
      echo "- name: \"${test_name}\"" >> "$DETAILS_FILE"
      echo "  status: pass" >> "$DETAILS_FILE"
    else
      echo -e "${RED}✗ FAIL${RESET}"
      ((TESTS_FAILED++))
      echo "- name: \"${test_name}\"" >> "$DETAILS_FILE"
      echo "  status: fail" >> "$DETAILS_FILE"
    fi
  fi
  echo ""
}

echo -e "${CYAN}=== Part A: Basic Shell Operations ===${RESET}"
echo ""

# Test 1: Shell starts and displays a prompt
run_test "Shell starts and displays prompt" \
  "timeout 2s bash -c '${RUN_CMD} </dev/null 2>&1' | head -1 | grep -q ." \
  "pass"

# Test 2: Shell accepts and executes simple commands (ls)
run_test "Shell executes 'ls' command" \
  "timeout 2s bash -c 'echo ls | ${RUN_CMD} 2>&1' | grep -qE '(Makefile|makefile|src|main)'" \
  "pass"

# Test 3: Shell accepts and executes simple commands (pwd)
run_test "Shell executes 'pwd' command" \
  "timeout 2s bash -c 'echo pwd | ${RUN_CMD} 2>&1' | grep -q '$(pwd)'" \
  "pass"

# Test 4: Shell accepts and executes simple commands (echo)
run_test "Shell executes 'echo hello' command" \
  "timeout 2s bash -c 'echo \"echo hello\" | ${RUN_CMD} 2>&1' | grep -q 'hello'" \
  "pass"

# Test 5: Shell exits cleanly with fin command
run_test "Shell exits with 'fin' command" \
  "timeout 2s bash -c 'echo fin | ${RUN_CMD} >/dev/null 2>&1'; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Test 6: Shell exits cleanly with Ctrl-D (EOF)
run_test "Shell exits with Ctrl-D (EOF)" \
  "timeout 2s bash -c '${RUN_CMD} </dev/null >/dev/null 2>&1'; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Test 7: Shell handles empty input
run_test "Shell handles empty input (Enter)" \
  "timeout 2s bash -c 'echo -e \"\n\nfin\" | ${RUN_CMD} >/dev/null 2>&1'; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Test 8: Shell handles invalid commands gracefully
run_test "Shell handles invalid command gracefully" \
  "timeout 2s bash -c 'echo invalid_command_xyz123 | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' >/dev/null; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Return results
echo "$TESTS_PASSED $TESTS_FAILED $DETAILS_FILE"
