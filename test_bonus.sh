#!/bin/bash

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
BLUE='\033[0;34m'
NC='\033[0m'

cd philo_bonus

echo -e "${BLUE}Starting Philosophers Bonus Tests${NC}\n"

echo -e "${BLUE}=== Official Subject Test Cases ===${NC}"
run_test() {
    local desc=$1
    local cmd=$2
    local max_time=$3
    
    echo -e "${BLUE}Testing: ${desc}${NC}"
    $cmd &
    pid=$!
    
    # Wait for specified time
    sleep $max_time
    
    # Check if process is still running
    if kill -0 $pid 2>/dev/null; then
        kill -9 $pid 2>/dev/null
        echo -e "${RED}Test timed out after ${max_time} seconds${NC}\n"
    else
        echo -e "${GREEN}Test completed${NC}\n"
    fi
    
    # Kill any remaining child processes
    pkill -P $pid 2>/dev/null
    sleep 1
}

# Do not test with more than 200 philosophers
# Do not test with time_to_die, time_to_eat, or time_to_sleep under 60 ms

make re > /dev/null

run_test "1 800 200 200 (should die, not eat)" "./philo_bonus 1 800 200 200" 3
run_test "5 800 200 200 (no one should die)" "./philo_bonus 5 800 200 200" 5
run_test "5 800 200 200 7 (no one should die, stop after 7 meals)" "./philo_bonus 5 800 200 200 7" 10
run_test "4 410 200 200 (no one should die)" "./philo_bonus 4 410 200 200" 5
run_test "4 310 200 100 (a philosopher should die)" "./philo_bonus 4 310 200 100" 5
run_test "2 philosophers, check timing (death delay >10ms unacceptable)" "./philo_bonus 2 800 200 200" 5

# Custom value test for rule checking
echo -e "${BLUE}Custom value test: 3 800 200 200 (should not die)${NC}"
./philo_bonus 3 800 200 200 &
pid=$!
sleep 5
kill -9 $pid 2>/dev/null
pkill -P $pid 2>/dev/null

echo -e "${BLUE}=== Additional Edge and Error Cases ===${NC}"
run_test "Maximum allowed philosophers (200)" "./philo_bonus 200 800 200 200" 5
run_test "time_to_die under 60ms (should not be tested, but check error handling)" "./philo_bonus 4 50 200 200" 1
run_test "time_to_eat under 60ms (should not be tested, but check error handling)" "./philo_bonus 4 800 50 200" 1
run_test "time_to_sleep under 60ms (should not be tested, but check error handling)" "./philo_bonus 4 800 200 50" 1

# Performance and cleanup
echo -e "${BLUE}Quick timing test: 4 60 60 60 (should not be tested, but check)${NC}"
./philo_bonus 4 60 60 60 &
pid=$!
sleep 2
kill -9 $pid 2>/dev/null
pkill -P $pid 2>/dev/null

echo -e "${GREEN}All official and recommended tests completed${NC}"

# Clean up any remaining processes
pkill -f philo_bonus