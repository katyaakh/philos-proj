#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

# Test counter
TOTAL_TESTS=0
PASSED_TESTS=0

print_header() {
    echo -e "\n${BLUE}=== $1 ===${NC}\n"
}

check_death_timing() {
    local output=$1
    local death_time=$(echo "$output" | grep "died" | head -n1 | cut -d' ' -f1)
    
    if [ -z "$death_time" ]; then
        return 1
    fi
    
    # Death should not be delayed by more than 10ms
    if [ $death_time -le 310 ]; then
        return 0
    fi
    return 1
}

run_test() {
    local prog=$1
    local args=$2
    local expected=$3
    local description=$4
    local timeout=${5:-10}
    
    ((TOTAL_TESTS++))
    echo -e "${YELLOW}Test $description${NC}"
    echo "Command: ./$prog $args"
    
    output=$(timeout ${timeout}s ./$prog $args 2>&1)
    exit_code=$?
    
    case $expected in
        "should_die")
            if [ $exit_code -eq 124 ]; then
                echo -e "${RED}FAILED: Program didn't terminate${NC}"
                return
            fi
            if echo "$output" | grep -q "died"; then
                echo -e "${GREEN}PASSED: Philosopher died as expected${NC}"
                ((PASSED_TESTS++))
            else
                echo -e "${RED}FAILED: No philosopher died${NC}"
            fi
            ;;
        "should_live")
            if [ $exit_code -eq 124 ]; then
                echo -e "${GREEN}PASSED: No philosopher died${NC}"
                ((PASSED_TESTS++))
            else
                echo -e "${RED}FAILED: Program terminated unexpectedly${NC}"
            fi
            ;;
        "should_finish")
            if [ $exit_code -eq 0 ]; then
                echo -e "${GREEN}PASSED: Program finished successfully${NC}"
                ((PASSED_TESTS++))
            else
                echo -e "${RED}FAILED: Program didn't finish properly${NC}"
            fi
            ;;
    esac
    echo "Output sample:"
    echo "$output" | head -n 3
    echo -e "${YELLOW}...${NC}"
    echo "$output" | tail -n 2
    echo
}

check_output_order() {
    local prog=$1
    local args=$2
    
    ((TOTAL_TESTS++))
    echo -e "${YELLOW}Checking output order and timing${NC}"
    echo "Command: ./$prog $args"
    
    output=$(timeout 2s ./$prog $args 2>&1)
    
    # Check if timestamps are in order
    prev_time=0
    while read -r line; do
        time=$(echo "$line" | cut -d' ' -f1)
        if [ $time -lt $prev_time ]; then
            echo -e "${RED}FAILED: Timestamps not in order${NC}"
            return
        fi
        prev_time=$time
    done <<< "$output"
    
    echo -e "${GREEN}PASSED: Output is properly ordered${NC}"
    ((PASSED_TESTS++))
}

# Compile both programs
print_header "Compiling programs"
cd philo && make re > /dev/null
cd ../philo_bonus && make re > /dev/null
cd ..

# Mandatory part tests
print_header "Testing philo (Mandatory Part)"

# Test with 1 philosopher (should die)
run_test "philo/philo" "1 800 200 200" "should_die" "1 philosopher should die"

# Test with 5 philosophers (no one should die)
run_test "philo/philo" "5 800 200 200" "should_live" "5 philosophers should live" 3

# Test with 5 philosophers and 7 meals (should finish)
run_test "philo/philo" "5 800 200 200 7" "should_finish" "5 philosophers, 7 meals each"

# Test with 4 philosophers (should die)
run_test "philo/philo" "4 310 200 100" "should_die" "4 philosophers with death timing"

# Test with 4 philosophers (should live)
run_test "philo/philo" "4 410 200 200" "should_live" "4 philosophers should live" 3

# Check output ordering
check_output_order "philo/philo" "4 410 200 200"

# Bonus part tests
print_header "Testing philo_bonus (Bonus Part)"

# Test with 1 philosopher (should die)
run_test "philo_bonus/philo_bonus" "1 800 200 200" "should_die" "1 philosopher should die"

# Test with 5 philosophers (no one should die)
run_test "philo_bonus/philo_bonus" "5 800 200 200" "should_live" "5 philosophers should live" 3

# Test with 5 philosophers and 7 meals (should finish)
run_test "philo_bonus/philo_bonus" "5 800 200 200 7" "should_finish" "5 philosophers, 7 meals each"

# Test with 4 philosophers (should die)
run_test "philo_bonus/philo_bonus" "4 310 200 100" "should_die" "4 philosophers with death timing"

# Test with 4 philosophers (should live)
run_test "philo_bonus/philo_bonus" "4 410 200 200" "should_live" "4 philosophers should live" 3

# Check output ordering
check_output_order "philo_bonus/philo_bonus" "4 410 200 200"

# Print summary
print_header "Test Summary"
echo -e "Passed ${GREEN}$PASSED_TESTS${NC} out of ${YELLOW}$TOTAL_TESTS${NC} tests"

if [ $PASSED_TESTS -eq $TOTAL_TESTS ]; then
    echo -e "\n${GREEN}All tests passed!${NC}"
    exit 0
else
    echo -e "\n${RED}Some tests failed.${NC}"
    exit 1
fi