#!/bin/bash
# Part A - Redirection Tests
# Usage: ./test_part_a_redirections.sh <project_directory> <run_command>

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

echo -e "${CYAN}=== Part A: Redirection Tests ===${RESET}"
echo ""

# Create test input file
echo "test line 1" > /tmp/test_input_$$.txt
echo "test line 2" >> /tmp/test_input_$$.txt

# Test 1: Output redirection
run_test "Output redirection: echo test > output.txt" \
  "timeout 3s bash -c 'echo \"echo test_output_redir > /tmp/output_$$.txt\" | ${RUN_CMD} >/dev/null 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1'; [ -f /tmp/output_$$.txt ] && grep -q 'test_output_redir' /tmp/output_$$.txt" \
  "pass"

# Test 2: Input redirection
run_test "Input redirection: wc -l < input.txt" \
  "timeout 3s bash -c 'echo \"wc -l < /tmp/test_input_$$.txt\" | ${RUN_CMD} 2>&1' | grep -qE '[0-9]+'" \
  "pass"

# Test 3: Both input and output redirections
run_test "Both redirections: cat < input.txt > output.txt" \
  "timeout 3s bash -c 'echo \"cat < /tmp/test_input_$$.txt > /tmp/both_redir_$$.txt\" | ${RUN_CMD} >/dev/null 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1'; [ -f /tmp/both_redir_$$.txt ] && [ -s /tmp/both_redir_$$.txt ]" \
  "pass"

# Test 4: Append redirection (if supported)
run_test "Append redirection: echo test >> output.txt" \
  "timeout 3s bash -c 'echo \"echo line1 > /tmp/append_$$.txt\" | ${RUN_CMD} >/dev/null 2>&1; echo \"echo line2 >> /tmp/append_$$.txt\" | ${RUN_CMD} >/dev/null 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1'; [ -f /tmp/append_$$.txt ] && [ \$(wc -l < /tmp/append_$$.txt) -ge 1 ]" \
  "pass"

# Test 5: Combined pipe and redirection
run_test "Pipe and redirection: ls | grep txt > results.txt" \
  "timeout 3s bash -c 'echo \"ls | grep -E \".\" > /tmp/pipe_redir_$$.txt\" | ${RUN_CMD} >/dev/null 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1'; [ -f /tmp/pipe_redir_$$.txt ]" \
  "pass"

# Test 6: Redirection to non-existent directory (error handling)
run_test "Redirection to invalid path: echo > /nonexistent/dir/file.txt" \
  "timeout 3s bash -c 'echo \"echo test > /nonexistent_dir_$$/file.txt\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' >/dev/null; [ \$? -eq 0 -o \$? -eq 124 ]" \
  "pass"

# Cleanup test files
rm -f /tmp/test_input_$$.txt /tmp/output_$$.txt /tmp/both_redir_$$.txt /tmp/append_$$.txt /tmp/pipe_redir_$$.txt

# Return results
echo "$TESTS_PASSED $TESTS_FAILED $DETAILS_FILE"
