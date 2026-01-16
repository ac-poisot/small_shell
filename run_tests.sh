#!/bin/bash
# Student Test Runner Script
# This script runs tests on your mini-shell project
# Usage: ./run_tests.sh [part]
#   part: A, B, or AB (default: AB - tests Parts A and B only)

# Color codes
RED='\e[91m'
GREEN='\e[92m'
YELLOW='\e[93m'
CYAN='\e[96m'
RESET='\e[0m'

PART="${1:-AB}"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo -e "${CYAN}=========================================${RESET}"
echo -e "${CYAN}  Mini-Shell Test Runner${RESET}"
echo -e "${CYAN}=========================================${RESET}"
echo ""

# Check if Makefile exists
if [ ! -f "Makefile" ] && [ ! -f "makefile" ]; then
  echo -e "${RED}Error: Makefile not found in current directory!${RESET}"
  echo "Please run this script from your project root directory."
  exit 1
fi

# Check for required targets
echo -e "${CYAN}Checking Makefile targets...${RESET}"
AVAILABLE_TARGETS=$(make -qp 2>/dev/null | awk -F':' '/^[a-zA-Z0-9][^$#\/\t=]*:([^=]|$)/ {split($1,A,/ /);for(i in A)print A[i]}' | sort -u | grep -v '^Makefile$' | grep -v '^\.')

if ! echo "$AVAILABLE_TARGETS" | grep -q "^build$"; then
  echo -e "${RED}Error: 'build' target not found in Makefile!${RESET}"
  echo "Your Makefile must have a 'build' target to compile the project."
  exit 1
fi

if ! echo "$AVAILABLE_TARGETS" | grep -q "^run$"; then
  echo -e "${RED}Error: 'run' target not found in Makefile!${RESET}"
  echo "Your Makefile must have a 'run' target to execute your shell."
  exit 1
fi

echo -e "${GREEN}✓ Required targets found (build, run)${RESET}"
echo ""

# Build the project first
echo -e "${CYAN}Building project...${RESET}"
if ! make build > /dev/null 2>&1; then
  echo -e "${RED}✗ Build failed!${RESET}"
  echo "Please fix build errors before running tests."
  exit 1
fi
echo -e "${GREEN}✓ Build successful${RESET}"
echo ""

RUN_CMD="make run"

# Map of parts to test scripts
declare -A TEST_SCRIPTS
TEST_SCRIPTS[A]="test_part_a_basic.sh test_part_a_pipes.sh test_part_a_redirections.sh test_part_a_process.sh"
TEST_SCRIPTS[B]="test_part_b.sh"
TEST_SCRIPTS[C]="test_part_c.sh"
TEST_SCRIPTS[D]="test_part_d.sh"

# Determine which parts to test
case "${PART^^}" in
  A)
    PARTS_TO_TEST="A"
    ;;
  B)
    PARTS_TO_TEST="B"
    ;;
  AB)
    PARTS_TO_TEST="A B"
    ;;
  *)
    echo -e "${YELLOW}Note: Only Parts A and B are currently tested.${RESET}"
    PARTS_TO_TEST="A B"
    ;;
esac

# Run tests
TOTAL_PASSED=0
TOTAL_FAILED=0
RESULTS_FILE=$(mktemp)
FAILED_TESTS_FILE=$(mktemp)

