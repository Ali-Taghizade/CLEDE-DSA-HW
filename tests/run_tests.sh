#!/usr/bin/env bash
set -euo pipefail

PASS=0
FAIL=0

make > /dev/null

check_contains() {
    local test_name="$1"
    local output="$2"
    local expected="$3"
    if printf '%s\n' "$output" | grep -Fq "$expected"; then
        PASS=$((PASS + 1))
    else
        echo "FAIL [$test_name]: expected to find: $expected"
        echo "--- actual output ---"
        printf '%s\n' "$output"
        echo "---------------------"
        FAIL=$((FAIL + 1))
    fi
}

# Test 1: Reference scenario (Section 4)
OUT1=$(./main << 'EOF'
ADD_VERTEX A
ADD_VERTEX B
ADD_VERTEX C
ADD_VERTEX D
ADD_ROAD A B 2
ADD_ROAD B C 3
ADD_ROAD A C 8
ADD_ROAD C D 2
ADD_ROAD B D 7
ADD_VEHICLE V1 A 1 1
ADD_PACKAGE P1 C
ADD_ROUTINE R1 P1
ADD_EMERGENCY E1 D 5
DISPATCH
COMPLETE E1
SHOW_VEHICLES
SHOW_REQUESTS
EOF
)
check_contains "Ref scenario dispatch" "$OUT1" "OK: DISPATCH: Assigned E1 to V1 | route=A-B-C-D | cost=7"
check_contains "Ref scenario complete" "$OUT1" "OK: COMPLETE: Request E1 completed; vehicle V1 is now available at D"
check_contains "Ref scenario V1 at D" "$OUT1" "Vehicle V1 | loc=D | routine=yes | emergency=yes | state=available"
check_contains "Ref scenario R1 pending" "$OUT1" "Request R1 | seq=1 | type=routine | dest=C | pkg=P1 | state=pending"

# Test 2: Package BST deletion (empty, leaf, one-child, two-child) + active reference guard
OUT2=$(./main << 'EOF'
ADD_VERTEX A
DELETE_PACKAGE P0
ADD_PACKAGE P5 A
ADD_PACKAGE P3 A
ADD_PACKAGE P7 A
ADD_PACKAGE P2 A
ADD_PACKAGE P4 A
ADD_PACKAGE P6 A
ADD_PACKAGE P8 A
ADD_ROUTINE R1 P5
DELETE_PACKAGE P5
CANCEL R1
DELETE_PACKAGE P2
DELETE_PACKAGE P3
DELETE_PACKAGE P5
SHOW_PACKAGES
EOF
)
check_contains "BST delete empty" "$OUT2" "ERROR: Package not found: P0"
check_contains "BST delete referenced guard" "$OUT2" "ERROR: Cannot delete package P5: referenced by a pending or assigned request."
check_contains "BST delete leaf P2" "$OUT2" "OK: Deleted package P2"
check_contains "BST delete 1-child P3" "$OUT2" "OK: Deleted package P3"
check_contains "BST delete 2-child P5" "$OUT2" "OK: Deleted package P5"
check_contains "BST remaining P6" "$OUT2" "Package P6 | dest=A | activeRefs=0"

# Test 3: Dispatch ordering, tie-breaking, unreachable bypass, and FIFO preservation
OUT3=$(./main << 'EOF'
ADD_VERTEX A
ADD_VERTEX B
ADD_VERTEX C
ADD_VERTEX ISOLATED
ADD_ROAD A B 5
ADD_ROAD B C 5
ADD_VEHICLE V2 A 1 1
ADD_VEHICLE V1 A 1 1
ADD_PACKAGE P1 ISOLATED
ADD_PACKAGE P2 B
ADD_PACKAGE P3 C
ADD_ROUTINE R1 P1
ADD_ROUTINE R2 P2
ADD_ROUTINE R3 P3
ADD_EMERGENCY E1 ISOLATED 5
ADD_EMERGENCY E2 C 4
ADD_EMERGENCY E3 B 4
DISPATCH
DISPATCH
DISPATCH
SHOW_ROUTE A ISOLATED
EOF
)
check_contains "Tie-break emergency arrival + vehicle ID" "$OUT3" "OK: DISPATCH: Assigned E2 to V1 | route=A-B-C | cost=10"
check_contains "Second emergency to V2" "$OUT3" "OK: DISPATCH: Assigned E3 to V2 | route=A-B | cost=5"
check_contains "No available vehicle" "$OUT3" "OK: DISPATCH: No assignment possible."
check_contains "Unreachable route report" "$OUT3" "OK: ROUTE A->ISOLATED: unreachable"

