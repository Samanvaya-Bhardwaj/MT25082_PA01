#!/bin/bash
#
# MT25082 - Part D: Scalability Analysis
# Tests performance with variable worker counts
# Process-based (Program A): 2, 3, 4, 5 processes
# Thread-based (Program B): 2, 3, 4, 5, 6, 7, 8 threads
#

echo "MT25082 - Part D: Scalability Analysis"
echo "======================================="
echo ""
echo "This script will test scalability with different worker counts."
echo "Process counts: 2, 3, 4, 5"
echo "Thread counts: 2, 3, 4, 5, 6, 7, 8"
echo "Workloads: cpu, mem, io"
echo ""

# Output file
CSV="MT25082_Part_D_CSV.csv"
echo "Program_Type,Workload,Num_Workers,CPU_Percent,Execution_Time" > "$CSV"

# Test configurations
PROCESS_WORKERS=(2 3 4 5)
THREAD_WORKERS=(2 3 4 5 6 7 8)
WORKLOADS=(cpu mem io)

# Test Process-based (Program A)
echo "========================================="
echo "Testing Process-based (Program A)"
echo "========================================="
for workload in "${WORKLOADS[@]}"; do
    echo ""
    echo "Workload: $workload"
    
    for num_workers in "${PROCESS_WORKERS[@]}"; do
        echo -n "  Testing with $num_workers processes... "
        
        # Run program and capture PID
        ./MT25082_Part_A_Program_A "$workload" "$num_workers" > /dev/null 2>&1 &
        workload_pid=$!
        
        # Monitor CPU usage in background
        cpu_total=0
        cpu_count=0
        (
            while kill -0 $workload_pid 2>/dev/null; do
                cpu=$(ps --ppid $workload_pid -o %cpu --no-headers 2>/dev/null | awk '{sum += $1} END {print sum}')
                if [ ! -z "$cpu" ] && [ "$cpu" != "0" ]; then
                    cpu_total=$(echo "$cpu_total + $cpu" | bc)
                    cpu_count=$((cpu_count + 1))
                fi
                sleep 0.5
            done
            
            if [ $cpu_count -gt 0 ]; then
                cpu_avg=$(echo "scale=2; $cpu_total / $cpu_count" | bc)
            else
                cpu_avg="0.00"
            fi
            
            echo "$cpu_avg" > /tmp/cpu_result_$$
        ) &
        monitor_pid=$!
        
        # Time the execution
        start=$(date +%s.%N)
        wait $workload_pid
        end=$(date +%s.%N)
        
        # Wait for monitor to finish
        wait $monitor_pid
        
        # Get results
        exec_time=$(echo "$end - $start" | bc)
        cpu_avg=$(cat /tmp/cpu_result_$$ 2>/dev/null || echo "0.00")
        rm -f /tmp/cpu_result_$$
        
        # Save to CSV
        echo "process,$workload,$num_workers,$cpu_avg,${exec_time}" >> "$CSV"
        echo "Done (${exec_time}s, CPU: ${cpu_avg}%)"
    done
done

# Test Thread-based (Program B)
echo ""
echo "========================================="
echo "Testing Thread-based (Program B)"
echo "========================================="
for workload in "${WORKLOADS[@]}"; do
    echo ""
    echo "Workload: $workload"
    
    for num_workers in "${THREAD_WORKERS[@]}"; do
        echo -n "  Testing with $num_workers threads... "
        
        # Run program and capture PID
        ./MT25082_Part_A_Program_B "$workload" "$num_workers" > /dev/null 2>&1 &
        workload_pid=$!
        
        # Monitor CPU usage
        cpu_total=0
        cpu_count=0
        (
            while kill -0 $workload_pid 2>/dev/null; do
                cpu=$(ps -p $workload_pid -o %cpu --no-headers 2>/dev/null)
                if [ ! -z "$cpu" ] && [ "$cpu" != "0.0" ]; then
                    cpu_total=$(echo "$cpu_total + $cpu" | bc)
                    cpu_count=$((cpu_count + 1))
                fi
                sleep 0.5
            done
            
            if [ $cpu_count -gt 0 ]; then
                cpu_avg=$(echo "scale=2; $cpu_total / $cpu_count" | bc)
            else
                cpu_avg="0.00"
            fi
            
            echo "$cpu_avg" > /tmp/cpu_result_$$
        ) &
        monitor_pid=$!
        
        # Time the execution
        start=$(date +%s.%N)
        wait $workload_pid
        end=$(date +%s.%N)
        
        # Wait for monitor to finish
        wait $monitor_pid
        
        # Get results
        exec_time=$(echo "$end - $start" | bc)
        cpu_avg=$(cat /tmp/cpu_result_$$ 2>/dev/null || echo "0.00")
        rm -f /tmp/cpu_result_$$
        
        # Save to CSV
        echo "thread,$workload,$num_workers,$cpu_avg,${exec_time}" >> "$CSV"
        echo "Done (${exec_time}s, CPU: ${cpu_avg}%)"
    done
done

echo ""
echo "========================================="
echo "Results saved to: $CSV"
echo "========================================="
echo ""
cat "$CSV"
echo ""
echo "Part D completed!"