for CURRENT_PART in $PARTS_TO_TEST; do
  if [ -z "${TEST_SCRIPTS[$CURRENT_PART]}" ]; then
    echo -e "${YELLOW}⚠ No tests defined for Part $CURRENT_PART${RESET}"
    continue
  fi
  
  PART_PASSED=0
  PART_FAILED=0
  PART_DETAILS_FILE=$(mktemp)
  
  echo -e "${CYAN}=========================================${RESET}"
  echo -e "${CYAN}  Testing Part $CURRENT_PART${RESET}"
  echo -e "${CYAN}=========================================${RESET}"
  echo ""
  
  for script in ${TEST_SCRIPTS[$CURRENT_PART]}; do
    if [ ! -f "$SCRIPT_DIR/$script" ]; then
      echo -e "${YELLOW}⚠ Test script not found: $script${RESET}"
      continue
    fi
    
    RESULT=$("$SCRIPT_DIR/$script" "." "$RUN_CMD")
    PASSED=$(echo "$RESULT" | tail -1 | awk '{print $1}')
    FAILED=$(echo "$RESULT" | tail -1 | awk '{print $2}')
    DETAILS=$(echo "$RESULT" | tail -1 | awk '{print $3}')
    
    if [ -n "$PASSED" ] && [ -n "$FAILED" ]; then
      PART_PASSED=$((PART_PASSED + PASSED))
      PART_FAILED=$((PART_FAILED + FAILED))
      
      # Append details from this test script
      if [ -f "$DETAILS" ]; then
        cat "$DETAILS" >> "$PART_DETAILS_FILE"
        rm -f "$DETAILS"
      fi
    fi
  done
  
  PART_TOTAL=$((PART_PASSED + PART_FAILED))
  
  if [ $PART_TOTAL -gt 0 ]; then
    TOTAL_PASSED=$((TOTAL_PASSED + PART_PASSED))
    TOTAL_FAILED=$((TOTAL_FAILED + PART_FAILED))
    
    echo ""
    echo -e "${CYAN}Part $CURRENT_PART Results:${RESET}"
    echo -e "${GREEN}  Passed: $PART_PASSED${RESET}"
    echo -e "${RED}  Failed: $PART_FAILED${RESET}"
    echo "  Total: $PART_TOTAL"
    
    # Show all test results
    if [ -f "$PART_DETAILS_FILE" ]; then
      echo ""
      
      # Show passing tests
      PASSING_COUNT=$(awk -F'"' '/- name:/{test=$2; getline; if(/status: pass/) print test}' "$PART_DETAILS_FILE" | wc -l)
      if [ $PASSING_COUNT -gt 0 ]; then
        echo -e "${GREEN}Passing tests in Part $CURRENT_PART:${RESET}"
        awk -F'"' '/- name:/{test=$2; getline; if(/status: pass/) print "  ✓ " test}' "$PART_DETAILS_FILE"
      fi
      
      # Show failing tests
      if [ $PART_FAILED -gt 0 ]; then
        echo ""
        echo -e "${RED}Failed tests in Part $CURRENT_PART:${RESET}"
        awk -F'"' '/- name:/{test=$2; getline; if(/status: fail/) print "  ❌ " test}' "$PART_DETAILS_FILE"
        
        # Also save to global failed tests file
        echo "Part $CURRENT_PART:" >> "$FAILED_TESTS_FILE"
        awk -F'"' '/- name:/{test=$2; getline; if(/status: fail/) print "  " test}' "$PART_DETAILS_FILE" >> "$FAILED_TESTS_FILE"
      fi
    fi
    
    # Store for final report
    echo "Part $CURRENT_PART: $PART_PASSED/$PART_TOTAL passed" >> "$RESULTS_FILE"
  fi
  
  rm -f "$PART_DETAILS_FILE"
  echo ""
done

# Final summary
TOTAL=$((TOTAL_PASSED + TOTAL_FAILED))

echo -e "${CYAN}=========================================${RESET}"
echo -e "${CYAN}  FINAL TEST RESULTS${RESET}"
echo -e "${CYAN}=========================================${RESET}"
echo ""

if [ -f "$RESULTS_FILE" ] && [ -s "$RESULTS_FILE" ]; then
  cat "$RESULTS_FILE"
  echo ""
fi

if [ $TOTAL -eq 0 ]; then
  echo -e "${YELLOW}No tests were run${RESET}"
else
  echo -e "${GREEN}Total Passed: $TOTAL_PASSED${RESET}"
  echo -e "${RED}Total Failed: $TOTAL_FAILED${RESET}"
  echo "Total Tests: $TOTAL"
  
  PASS_RATE=$((TOTAL_PASSED * 100 / TOTAL))
  echo ""
  echo -e "${CYAN}Pass Rate: ${PASS_RATE}%${RESET}"
  
  # Show summary of all failed tests
  if [ $TOTAL_FAILED -gt 0 ] && [ -f "$FAILED_TESTS_FILE" ] && [ -s "$FAILED_TESTS_FILE" ]; then
    echo ""
    echo -e "${RED}=========================================${RESET}"
    echo -e "${RED}  Summary of All Failed Tests${RESET}"
    echo -e "${RED}=========================================${RESET}"
    cat "$FAILED_TESTS_FILE"
    echo ""
  fi
  
  if [ $TOTAL_FAILED -eq 0 ]; then
    echo ""
    echo -e "${GREEN}=========================================${RESET}"
    echo -e "${GREEN}  🎉 ALL TESTS PASSED! 🎉${RESET}"
    echo -e "${GREEN}=========================================${RESET}"
  elif [ $PASS_RATE -ge 80 ]; then
    echo ""
    echo -e "${GREEN}Good job! Most tests are passing.${RESET}"
  elif [ $PASS_RATE -ge 50 ]; then
    echo ""
    echo -e "${YELLOW}Making progress! Keep working on failing tests.${RESET}"
  else
    echo ""
    echo -e "${YELLOW}Many tests are failing. Review the failed tests above.${RESET}"
  fi
fi

rm -f "$RESULTS_FILE" "$FAILED_TESTS_FILE"
echo ""
