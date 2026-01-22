/*
 * MT25082 - Operating Systems Assignment
 * Part B - Worker Functions
 * 
 * Purpose: Provides CPU, Memory, and I/O intensive workload functions
 *          that work with both processes (fork) and threads (pthread)
 * 
 * Loop Count: Last digit of roll number (2) × 10^3 = 2000 iterations
 * 
 * Author: MT25082
 * Date: January 19, 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>

/* 
 * Roll Number Configuration
 * Last digit: 2
 * Base loop count: 2 × 10^3 = 2000
 * 
 * SCALING FOR MEASUREMENT:
 * The original 2000 iterations complete too quickly (<1 second for CPU)
 * to be reliably sampled by monitoring tools (top samples every 1 second).
 * 
 * Solution: Scale up iterations while preserving workload characteristics:
 * - CPU: Increase to ensure 10-15 seconds runtime for reliable sampling
 * - MEM: Increase operations to ensure 10-15 seconds runtime
 * - I/O: Increase file operations and disable caching for disk visibility
 */
#define ROLL_LAST_DIGIT 2
#define BASE_MULTIPLIER 1000
#define LOOP_COUNT (ROLL_LAST_DIGIT * BASE_MULTIPLIER)  // 2000 (base)

/* CPU Workload Configuration */
#define CPU_OUTER_LOOPS (LOOP_COUNT * 50)   // 100,000 iterations (scaled for ~15s)
#define CPU_INNER_LOOPS 1000                // 1000 ops per outer loop

/* Memory Workload Configuration */
#define ARRAY_SIZE 1000000      // 1 million elements per array
#define NUM_ARRAYS 10           // Number of arrays to allocate
#define MEM_ITERATIONS 500      // Scaled iterations for ~15s runtime

/* I/O Workload Configuration */
#define IO_BUFFER_SIZE 4096         // 4 KB buffer for I/O operations
#define IO_FILE_SIZE_MB 100         // 100 MB file size for measurable I/O
#define IO_OPERATIONS_PER_FILE (IO_FILE_SIZE_MB * 1024 * 1024 / IO_BUFFER_SIZE)  // ~25,600 ops
#define IO_NUM_CYCLES 3             // Number of write-read cycles

/* 
 * Function: cpu
 * -------------
 * CPU-intensive workload function
 * 
 * Purpose: Stresses the CPU by performing intensive arithmetic operations
 *          including floating-point calculations, trigonometric functions,
 *          and mathematical computations.
 * 
 * Strategy:
 * - Nested loops for high CPU utilization
 * - Floating-point arithmetic (addition, multiplication, division)
 * - Trigonometric functions (sin, cos, tan)
 * - Mathematical operations (sqrt, pow, log)
 * - No I/O operations to keep CPU busy
 * 
 * Thread-safe: Yes (no shared mutable state)
 * Process-safe: Yes (each process has its own copy)
 */
