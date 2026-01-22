# MT25082 - Operating Systems Assignment
# Makefile
# Author: MT25082
# Date: January 19, 2026

CC = gcc
CFLAGS = -Wall -Wextra -g
PTHREAD_FLAG = -pthread
MATH_FLAG = -lm

# Executable names
PROG_A_A = MT25082_Part_A_Program_A
PROG_A_B = MT25082_Part_A_Program_B

# Source files
SRC_A_A = MT25082_Part_A_Program_A.c
SRC_A_B = MT25082_Part_A_Program_B.c
SRC_WORKERS = MT25082_Part_B_Workers.c

# Default target: build all programs
all: $(PROG_A_A) $(PROG_A_B)
	@echo ""
	@echo "=========================================="
	@echo "All programs compiled successfully!"
	@echo "=========================================="
	@echo "Programs created:"
	@echo "  - $(PROG_A_A) (Process-based)"
	@echo "  - $(PROG_A_B) (Thread-based)"
	@echo ""

# Part A - Program A (Process-based, with workers)
$(PROG_A_A): $(SRC_A_A) $(SRC_WORKERS)
	@echo "Compiling Part A - Program A (Process-based)..."
	$(CC) $(CFLAGS) -o $(PROG_A_A) $(SRC_A_A) $(SRC_WORKERS) $(MATH_FLAG)
	@echo "✓ $(PROG_A_A) compiled successfully."
	@echo ""

# Part A - Program B (Thread-based, with workers)
$(PROG_A_B): $(SRC_A_B) $(SRC_WORKERS)
	@echo "Compiling Part A - Program B (Thread-based)..."
	$(CC) $(CFLAGS) $(PTHREAD_FLAG) -o $(PROG_A_B) $(SRC_A_B) $(SRC_WORKERS) $(MATH_FLAG)
	@echo "✓ $(PROG_A_B) compiled successfully."
	@echo ""

# Individual part targets
partA: $(PROG_A_A)

partB: $(PROG_A_B)

# Test individual programs
test_process: $(PROG_A_A)
	@echo "=========================================="
	@echo "Testing Program A (Process-based)"
	@echo "=========================================="
	@echo "Test 1: CPU workload with 2 processes"
	./$(PROG_A_A) cpu 2
	@echo ""
	@echo "Test 2: Memory workload with 3 processes"
	./$(PROG_A_A) mem 3
	@echo ""

test_thread: $(PROG_A_B)
	@echo "=========================================="
	@echo "Testing Program B (Thread-based)"
	@echo "=========================================="
	@echo "Test 1: CPU workload with 2 threads"
	./$(PROG_A_B) cpu 2
	@echo ""
	@echo "Test 2: Memory workload with 4 threads"
	./$(PROG_A_B) mem 4
	@echo ""

# Quick test of both programs
test: test_process test_thread
	@echo "=========================================="
	@echo "All tests completed!"
	@echo "=========================================="

# Run Part C shell script
run_partC: all permissions
	@echo "=========================================="
	@echo "Running Part C Shell Script"
	@echo "=========================================="
	@echo "This will test all 6 combinations:"
	@echo "  Process: cpu, mem, io"
	@echo "  Thread:  cpu, mem, io"
	@echo ""
	./MT25082_Part_C_shell.sh

# Run Part D shell script
run_partD: all permissions
	@echo "=========================================="
	@echo "Running Part D Shell Script"
	@echo "=========================================="
	@echo "This will test scalability:"
	@echo "  Process: 2, 3, 4, 5 workers"
	@echo "  Thread:  2, 3, 4, 5, 6, 7, 8 workers"
	@echo ""
	./MT25082_Part_D_shell.sh

# Run both shell scripts
run_scripts: run_partC run_partD
	@echo ""
	@echo "=========================================="
	@echo "All scripts completed!"
	@echo "Results saved to:"
	@echo "  - MT25082_Part_C_CSV.csv"
	@echo "  - MT25082_Part_D_CSV.csv"
	@echo "=========================================="

# Make shell scripts executable
permissions:
	@chmod +x MT25082_Part_C_shell.sh MT25082_Part_D_shell.sh 2>/dev/null || true
	@echo "✓ Shell scripts are executable"

# Run everything (programs + scripts)
run_all: test run_scripts
	@echo ""
	@echo "=========================================="
	@echo "✓ All programs and scripts executed!"
	@echo "=========================================="

