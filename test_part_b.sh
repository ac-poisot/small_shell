#!/bin/bash
# Part B - Fork+Exec Commands Tests
# Usage: ./test_part_b.sh <project_directory> <run_command>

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

echo -e "${CYAN}=== Part B: Fork+Exec Commands Tests ===${RESET}"
echo ""

# ===== myps Tests =====
echo -e "${YELLOW}--- myps Tests ---${RESET}"

# Test 1: myps command exists and runs
run_test "myps: Command executes without error" \
  "timeout 5s bash -c 'echo \"myps\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qvE '(command not found|not found|Unknown command)'" \
  "pass"

# Test 2: myps shows column headers (PID, PPID, UID, VSZ, RSS, CMD)
run_test "myps: Shows required column headers" \
  "timeout 5s bash -c 'echo \"myps\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '(PID|PPID|UID|VSZ|RSS|CMD)'" \
  "pass"

# Test 3: myps shows process information (numeric PIDs)
run_test "myps: Displays process information with PIDs" \
  "timeout 5s bash -c 'echo \"myps\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '[0-9]+[[:space:]]+[0-9]+'" \
  "pass"

# Test 4: myps shows sum at the end
run_test "myps: Shows VSZ and RSS sum" \
  "timeout 5s bash -c 'echo \"myps\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qiE '(sum|total|SUM)'" \
  "pass"

# Test 5: myps lists multiple processes
run_test "myps: Lists multiple processes (>5 lines)" \
  "OUTPUT=\$(timeout 5s bash -c 'echo \"myps\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1'); LINES=\$(echo \"\$OUTPUT\" | grep -cE '^[[:space:]]*[0-9]+'); [ \$LINES -ge 5 ]" \
  "pass"

echo ""

# ===== mypstree Tests =====
echo -e "${YELLOW}--- mypstree Tests ---${RESET}"

# Test 6: mypstree command exists and runs
run_test "mypstree: Command executes without error" \
  "timeout 5s bash -c 'echo \"mypstree\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qvE '(command not found|not found|Unknown command)'" \
  "pass"

# Test 7: mypstree shows process tree with indentation or tree characters
run_test "mypstree: Shows hierarchical structure" \
  "timeout 5s bash -c 'echo \"mypstree\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '(─|\\||[[:space:]]{2,}|indent)'" \
  "pass"

# Test 8: mypstree includes PIDs in output
run_test "mypstree: Includes process PIDs" \
  "timeout 5s bash -c 'echo \"mypstree\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '\\([0-9]+\\)|[0-9]+'" \
  "pass"

# Test 9: mypstree shows init/systemd as root
run_test "mypstree: Shows init/systemd at root (PID 1)" \
  "timeout 5s bash -c 'echo \"mypstree\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '(systemd|init|\\(1\\))'" \
  "pass"

echo ""

# ===== mynetstat Tests =====
echo -e "${YELLOW}--- mynetstat Tests ---${RESET}"

# Test 10: mynetstat command exists and runs
run_test "mynetstat: Command executes without error" \
  "timeout 5s bash -c 'echo \"mynetstat\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qvE '(command not found|not found|Unknown command)'" \
  "pass"

# Test 11: mynetstat shows network connection information
run_test "mynetstat: Shows network connections" \
  "timeout 5s bash -c 'echo \"mynetstat\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '(tcp|udp|TCP|UDP|Proto)'" \
  "pass"

# Test 12: mynetstat shows IP addresses and ports
run_test "mynetstat: Shows addresses with ports" \
  "timeout 5s bash -c 'echo \"mynetstat\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '[0-9]+\\.[0-9]+\\.[0-9]+\\.[0-9]+:[0-9]+|0\\.0\\.0\\.0:[0-9]+|:::[0-9]+'" \
  "pass"

# Test 13: mynetstat shows connection states
run_test "mynetstat: Shows connection states" \
  "timeout 5s bash -c 'echo \"mynetstat\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qiE '(LISTEN|ESTABLISHED|CLOSE|State)'" \
  "pass"

echo ""

# ===== myarp Tests =====
echo -e "${YELLOW}--- myarp Tests ---${RESET}"

# Test 14: myarp command exists and runs
run_test "myarp: Command executes without error" \
  "timeout 5s bash -c 'echo \"myarp\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qvE '(command not found|not found|Unknown command)'" \
  "pass"

# Test 15: myarp shows ARP entries with IP addresses
run_test "myarp: Shows IP addresses" \
  "timeout 5s bash -c 'echo \"myarp\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '[0-9]+\\.[0-9]+\\.[0-9]+\\.[0-9]+|Address'" \
  "pass"

# Test 16: myarp shows MAC addresses
run_test "myarp: Shows MAC addresses" \
  "timeout 5s bash -c 'echo \"myarp\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '([0-9a-fA-F]{2}:){5}[0-9a-fA-F]{2}|HWaddress|incomplete'" \
  "pass"

echo ""

# ===== myexe Tests =====
echo -e "${YELLOW}--- myexe Tests ---${RESET}"

# Test 17: myexe command exists and runs
run_test "myexe: Command executes without error" \
  "timeout 5s bash -c 'echo \"myexe\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qvE '(command not found|not found|Unknown command)'" \
  "pass"

# Test 18: myexe finds ELF executables
run_test "myexe: Finds executable files" \
  "timeout 10s bash -c 'echo \"myexe\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '(/bin/|/usr/bin/|/sbin/|executable)'" \
  "pass"

# Test 19: myexe shows full paths
run_test "myexe: Shows full file paths" \
  "timeout 10s bash -c 'echo \"myexe\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '^/'" \
  "pass"

# Test 20: myexe finds common system executables
run_test "myexe: Finds system executables (bash, ls, etc.)" \
  "timeout 10s bash -c 'echo \"myexe\" | ${RUN_CMD} 2>&1; echo fin | ${RUN_CMD} >/dev/null 2>&1' | grep -qE '(bash|/ls|/cat|/grep)'" \
  "pass"

# Return results
echo "$TESTS_PASSED $TESTS_FAILED $DETAILS_FILE"