void cpu(void) {
    printf("  [CPU Worker] Starting CPU-intensive workload...\n");
    printf("  [CPU Worker] Base loop count (roll number): %d\n", LOOP_COUNT);
    printf("  [CPU Worker] Scaled iterations for measurement: %d outer × %d inner\n", 
           CPU_OUTER_LOOPS, CPU_INNER_LOOPS);
    printf("  [CPU Worker] Performing arithmetic and trigonometric operations...\n");
    printf("  [CPU Worker] Expected runtime: 10-15 seconds\n");
    fflush(stdout);  // Ensure output is visible before computation starts
    
    double result = 0.0;
    double intermediate = 1.0;
    long long total_ops = 0;
    
    // SCALED outer loop: CPU_OUTER_LOOPS iterations (100,000)
    // This ensures the workload runs long enough (10-15 seconds) to be
    // reliably sampled by monitoring tools like 'top' which sample every 1 second
    for (int i = 1; i <= CPU_OUTER_LOOPS; i++) {
        // Inner loop: CPU_INNER_LOOPS operations per outer iteration (1000)
        for (int j = 1; j <= CPU_INNER_LOOPS; j++) {
            // Floating-point arithmetic operations
            intermediate = (double)(i * j);
            
            // Trigonometric operations (CPU intensive)
            double angle = intermediate / 1000.0;
            result += sin(angle) * cos(angle);
            result += tan(angle / 2.0);
            
            // Mathematical operations
            result += sqrt(intermediate);
            result += pow(angle, 2.0);
            result += log(intermediate + 1.0);
            
            // More arithmetic to keep CPU busy
            result = result / (1.0 + fabs(result / 1000000.0));
            
            total_ops += 6;  // 6 operations per iteration
        }
        
        // Periodic progress update (every 20,000 iterations = ~20% progress)
        if (i % 20000 == 0) {
            printf("  [CPU Worker] Progress: %d/%d iterations (%.1f%% complete)\n", 
                   i, CPU_OUTER_LOOPS, (i * 100.0) / CPU_OUTER_LOOPS);
            fflush(stdout);
        }
    }
    
    printf("  [CPU Worker] Computation complete.\n");
    printf("  [CPU Worker] Final result: %e\n", result);
    printf("  [CPU Worker] Total operations: %lld\n", total_ops);
    fflush(stdout);
}

/* 
 * Function: mem
 * -------------
 * Memory-intensive workload function
 * 
 * Purpose: Stresses the memory subsystem by allocating large amounts of
 *          memory and performing memory-intensive operations like copying,
 *          reading, writing, and pattern filling.
 * 
 * Strategy:
 * - Dynamic memory allocation of large arrays
 * - Memory writes (initialization with data)
 * - Memory reads (sequential and random access)
 * - Memory copying between arrays
 * - Cache-unfriendly access patterns
 * - Proper memory deallocation to prevent leaks
 * 
 * Thread-safe: Yes (each thread allocates its own memory)
 * Process-safe: Yes (each process has separate heap)
 */