# Test 4a: Empty operations
OUT4A=$(./main << 'EOF'
DISPATCH
SHOW_VEHICLES
SHOW_REQUESTS
SHOW_PACKAGES
EOF
)
check_contains "Empty dispatch" "$OUT4A" "OK: DISPATCH: No assignment possible."
check_contains "Empty vehicles" "$OUT4A" "No vehicles."
check_contains "Empty requests" "$OUT4A" "No requests."
check_contains "Empty packages" "$OUT4A" "No packages."

# Test 4b: Duplicates, negative weights, illegal state transitions
OUT4=$(./main << 'EOF'
ADD_VERTEX A
ADD_VERTEX A
ADD_VERTEX B
ADD_ROAD A B -3
ADD_ROAD A B 4
ADD_ROAD A B 4
ADD_VEHICLE V1 A 1 0
ADD_VEHICLE V1 A 1 1
ADD_PACKAGE P1 B
ADD_PACKAGE P1 B
ADD_ROUTINE R1 P1
COMPLETE R1
DISPATCH
CANCEL R1
REMOVE_VEHICLE V1
COMPLETE R1
COMPLETE R1
EOF
)
check_contains "Duplicate vertex" "$OUT4" "ERROR: Duplicate vertex ID: A"
check_contains "Negative road weight" "$OUT4" "ERROR: Road weight cannot be negative."
check_contains "Duplicate road" "$OUT4" "ERROR: Duplicate road between A and B"
check_contains "Duplicate vehicle" "$OUT4" "ERROR: Duplicate vehicle ID: V1"
check_contains "Duplicate package" "$OUT4" "ERROR: Duplicate package ID: P1"
check_contains "Complete pending rejected" "$OUT4" "ERROR: Cannot complete request R1: current state is pending."
check_contains "Cancel assigned rejected" "$OUT4" "ERROR: Cannot cancel request R1: only pending requests can be cancelled"
check_contains "Remove busy vehicle rejected" "$OUT4" "ERROR: Cannot remove busy vehicle: V1"
check_contains "Complete completed rejected" "$OUT4" "ERROR: Cannot complete request R1: current state is completed."

# Test 5: Bonus B-3 (0/1 package loading DP)
OUT5=$(./main << 'EOF'
PLAN_LOAD 7 L1:3:4 L2:4:5 L3:2:3 L4:5:6
PLAN_LOAD 0 L1:1:10
PLAN_LOAD -2 L1:1:5
EOF
)
check_contains "B-3 optimal value" "$OUT5" "OK: PLAN_LOAD: maxValue=9 | totalWeight=7/7 | items=L1,L2"
check_contains "B-3 zero capacity" "$OUT5" "OK: PLAN_LOAD: maxValue=0 | totalWeight=0/0 | items=none"
check_contains "B-3 negative capacity rejected" "$OUT5" "ERROR: Van capacity cannot be negative."

# Test 6: Bonus B-4 (Greedy service windows, touching endpoints & tie-breaking)
OUT6=$(./main << 'EOF'
PLAN_WINDOWS W1:1:4 W2:3:5 W3:0:6 W4:5:7 W5:7:9 W6:6:10
PLAN_WINDOWS B:2:5 A:2:5 C:5:8
PLAN_WINDOWS BAD:5:5
EOF
)
check_contains "B-4 touching endpoints" "$OUT6" "OK: PLAN_WINDOWS: count=3 | selected=W1[1,4],W4[5,7],W5[7,9]"
check_contains "B-4 tie break by ID" "$OUT6" "OK: PLAN_WINDOWS: count=2 | selected=A[2,5],C[5,8]"
check_contains "B-4 invalid interval rejected" "$OUT6" "ERROR: Invalid service window range for BAD"

echo "Tests passed: $PASS, failed: $FAIL"
if [ "$FAIL" -ne 0 ]; then
    exit 1
fi
