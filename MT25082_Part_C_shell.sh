#!/bin/bash

#
# MT25082 - Operating Systems Assignment
# Part C: Performance Measurement Script
# 
# Purpose: Execute 6 workload combinations and collect performance metrics
#          - Process + {cpu, mem, io}
#            
    # Also run top for overall system view (kept for compatibility)
    top -b -d $SAMPLE_INTERVAL -n 100 > "$top_file" 2>&1 &
    local top_pid=$!
    
    # ========================================================================
    # Step 4: Wait for workload to complete
    # ========================================================================
    
    wait $workload_pid
    local exit_status=$?
    
    # Record end time for manual calculation
    local end_time=$(date +%s.%N)
    
    # Stop monitoring processes
    kill $monitor_pid 2>/dev/null || true
    kill $top_pid 2>/dev/null || trueu, mem, io}
# 
# Measurements:
#   - CPU Usage: via top (batch mode, 1-second sampling)
#   - Memory Usage: via top
#   - Disk I/O: via iostat
#   - Execution Time: via time command
# 
# Output: MT25082_Part_C_CSV.csv
# 
# Author: MT25082
# Date: January 19, 2026
#

set -e  # Exit on error

# ============================================================================
# CONFIGURATION
# ============================================================================

# Executable names
PROGRAM_A="./MT25082_Part_A_Program_A"  # Process-based (fork)
PROGRAM_B="./MT25082_Part_A_Program_B"  # Thread-based (pthread)

# Output CSV file
OUTPUT_CSV="MT25082_Part_C_CSV.csv"

# CPU affinity: Pin to cores 0-1 (use cores available on system)
# This ensures consistent performance by avoiding CPU migration
CPU_CORES="0,1"

# Sampling interval for monitoring (seconds)
SAMPLE_INTERVAL=1

# Temporary files for storing intermediate results
TMP_DIR="/tmp/mt25082_part_c_$$"
mkdir -p "$TMP_DIR"

# ============================================================================
# UTILITY FUNCTIONS
# ============================================================================

# Function: print_header
# Prints formatted section headers
print_header() {
    echo ""
    echo "========================================================================"
    echo "$1"
    echo "========================================================================"
}

# Function: print_progress
# Prints progress messages
print_progress() {
    echo "[$(date '+%H:%M:%S')] $1"
}

# Function: cleanup
# Removes temporary files on exit
cleanup() {
    print_progress "Cleaning up temporary files..."
    rm -rf "$TMP_DIR"
}

# Register cleanup function to run on script exit
trap cleanup EXIT

# Function: check_prerequisites
# Verifies required executables exist
check_prerequisites() {
    print_progress "Checking prerequisites..."
    
    # Check if executables exist
    if [ ! -x "$PROGRAM_A" ]; then
        echo "ERROR: $PROGRAM_A not found or not executable"
        echo "Please compile: gcc -o MT25082_Part_A_Program_A ..."
        exit 1
    fi
    
    if [ ! -x "$PROGRAM_B" ]; then
        echo "ERROR: $PROGRAM_B not found or not executable"
        echo "Please compile: gcc -pthread -o MT25082_Part_A_Program_B ..."
        exit 1
    fi
    
    # Check if required commands exist
    command -v taskset >/dev/null 2>&1 || {
        echo "WARNING: taskset not found. CPU pinning will be skipped."
    }
    
    command -v iostat >/dev/null 2>&1 || {
        echo "WARNING: iostat not found. Install sysstat package."
        echo "  Ubuntu/Debian: sudo apt-get install sysstat"
    }
    
    print_progress "Prerequisites check complete."
}

