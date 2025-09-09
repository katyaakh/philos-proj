#!/bin/bash

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m'

check_dir() {
    local dir=$1
    echo "Checking directory: $dir"
    for file in $dir/*.c $dir/*.h; do
        if [ -f "$file" ]; then
            echo -n "Checking $(basename $file)... "
            result=$(norminette "$file" | grep -v "Header" | grep -E "Error|Warning")
            if [ -z "$result" ]; then
                echo -e "${GREEN}OK${NC}"
            else
                echo -e "${RED}KO${NC}"
                echo "$result"
            fi
        fi
    done
}

# Check both mandatory and bonus parts
check_dir "../philo"
check_dir "../philo_bonus"
