#!/bin/bash
# run_checked.sh N C DIR SECONDS : search and check at the same time; every logged unit has been verified by checker/checker
cd "$(dirname "$0")" && mkdir -p "$3" && cd "$3" || exit 1
../checker/prove $1 $2 4 $4 8 log 2>>err.txt | ../checker/checker check $1 $2 4 log 2>&1; echo "exit codes ${PIPESTATUS[@]}"; tail -2 err.txt