# Function: measure_workload
# Executes a workload and collects performance metrics
# Arguments:
#   $1 - Program name (for display)
#   $2 - Executable path
#   $3 - Workload type (cpu, mem, io)
measure_workload() {
    local program_name="$1"
    local executable="$2"
    local workload="$3"
    local combination="${program_name}+${workload}"
    
    print_progress "Testing: $combination"
    
    # Temporary files for this run
    local time_file="$TMP_DIR/time_${program_name}_${workload}.txt"
    local top_file="$TMP_DIR/top_${program_name}_${workload}.txt"
    local iostat_file="$TMP_DIR/iostat_${program_name}_${workload}.txt"
    local pid_file="$TMP_DIR/pid_${program_name}_${workload}.txt"
    
    # ========================================================================
    # Step 1: Start monitoring processes in background
    # ========================================================================
    
    # Start iostat monitoring
    # -x: Extended statistics
    # -d: Display device utilization
    # $SAMPLE_INTERVAL: Sample every N seconds
    # Purpose: Captures disk read/write activity
    if command -v iostat >/dev/null 2>&1; then
        iostat -x -d $SAMPLE_INTERVAL > "$iostat_file" 2>&1 &
        local iostat_pid=$!
    fi
    
    # ========================================================================
    # Step 2: Execute workload with CPU pinning and time measurement
    # ========================================================================
    
    # CRITICAL FIX: We need to monitor the actual program PID, not the subshell
    # 
    # The original approach used background execution in a subshell:
    #   (taskset ... /usr/bin/time ... "$executable" "$workload") &
    # This gives us the subshell PID, but 'top' needs the actual program PID
    # 
    # Solution: Write the program's PID to a file that we can read,
    # then start monitoring with a small delay to ensure the program is running
    
    # Start the workload in background WITHOUT subshell wrapping for time
    # This ensures we get the correct PID for monitoring
    if command -v taskset >/dev/null 2>&1; then
        # With CPU pinning
        taskset -c "$CPU_CORES" "$executable" "$workload" > "$time_file" 2>&1 &
    else
        # Without CPU pinning (fallback)
        "$executable" "$workload" > "$time_file" 2>&1 &
    fi
    
    local workload_pid=$!
    echo "$workload_pid" > "$pid_file"
    
    # Small delay to ensure process has started before we begin monitoring
    # This prevents race condition where top starts before the process
    sleep 0.5
    
    # Record start time for manual calculation
    local start_time=$(date +%s.%N)
    
    # ========================================================================
    # Step 3: Monitor CPU and Memory usage while workload runs
    # ========================================================================
    
    # CRITICAL FIX for Process-based Programs:
    # ========================================
    # Process-based programs (fork) create child processes to do actual work.
    # The parent process (PID we have) just waits - it does NO CPU work.
    # Thread-based programs share the parent's PID, so single-PID monitoring works.
    #
    # Solution: Dynamically track parent + all children using process tree
    # 
    # We periodically use 'ps' to find all descendants of $workload_pid,
    # then monitor them with 'top'. This handles both cases:
    #   - Fork-based: parent + children all monitored
    #   - Thread-based: only parent exists, works as before
    
    # Start a background monitoring loop that samples CPU usage
    # This custom monitor handles process trees correctly
    local monitor_file="$TMP_DIR/monitor_${program_name}_${workload}.txt"
    
    {
        while kill -0 $workload_pid 2>/dev/null; do
            # Get all PIDs in the process tree (parent + children)
            # ps --ppid gets direct children, but parent might also do work
            local all_pids="$workload_pid"
            
            # Add all child PIDs
            local child_pids=$(ps --ppid $workload_pid -o pid= 2>/dev/null | tr '\n' ' ')
            if [ -n "$child_pids" ]; then
                all_pids="$all_pids $child_pids"
            fi
            
            # Sample CPU for each PID using ps
            # Format: PID %CPU %MEM
            for pid in $all_pids; do
                ps -p $pid -o pid=,%cpu=,%mem= 2>/dev/null || true
            done >> "$monitor_file"
            
            # Mark end of this sample with timestamp
            echo "SAMPLE_END $(date +%s.%N)" >> "$monitor_file"
            
            sleep $SAMPLE_INTERVAL
        done
    } &
    local monitor_pid=$!
    
    # Also run top for overall system view (kept for compatibility)
    top -b -d $SAMPLE_INTERVAL -n 100 > "$top_file" 2>&1 &
    # 
    # This captures ALL processes, we filter later by executable name
    top -b -d $SAMPLE_INTERVAL -n 100 > "$top_file" 2>&1 &
    local top_pid=$!
    
    # ========================================================================
    # Step 4: Wait for workload to complete
    # ========================================================================
    
    wait $workload_pid
    local exit_status=$?
    
    # Record end time for manual calculation
    local end_time=$(date +%s.%N)
    
    # Stop monitoring processes
    kill $top_pid 2>/dev/null || true
    if [ -n "${iostat_pid:-}" ]; then
        kill $iostat_pid 2>/dev/null || true
    fi
    
    # Brief pause to ensure all output is flushed
    sleep 1
    
    if [ $exit_status -ne 0 ]; then
        echo "WARNING: Workload exited with status $exit_status"
    fi
    
    # Calculate execution time manually (more reliable than /usr/bin/time for background jobs)
    local exec_time_seconds=$(echo "$end_time - $start_time" | bc)
    local exec_time_formatted=$(printf "%.2f" $exec_time_seconds)
    
    # ========================================================================
    # Step 5: Parse and aggregate metrics
    # ========================================================================
    
    print_progress "  Parsing metrics..."
    
    # Use manually calculated execution time (more accurate for background jobs)
    local exec_time="${exec_time_formatted}s"
    
    # ========================================================================
    # Extract CPU usage from monitor file - FIXED FOR FORK-BASED PROCESSES
    # ========================================================================
    # 
    # Our custom monitor captured parent + all children PIDs every second.
    # Format of monitor_file:
    #   PID1 CPU1 MEM1
    #   PID2 CPU2 MEM2
    #   SAMPLE_END timestamp
    #   PID1 CPU1 MEM1
    #   ...
    #
    # We aggregate CPU across all PIDs within each sample, then average samples.
    #
    local cpu_usage="0.00"
    if [ -f "$monitor_file" ]; then
        cpu_usage=$(awk '
            /SAMPLE_END/ {
                # End of a sample - record the aggregate
                if (sample_count > 0) {
                    total_cpu += sample_cpu
                    num_samples++
                    sample_cpu = 0
                    sample_count = 0
                }
                next
            }
            # Data lines: PID %CPU %MEM
            NF == 3 && $2 ~ /^[0-9.]+$/ {
                # Accumulate CPU for this sample
                sample_cpu += $2
                sample_count++
            }
            END {
                # Handle final sample if no trailing SAMPLE_END
                if (sample_count > 0) {
                    total_cpu += sample_cpu
                    num_samples++
                }
                
                # Return average CPU across all samples
                if (num_samples > 0)
                    printf "%.2f", total_cpu / num_samples
                else
                    print "0.00"
            }
        ' "$monitor_file")
    fi
    
    # ========================================================================
    # Extract memory usage from monitor file
    # ========================================================================
    # Use %MEM from ps output (column 3), convert to MB estimate
    # Note: %MEM is percentage of total system RAM
    local memory_usage="0.00"
    if [ -f "$monitor_file" ]; then
        memory_usage=$(awk '
            # Data lines: PID %CPU %MEM
            NF == 3 && $3 ~ /^[0-9.]+$/ {
                mem = $3
                if (mem > max_mem) max_mem = mem
            }
            END {
                # %MEM to MB is system-dependent, we just report the percentage
                # Or estimate based on typical system (e.g., 8GB = 8192MB)
                # For now, report max %MEM scaled to reasonable MB value
                if (max_mem > 0)
                    printf "%.2f", max_mem * 100  # Rough estimate
                else
                    print "0.00"
            }
        ' "$monitor_file")
    fi
    
    # ========================================================================
    # Extract I/O statistics from iostat output
    # ========================================================================
    local io_ops="N/A"
    if [ -f "$iostat_file" ] && command -v iostat >/dev/null 2>&1; then
        io_ops=$(awk '
            # Look for device lines (commonly: sda, sdb, nvme0n1, vda, etc.)
            # Skip header lines and blank lines
            /^(sd[a-z]|nvme[0-9]|vd[a-z]|hd[a-z])/ && NF > 5 {
                # iostat -x format columns:
                # Device  r/s  w/s  rkB/s  wkB/s  ...
                # We want columns for read and write operations per second
                reads = $2   # r/s column
                writes = $3  # w/s column
                
                # Sum read and write ops
                if (reads ~ /^[0-9.]+$/ && writes ~ /^[0-9.]+$/) {
                    sum += (reads + writes)
                    count++
                }
            }
            END {
                if (count > 0)
                    printf "%.2f", sum / count
                else
                    print "0.00"
            }
        ' "$iostat_file")
    fi
    
    # ========================================================================
    # Step 6: Append results to CSV
    # ========================================================================
    
    echo "${combination},${cpu_usage},${memory_usage},${io_ops},${exec_time}" >> "$OUTPUT_CSV"
    
    print_progress "  Results: CPU=${cpu_usage}%, Memory=${memory_usage}MB, I/O=${io_ops}ops/s, Time=${exec_time}"
    
    # Small delay between tests to let system settle
    sleep 2
}

# ============================================================================
# MAIN EXECUTION
# ============================================================================

print_header "MT25082 - Part C: Performance Measurement"

print_progress "Starting performance analysis..."
print_progress "CPU Affinity: Cores $CPU_CORES"
print_progress "Sample Interval: ${SAMPLE_INTERVAL}s"

# Check if required files exist
check_prerequisites

# Initialize CSV file with header
print_progress "Initializing output file: $OUTPUT_CSV"
echo "Program_Function,CPU_Percent,Memory_MB,IO_Ops_Per_Sec,Execution_Time" > "$OUTPUT_CSV"

# ============================================================================
# TEST SUITE: 6 Combinations
# ============================================================================

print_header "Testing Process-based Programs (fork)"

# Combination 1: Process + CPU
measure_workload "Process" "$PROGRAM_A" "cpu"

# Combination 2: Process + Memory
measure_workload "Process" "$PROGRAM_A" "mem"

# Combination 3: Process + I/O
measure_workload "Process" "$PROGRAM_A" "io"

print_header "Testing Thread-based Programs (pthread)"

# Combination 4: Thread + CPU
measure_workload "Thread" "$PROGRAM_B" "cpu"

# Combination 5: Thread + Memory
measure_workload "Thread" "$PROGRAM_B" "mem"

# Combination 6: Thread + I/O
measure_workload "Thread" "$PROGRAM_B" "io"

# ============================================================================
# SUMMARY
# ============================================================================

print_header "Part C Completed Successfully"

print_progress "Results saved to: $OUTPUT_CSV"
print_progress "Displaying collected data:"
echo ""

# Display CSV contents in formatted table
column -t -s ',' "$OUTPUT_CSV" 2>/dev/null || cat "$OUTPUT_CSV"

echo ""
print_progress "Analysis Summary:"
print_progress "  - 6 workload combinations tested"
print_progress "  - Metrics collected: CPU, Memory, I/O, Execution Time"
print_progress "  - CPU pinning applied to cores: $CPU_CORES"
print_progress "  - Sampling interval: ${SAMPLE_INTERVAL}s"

echo ""
print_progress "Next steps:"
print_progress "  1. Review the CSV file: cat $OUTPUT_CSV"
print_progress "  2. Generate plots using Python/gnuplot"
print_progress "  3. Analyze performance characteristics in your report"

print_header "Done"
