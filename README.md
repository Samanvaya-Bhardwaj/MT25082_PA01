# MT25082 - Operating Systems Assignment

**Author:** MT25082/Samanvaya Bhardwaj
**Date:** January 19, 2026  
**Course:** Operating Systems

---

## 📁 Project Structure

```
MT25082_PA01/
│
├── MT25082_Part_A_Program_A.c      # Part A - Program A implementation
├── MT25082_Part_A_Program_B.c      # Part A - Program B implementation
├── MT25082_Part_B_Workers.c        # Part B - Workers implementation
│
├── MT25082_Part_C_shell.sh         # Part C - Shell script
├── MT25082_Part_D_shell.sh         # Part D - Shell script
│
├── MT25082_Part_C_CSV.csv          # Part C - Results data
├── MT25082_Part_D_CSV.csv          # Part D - Results data
│
├── MT25082_Part_C_plot.png         # Part C - Visualization
├── MT25082_Part_D_plot.png         # Part D - Visualization
│
├── Makefile                        # Build automation
├── README.md                       # This file
└── MT25082_Report.pdf              # Comprehensive report (TO CREATE)
```

**Total Files:** 13 files (12 created + 1 PDF to create)

---

## 📋 Assignment Parts Overview

### Part A: Process Management

- **Program A** (`MT25082_Part_A_Program_A.c`): Process creation, fork/exec operations
- **Program B** (`MT25082_Part_A_Program_B.c`): Inter-process communication, pipes, signals

### Part B: Threading and Synchronization

- **Workers** (`MT25082_Part_B_Workers.c`): Multi-threading, worker threads, synchronization primitives

### Part C: System Monitoring (Shell Script)

- **Script** (`MT25082_Part_C_shell.sh`): Data collection, system monitoring
- **Output**: CSV data and visualization plot

### Part D: Performance Analysis (Shell Script)

- **Script** (`MT25082_Part_D_shell.sh`): Benchmarking, algorithm comparison
- **Output**: CSV data and visualization plot

---

## 🔧 System Requirements

- **OS:** Linux (Ubuntu/Debian recommended)
- **Compiler:** GCC 7.0 or higher
- **Shell:** Bash
- **Libraries:**
  - pthread (for Part B)
  - Standard C libraries
- **Optional:** Python 3.x with matplotlib (for plot generation)

---

## 🚀 Compilation Instructions

### Using Makefile (Recommended)

```bash
# Compile all C programs
make

# Compile individual parts
make partA_A        # Compile Part A - Program A
make partA_B        # Compile Part A - Program B
make partB          # Compile Part B - Workers

# Show all available targets
make help
```

### Manual Compilation

```bash
# Part A - Program A
gcc -Wall -Werror -g -o MT25082_Part_A_Program_A MT25082_Part_A_Program_A.c

# Part A - Program B
gcc -Wall -Werror -g -o MT25082_Part_A_Program_B MT25082_Part_A_Program_B.c

# Part B - Workers
gcc -Wall -Werror -g -pthread -o MT25082_Part_B_Workers MT25082_Part_B_Workers.c
```

---

## ▶️ Execution Instructions

### Run C Programs

```bash
# Run all C programs
make run

# Run individual programs
./MT25082_Part_A_Program_A
./MT25082_Part_A_Program_B
./MT25082_Part_B_Workers
```

### Run Shell Scripts

```bash
# Make scripts executable (first time only)
make permissions

# Or manually
chmod +x MT25082_Part_C_shell.sh MT25082_Part_D_shell.sh

# Run Part C
./MT25082_Part_C_shell.sh

# Run Part D
./MT25082_Part_D_shell.sh

# Or use Makefile
make run_scripts
```

### Run Everything

```bash
# Compile and run all programs and scripts
make run_all
```

---

## 📊 Expected Outputs

### C Programs

Each C program will:

- Display execution progress and results on terminal
- Demonstrate OS concepts (processes, threads, synchronization)

