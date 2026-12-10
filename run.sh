#!/usr/bin/env bash
set -e
project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
omnetpp_dir="${OMNETPP_ROOT:-/home/andy/tools/omnetpp-6.4.0}"
cd "$omnetpp_dir"
source setenv -q
cd "$project_dir"
opp_makemake -f --deep -o fiveg_scheduler
make -j4 MODE=release
if [[ $# -eq 0 ]]; then
    set -- -u Cmdenv -c EmBB
fi
exec ./fiveg_scheduler "$@"
