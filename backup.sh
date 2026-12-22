#!/bin/bash
# backup.sh LOGDIR MINUTES TIMES : commit and push a compressed snapshot of LOGDIR/log every MINUTES minutes
cd "$(dirname "$0")" || exit 1; T=$(mktemp -d)
for i in $(seq 1 "$3"); do sleep $(($2*60))
 cp "$1/log" $T/snap; python3 - $T/snap <<'P'
import sys
b=open(sys.argv[1],'rb').read();open(sys.argv[1],'wb').write(b[:b.rfind(b'\n')+1])
P
 python3 progress.py $T/snap > $T/p || { echo "bad log, not pushed"; continue; }
 gzip -9nc $T/snap > "$1/log.gz"; git add "$1/log.gz"; [ -f "$1/solutions.txt" ] && git add "$1/solutions.txt"
 git commit -q -m "Update $1 log: $(head -1 $T/p | cut -d';' -f1)" -m "$(printf 'Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_01MMY8cPKhXGgEYQENeuCgHt')" -- "$1" || continue
 for t in 2 4 8 16; do git -c push.negotiate=true push -q origin main && break; sleep $t; done
 echo "$(date -u +%H:%M) $(git status -sb | head -1) $(head -1 $T/p)"; done