# Clean compiled files (for submission)
clean:
	@echo "Cleaning compiled executables and object files..."
	@rm -f $(PROG_A_A) $(PROG_A_B)
	@rm -f *.o
	@rm -rf tmp_monitoring_*
	@echo "✓ Cleaned all executables and object files."
	@echo ""
	@echo "NOTE: Keep source files (.c), scripts (.sh), CSVs, and plots!"

# Clean everything including generated data (use with caution!)
cleanall: clean
	@echo "WARNING: This will delete all generated CSV and plot files!"
	@echo "Cleaning all generated files..."
	@rm -f MT25082_Part_C_CSV.csv
	@rm -f MT25082_Part_D_CSV.csv
	@rm -f MT25082_Part_C_plot.png
	@rm -f MT25082_Part_D_plot.png
	@rm -f /tmp/cpu_result_* 2>/dev/null || true
	@echo "✓ Cleaned all generated files."
	@echo ""
	@echo "You will need to re-run scripts to regenerate data!"

# Verify submission readiness
check_submission:
	@echo "=========================================="
	@echo "Submission Readiness Check"
	@echo "=========================================="
	@echo ""
	@echo "Required Source Files:"
	@ls -lh MT25082_Part_A_Program_A.c MT25082_Part_A_Program_B.c MT25082_Part_B_Workers.c 2>/dev/null && echo "  ✓ All C source files present" || echo "  ✗ Missing C source files"
	@ls -lh MT25082_Part_C_shell.sh MT25082_Part_D_shell.sh 2>/dev/null && echo "  ✓ All shell scripts present" || echo "  ✗ Missing shell scripts"
	@echo ""
	@echo "Required Data Files:"
	@ls -lh MT25082_Part_C_CSV.csv MT25082_Part_D_CSV.csv 2>/dev/null && echo "  ✓ All CSV files present" || echo "  ✗ Missing CSV files"
	@ls -lh MT25082_Part_C_plot.png MT25082_Part_D_plot.png 2>/dev/null && echo "  ✓ All plot files present" || echo "  ✗ Missing plot files"
	@echo ""
	@echo "Required Documentation:"
	@ls -lh README.md 2>/dev/null && echo "  ✓ README.md present" || echo "  ✗ Missing README.md"
	@ls -lh Makefile 2>/dev/null && echo "  ✓ Makefile present" || echo "  ✗ Missing Makefile"
	@ls -lh MT25082_Report.pdf 2>/dev/null && echo "  ✓ Report PDF present" || echo "  ✗ MISSING MT25082_Report.pdf (CREATE THIS!)"
	@echo ""
	@echo "Checking for binaries (should be NONE for submission):"
	@if ls MT25082_Part_A_Program_A MT25082_Part_A_Program_B *.o 2>/dev/null; then \
		echo "  ✗ WARNING: Executables/binaries found! Run 'make clean' before submission!"; \
	else \
		echo "  ✓ No executables found (good for submission)"; \
	fi
	@echo ""
	@echo "=========================================="

# Help target
help:
	@echo "=========================================="
	@echo "MT25082 - Operating Systems Assignment"
	@echo "Makefile Help"
	@echo "=========================================="
	@echo ""
	@echo "COMPILATION TARGETS:"
	@echo "  all               - Compile all programs (default)"
	@echo "  partA             - Compile only Program A (process-based)"
	@echo "  partB             - Compile only Program B (thread-based)"
	@echo ""
	@echo "TESTING TARGETS:"
	@echo "  test              - Quick test of both programs"
	@echo "  test_process      - Test Program A with different workloads"
	@echo "  test_thread       - Test Program B with different workloads"
	@echo ""
	@echo "EXECUTION TARGETS:"
	@echo "  run_partC         - Run Part C shell script (6 tests)"
	@echo "  run_partD         - Run Part D shell script (33 tests)"
	@echo "  run_scripts       - Run both Part C and D scripts"
	@echo "  run_all           - Test programs + run all scripts"
	@echo ""
	@echo "MAINTENANCE TARGETS:"
	@echo "  clean             - Remove executables (for submission)"
	@echo "  cleanall          - Remove ALL generated files (WARNING!)"
	@echo "  permissions       - Make shell scripts executable"
	@echo "  check_submission  - Verify all required files present"
	@echo ""
	@echo "USAGE EXAMPLES:"
	@echo "  make                     # Compile everything"
	@echo "  make test                # Quick functionality test"
	@echo "  make run_partC           # Run Part C experiments"
	@echo "  make check_submission    # Check before submission"
	@echo "  make clean               # Clean before creating zip"
	@echo ""
	@echo "=========================================="

.PHONY: all partA partB test test_process test_thread run_partC run_partD run_scripts run_all permissions clean cleanall check_submission help