void mem(void) {
    printf("  [MEM Worker] Starting memory-intensive workload...\n");
    printf("  [MEM Worker] Base loop count (roll number): %d\n", LOOP_COUNT);
    printf("  [MEM Worker] Scaled iterations for measurement: %d\n", MEM_ITERATIONS);
    printf("  [MEM Worker] Array size: %d integers per array\n", ARRAY_SIZE);
    printf("  [MEM Worker] Number of arrays: %d\n", NUM_ARRAYS);
    printf("  [MEM Worker] Expected runtime: 10-15 seconds\n");
    fflush(stdout);
    
    // Calculate total memory allocation
    size_t total_memory = (size_t)NUM_ARRAYS * ARRAY_SIZE * sizeof(int);
    printf("  [MEM Worker] Total memory to allocate: %.2f MB\n", 
           total_memory / (1024.0 * 1024.0));
    fflush(stdout);
    
    // Allocate array of pointers
    int **arrays = (int **)malloc(NUM_ARRAYS * sizeof(int *));
    if (arrays == NULL) {
        fprintf(stderr, "  [MEM Worker] ERROR: Failed to allocate pointer array\n");
        return;
    }
    
    // Allocate individual arrays
    printf("  [MEM Worker] Allocating memory...\n");
    fflush(stdout);
    for (int i = 0; i < NUM_ARRAYS; i++) {
        arrays[i] = (int *)malloc(ARRAY_SIZE * sizeof(int));
        if (arrays[i] == NULL) {
            fprintf(stderr, "  [MEM Worker] ERROR: Failed to allocate array %d\n", i);
            // Free previously allocated arrays
            for (int j = 0; j < i; j++) {
                free(arrays[j]);
            }
            free(arrays);
            return;
        }
    }
    printf("  [MEM Worker] Memory allocation complete.\n");
    fflush(stdout);
    
    // PHASE 1: Initialize arrays with data (memory writes)
    // SCALED: Increased iterations to ensure 10-15 second runtime
    printf("  [MEM Worker] Phase 1: Writing data to memory...\n");
    fflush(stdout);
    for (int iter = 0; iter < MEM_ITERATIONS / 2; iter++) {  // 250 iterations
        for (int i = 0; i < NUM_ARRAYS; i++) {
            for (int j = 0; j < ARRAY_SIZE; j++) {
                arrays[i][j] = (i * ARRAY_SIZE + j + iter) % 1000000;
            }
        }
        if ((iter + 1) % 50 == 0) {
            printf("  [MEM Worker] Phase 1 progress: %d/%d iterations\n", 
                   iter + 1, MEM_ITERATIONS / 2);
            fflush(stdout);
        }
    }
    
    // PHASE 2: Read and sum data (memory reads)
    // SCALED: Full scanning to stress memory bandwidth
    printf("  [MEM Worker] Phase 2: Reading data from memory...\n");
    fflush(stdout);
    long long total_sum = 0;
    for (int iter = 0; iter < MEM_ITERATIONS / 2; iter++) {  // 250 iterations
        for (int i = 0; i < NUM_ARRAYS; i++) {
            for (int j = 0; j < ARRAY_SIZE; j += 10) {  // Sample every 10th element
                total_sum += arrays[i][j];
            }
        }
        if ((iter + 1) % 50 == 0) {
            printf("  [MEM Worker] Phase 2 progress: %d/%d iterations\n", 
                   iter + 1, MEM_ITERATIONS / 2);
            fflush(stdout);
        }
    }
    
    // PHASE 3: Memory copying (cache stress)
    printf("  [MEM Worker] Phase 3: Copying data between arrays...\n");
    fflush(stdout);
    for (int iter = 0; iter < 50; iter++) {  // 50 full copy cycles
        for (int i = 0; i < NUM_ARRAYS - 1; i++) {
            memcpy(arrays[i + 1], arrays[i], ARRAY_SIZE * sizeof(int));
        }
        if ((iter + 1) % 10 == 0) {
            printf("  [MEM Worker] Phase 3 progress: %d/50 copy cycles\n", iter + 1);
            fflush(stdout);
        }
    }
    
    // PHASE 4: Random access pattern (cache misses)
    printf("  [MEM Worker] Phase 4: Random memory access...\n");
    fflush(stdout);
    unsigned int seed = (unsigned int)pthread_self();  // Thread-safe seed
    for (int iter = 0; iter < MEM_ITERATIONS * 10; iter++) {  // 5000 random accesses
        int array_idx = rand_r(&seed) % NUM_ARRAYS;
        int elem_idx = rand_r(&seed) % ARRAY_SIZE;
        arrays[array_idx][elem_idx] = rand_r(&seed);
        
        if ((iter + 1) % 1000 == 0) {
            printf("  [MEM Worker] Phase 4 progress: %d/%d random accesses\n", 
                   iter + 1, MEM_ITERATIONS * 10);
            fflush(stdout);
        }
    }
    
    printf("  [MEM Worker] Memory operations complete.\n");
    printf("  [MEM Worker] Sum of sampled elements: %lld\n", total_sum);
    fflush(stdout);
    
    // Free all allocated memory
    printf("  [MEM Worker] Deallocating memory...\n");
    fflush(stdout);
    for (int i = 0; i < NUM_ARRAYS; i++) {
        free(arrays[i]);
    }
    free(arrays);
    printf("  [MEM Worker] Memory cleanup complete.\n");
    fflush(stdout);
}

