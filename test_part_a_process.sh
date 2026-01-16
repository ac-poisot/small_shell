#!/bin/bash
# Part A - Process Management Tests (BONUS)
# Usage: ./test_part_a_process.sh <project_directory> <run_command>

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

echo -e "${CYAN}=== Part A: Process Management (BONUS) ===${RESET}"
echo ""

# Test 1: Foreground process execution
run_test "Foreground process executes completely" \
  "timeout 3s bash -c 'echo \"sleep 1\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' >/dev/null; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Test 2: Background process with & (if supported)
run_test "Background process: sleep 2 &" \
  "timeout 4s bash -c 'echo \"sleep 2 &\" | ${RUN_CMD} 2>&1; echo \"echo done\" | ${RUN_CMD} 2>&1; sleep 3; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qiE '(done|background|&|not supported)'" \
  "pass"

# Test 3: No zombie processes
run_test "No zombie processes created" \
  "ZOMBIE_COUNT_BEFORE=\$(ps aux | grep defunct | grep -v grep | wc -l); timeout 5s bash -c 'echo \"sleep 1\" | ${RUN_CMD} >/dev/null 2>&1; echo \"sleep 1\" | ${RUN_CMD} >/dev/null 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1'; sleep 2; ZOMBIE_COUNT_AFTER=\$(ps aux | grep defunct | grep -v grep | wc -l); [ \$ZOMBIE_COUNT_AFTER -eq \$ZOMBIE_COUNT_BEFORE ]" \
  "pass"

# Return results
echo "$TESTS_PASSED $TESTS_FAILED $DETAILS_FILE"