### Shell Scripts

Each shell script will:

1. Execute data collection/experiments
2. Generate a CSV file with results
3. Display summary statistics

### Data Files

- `MT25082_Part_C_CSV.csv`: System monitoring data (CPU, memory, processes)
- `MT25082_Part_D_CSV.csv`: Performance/algorithm comparison data

### Visualizations

- `MT25082_Part_C_plot.png`: Graphical representation of Part C data
- `MT25082_Part_D_plot.png`: Graphical representation of Part D data

---

## 🧹 Cleanup

```bash
# Remove compiled executables
make clean

# Remove all generated files (executables, CSVs, plots)
make cleanall
```

---

## 📝 Creating the Report

The file `MT25082_Report.pdf` must be created manually and should include:

1. **Title Page**

   - Course name, Assignment title
   - Roll number: MT25082
   - Student name
   - Date

2. **Introduction**

   - Overview of assignment objectives
   - Brief description of each part

3. **Part A: Process Management**

   - Problem statement
   - Implementation approach for Programs A and B
   - Code snippets and explanations
   - Results and analysis

4. **Part B: Threading**

   - Problem statement
   - Worker thread implementation
   - Synchronization mechanisms used
   - Results and analysis

5. **Part C: System Monitoring**

   - Problem statement
   - Shell script methodology
   - Data analysis
   - Include `MT25082_Part_C_plot.png`
   - Discussion of findings

6. **Part D: Performance Analysis**

   - Problem statement
   - Experimental setup
   - Algorithm/method comparisons
   - Include `MT25082_Part_D_plot.png`
   - Results interpretation

7. **Conclusions**

   - Summary of key learnings
   - Performance observations
   - Challenges encountered

8. **References**
   - Textbooks, papers
   - Online resources
   - Man pages consulted

---

## 🐛 Troubleshooting

### Compilation Errors

- Ensure GCC is installed: `gcc --version`
- For Part B, ensure pthread library is available
- Check that all source files are in the MT25082_PA01 directory

### Permission Errors

- Make scripts executable: `chmod +x *.sh`
- Ensure write permissions for CSV and plot generation

### Runtime Errors

- Check system resources (sufficient memory, CPU)
- Review error messages in terminal output
- Use `-g` flag for debugging: `gcc -g ...` then `gdb ./program`

---

## 🔄 Reproducing Results

To reproduce all results from scratch:

```bash
# 1. Clean everything
make cleanall

# 2. Compile all programs
make

# 3. Run C programs
make run

# 4. Run shell scripts
make run_scripts

# 5. Verify all outputs
ls -lh *.csv *.png
```

---

## 📞 Important Notes

- **Naming Convention:** All files follow `MT25082_Part_X_*` format
- **Single Directory:** All files must remain in `MT25082_PA01/` folder
- **No Nested Folders:** Do not create subdirectories
- **Report:** Must be named exactly `MT25082_Report.pdf`
- **Submission:** Archive the entire `MT25082_PA01/` directory

---

## ✅ Pre-Submission Checklist

- [ ] All C programs compile without warnings/errors
- [ ] All C programs run successfully
- [ ] Both shell scripts execute correctly
- [ ] CSV files contain actual experimental data
- [ ] Plots generated from real data
- [ ] `MT25082_Report.pdf` created and complete
- [ ] Tested on clean system
- [ ] No executables included in submission
- [ ] All 13 files present in `MT25082_PA01/`
- [ ] Directory structure matches specification

---

## 📚 Quick Reference

| Command            | Description                 |
| ------------------ | --------------------------- |
| `make`             | Compile all programs        |
| `make run`         | Run all C programs          |
| `make run_scripts` | Run shell scripts           |
| `make run_all`     | Run everything              |
| `make clean`       | Remove executables          |
| `make cleanall`    | Remove all generated files  |
| `make help`        | Show all available commands |

---

**End of README**