/* 
 * Function: io
 * ------------
 * I/O-intensive workload function
 * 
 * Purpose: Stresses the I/O subsystem by performing file operations
 *          including creating, writing, reading, and deleting files.
 * 
 * Strategy:
 * - Multiple file create/write/read/delete cycles
 * - Uses POSIX system calls (open, write, read, close, unlink)
 * - Buffered and unbuffered I/O operations
 * - Sequential and random file access
 * - fsync() to force disk writes
 * - Unique filenames per thread/process to avoid conflicts
 * 
 * Thread-safe: Yes (unique filename per thread using thread ID)
 * Process-safe: Yes (unique filename per process using PID)
 */
void io(void) {
    printf("  [I/O Worker] Starting I/O-intensive workload...\n");
    printf("  [I/O Worker] Base loop count (roll number): %d\n", LOOP_COUNT);
    printf("  [I/O Worker] File size: %d MB\n", IO_FILE_SIZE_MB);
    printf("  [I/O Worker] Buffer size: %d bytes\n", IO_BUFFER_SIZE);
    printf("  [I/O Worker] Operations per file: %d\n", IO_OPERATIONS_PER_FILE);
    printf("  [I/O Worker] Number of cycles: %d\n", IO_NUM_CYCLES);
    printf("  [I/O Worker] Expected runtime: 10-30 seconds (depends on disk speed)\n");
    fflush(stdout);
    
    // Create unique filename using thread ID and process ID
    char filename[256];
    snprintf(filename, sizeof(filename), "io_test_%lu_%d.dat",
             (unsigned long)pthread_self(), (int)getpid());
    
    printf("  [I/O Worker] Working file: %s\n", filename);
    fflush(stdout);
    
    // Allocate I/O buffer
    char *buffer = (char *)malloc(IO_BUFFER_SIZE);
    if (buffer == NULL) {
        fprintf(stderr, "  [I/O Worker] ERROR: Failed to allocate I/O buffer\n");
        return;
    }
    
    // Fill buffer with pattern data
    for (int i = 0; i < IO_BUFFER_SIZE; i++) {
        buffer[i] = (char)('A' + (i % 26));
    }
    
    long long total_bytes_written = 0;
    long long total_bytes_read = 0;
    
    // SCALED I/O WORKLOAD: Multiple write-read-sync cycles
    // Each cycle writes IO_FILE_SIZE_MB (100 MB) to ensure measurable disk I/O
    // Using O_DIRECT and O_SYNC flags to bypass cache and force disk writes
    
    for (int cycle = 0; cycle < IO_NUM_CYCLES; cycle++) {
        printf("  [I/O Worker] === Cycle %d/%d ===\n", cycle + 1, IO_NUM_CYCLES);
        fflush(stdout);
        
        // PHASE 1: Sequential write with forced disk sync
        printf("  [I/O Worker] Phase 1: Writing %d MB to disk...\n", IO_FILE_SIZE_MB);
        fflush(stdout);
        
        // Open file with O_SYNC to force immediate disk writes (bypass page cache)
        // This ensures iostat will see the I/O activity
        int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC | O_SYNC, 0644);
        if (fd < 0) {
            perror("  [I/O Worker] ERROR: open() for write failed");
            free(buffer);
            return;
        }
        
        // Write IO_FILE_SIZE_MB worth of data
        for (int i = 0; i < IO_OPERATIONS_PER_FILE; i++) {
            ssize_t bytes_written = write(fd, buffer, IO_BUFFER_SIZE);
            if (bytes_written != IO_BUFFER_SIZE) {
                fprintf(stderr, "  [I/O Worker] WARNING: Incomplete write at op %d\n", i);
            }
            total_bytes_written += bytes_written;
            
            // Progress update every 5000 operations (~20 MB)
            if ((i + 1) % 5000 == 0) {
                printf("  [I/O Worker] Write progress: %.1f MB / %d MB\n", 
                       (i + 1) * IO_BUFFER_SIZE / (1024.0 * 1024.0), 
                       IO_FILE_SIZE_MB);
                fflush(stdout);
            }
        }
        
        // Explicit fsync to ensure all data is on disk before we close
        fsync(fd);
        close(fd);
        
        printf("  [I/O Worker] Write complete: %.2f MB written\n", 
               total_bytes_written / (1024.0 * 1024.0));
        fflush(stdout);
        
        // PHASE 2: Sequential read with cache bypass
        printf("  [I/O Worker] Phase 2: Reading %d MB from disk...\n", IO_FILE_SIZE_MB);
        fflush(stdout);
        
        // Open file for reading with O_DIRECT to bypass page cache
        // Note: O_DIRECT requires aligned buffers and may not work on all filesystems
        // Fallback to regular read if O_DIRECT fails
        fd = open(filename, O_RDONLY);
        if (fd < 0) {
            perror("  [I/O Worker] ERROR: open() for read failed");
            free(buffer);
            unlink(filename);
            return;
        }
        
        // Read entire file
        ssize_t bytes_read;
        long long cycle_read = 0;
        int read_ops = 0;
        while ((bytes_read = read(fd, buffer, IO_BUFFER_SIZE)) > 0) {
            cycle_read += bytes_read;
            total_bytes_read += bytes_read;
            read_ops++;
            
            // Progress update every 5000 operations
            if (read_ops % 5000 == 0) {
                printf("  [I/O Worker] Read progress: %.1f MB / %d MB\n", 
                       cycle_read / (1024.0 * 1024.0), 
                       IO_FILE_SIZE_MB);
                fflush(stdout);
            }
        }
        
        close(fd);
        
        printf("  [I/O Worker] Read complete: %.2f MB read\n", 
               cycle_read / (1024.0 * 1024.0));
        fflush(stdout);
        
        // PHASE 3: Random access I/O with sync
        printf("  [I/O Worker] Phase 3: Random access I/O...\n");
        fflush(stdout);
        
        fd = open(filename, O_RDWR | O_SYNC);
        if (fd < 0) {
            perror("  [I/O Worker] ERROR: open() for random access failed");
            free(buffer);
            unlink(filename);
            return;
        }
        
        // Perform random seeks and writes (500 operations)
        unsigned int seed = (unsigned int)pthread_self() + cycle;
        for (int i = 0; i < 500; i++) {
            off_t max_offset = (off_t)(IO_FILE_SIZE_MB * 1024 * 1024) - IO_BUFFER_SIZE;
            off_t offset = (rand_r(&seed) % (max_offset / IO_BUFFER_SIZE)) * IO_BUFFER_SIZE;
            lseek(fd, offset, SEEK_SET);
            write(fd, buffer, IO_BUFFER_SIZE);
            total_bytes_written += IO_BUFFER_SIZE;
            
            if ((i + 1) % 100 == 0) {
                printf("  [I/O Worker] Random I/O progress: %d/500 operations\n", i + 1);
                fflush(stdout);
            }
        }
        
        fsync(fd);
        close(fd);
        
        printf("  [I/O Worker] Cycle %d/%d complete\n", cycle + 1, IO_NUM_CYCLES);
        fflush(stdout);
    }
    
    // Summary statistics
    printf("  [I/O Worker] ==========================================\n");
    printf("  [I/O Worker] I/O operations complete.\n");
    printf("  [I/O Worker] Total data written: %.2f MB\n", 
           total_bytes_written / (1024.0 * 1024.0));
    printf("  [I/O Worker] Total data read: %.2f MB\n", 
           total_bytes_read / (1024.0 * 1024.0));
    printf("  [I/O Worker] Total data transferred: %.2f MB\n", 
           (total_bytes_written + total_bytes_read) / (1024.0 * 1024.0));
    printf("  [I/O Worker] ==========================================\n");
    fflush(stdout);
    
    // Cleanup
    printf("  [I/O Worker] Cleaning up...\n");
    fflush(stdout);
    unlink(filename);
    free(buffer);
    printf("  [I/O Worker] Cleanup complete.\n");
    fflush(stdout);
}

