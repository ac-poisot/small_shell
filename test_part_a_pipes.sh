#!/bin/bash
# Part A - Pipe Tests
# Usage: ./test_part_a_pipes.sh <project_directory> <run_command>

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

echo -e "${CYAN}=== Part A: Pipe Tests ===${RESET}"
echo ""

# Test 1: Simple pipe
run_test "Simple pipe: ls | wc -l" \
  "timeout 3s bash -c 'echo \"ls | wc -l\" | ${RUN_CMD} 2>&1' | grep -qE '[0-9]+'" \
  "pass"

# Test 2: Command with pipe and arguments
run_test "Pipe with arguments: ps aux | grep bash" \
  "timeout 3s bash -c 'echo \"ps aux | grep bash\" | ${RUN_CMD} 2>&1' | grep -qE '(bash|grep)'" \
  "pass"

# Test 3: Pipe with grep filtering
run_test "Pipe with grep: ls -la | grep test" \
  "timeout 3s bash -c 'touch test_file.txt; echo \"ls -la | grep test\" | ${RUN_CMD} 2>&1; rm -f test_file.txt' | grep -qE '(test|grep)'" \
  "pass"

# Test 4: Invalid pipe (missing command after |)
run_test "Invalid pipe: ls |" \
  "timeout 3s bash -c 'echo \"ls |\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' >/dev/null; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Test 5: Multiple pipes (or error message)
run_test "Multiple pipes: ls | grep txt | wc -l" \
  "timeout 3s bash -c 'echo \"ls | grep txt | wc -l\" | ${RUN_CMD} 2>&1' | grep -qE '([0-9]+|not supported|error)'" \
  "pass"

# Return results
echo "$TESTS_PASSED $TESTS_FAILED $DETAILS_FILE"
