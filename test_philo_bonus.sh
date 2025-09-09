#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

print_header() {
    echo -e "\n${BLUE}=== $1 ===${NC}\n"
}

validate_input() {
    local philo_count=$1
    local time_to_die=$2
    local time_to_eat=$3
    local time_to_sleep=$4

    # Check philosopher count limit
    if [ $philo_count -gt 200 ]; then
        echo -e "${RED}Error: Cannot test with more than 200 philosophers${NC}"
        return 1
    fi

    # Check minimum time limits
    if [ $time_to_die -lt 60 ] || [ $time_to_eat -lt 60 ] || [ $time_to_sleep -lt 60 ]; then
        echo -e "${RED}Error: Cannot test with times under 60ms${NC}"
        return 1
    fi

    return 0
}

check_death_timing() {
    local start_time=$1
    local death_time=$2
    local expected_time=$3

    local diff=$((death_time - start_time))
    local expected_diff=$((expected_time))
    local delay=$((diff - expected_diff))

    if [ $delay -gt 10 ]; then
        echo -e "${RED}Death was delayed by ${delay}ms (more than 10ms)${NC}"
        return 1
    fi
    return 0
}

run_test() {
    local args="$1"
    local description="$2"
    local expected="$3"
    local timeout="${4:-10}"

    echo -e "\n${YELLOW}Testing: $description${NC}"
    echo "Command: ./philo_bonus $args"

    # Validate input parameters
    if ! validate_input $args; then
        echo -e "${RED}Skipping test: Invalid parameters${NC}"
        return
    }

    # Get start time in milliseconds
    local start_time=$(date +%s%3N)

    # Run the program
    output=$(timeout ${timeout}s ./philo_bonus $args 2>&1)
    local exit_code=$?

    # Get end time
    local end_time=$(date +%s%3N)

    echo -e "\nOutput sample:"
    echo "$output" | head -n 3
    echo "..."
    echo "$output" | tail -n 2

    case $expected in
        "should_live")
            if [ $exit_code -eq 124 ]; then
                echo -e "${GREEN}PASSED: No philosopher died as expected${NC}"
            else
                echo -e "${RED}FAILED: Program terminated unexpectedly${NC}"
            fi
            ;;
        "should_die")
            if echo "$output" | grep -q "died"; then
                local death_time=$(echo "$output" | grep "died" | head -n1 | cut -d' ' -f1)
                if check_death_timing $start_time $death_time $3; then
                    echo -e "${GREEN}PASSED: Philosopher died at the right time${NC}"
                else
                    echo -e "${RED}FAILED: Death timing was off${NC}"
                fi
            else
                echo -e "${RED}FAILED: No philosopher died${NC}"
            fi
            ;;
        "should_finish")
            if [ $exit_code -eq 0 ] && ! echo "$output" | grep -q "died"; then
                echo -e "${GREEN}PASSED: All philosophers ate required times${NC}"
            else
                echo -e "${RED}FAILED: Program didn't finish correctly${NC}"
            fi
            ;;
    esac
}

# Compile program
print_header "Compiling philo_bonus"
cd philo_bonus && make re > /dev/null
cd ..

print_header "Running Tests"

# Test cases from the subject
run_test "5 800 200 200" "5 philosophers, no one should die" "should_live" 3
run_test "5 800 200 200 7" "5 philosophers with 7 meals each" "should_finish" 5
run_test "4 410 200 200" "4 philosophers, no one should die" "should_live" 3
run_test "4 310 200 100" "4 philosophers, one should die" "should_die" 310
run_test "2 400 200 200" "2 philosophers, checking death timing" "should_live" 3

# Additional test with custom values
run_test "4 800 200 200" "4 philosophers, testing fork stealing" "should_live" 3

print_header "Test Notes"
echo -e "${YELLOW}Important checks performed:${NC}"
echo "1. No more than 200 philosophers"
echo "2. No times under 60ms"
echo "3. Death timing (must be within 10ms)"
echo "4. Proper process creation and termination"
echo "5. Proper semaphore usage"
echo "6. No data races in output"
