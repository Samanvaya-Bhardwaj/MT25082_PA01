/*
 * MT25082 - Operating Systems Assignment
 * Part A - Program A: Process Creation using fork()
 * 
 * Purpose: Creates N child processes that execute worker functions
 *          based on command-line arguments (workload type and number of processes)
 * 
 * Author: MT25082
 * Date: January 21, 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

/* 
 * Worker function declarations
 * These functions are defined in a separate file and linked during compilation
 */
extern void cpu(void);  // CPU-intensive workload
extern void mem(void);  // Memory-intensive workload
extern void io(void);   // I/O-intensive workload

/* 
 * Function: display_usage
 * -----------------------
 * Displays proper usage of the program and exits
 */
void display_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <workload_type> [num_processes]\n", program_name);
    fprintf(stderr, "Workload types:\n");
    fprintf(stderr, "  cpu - CPU-intensive workload\n");
    fprintf(stderr, "  mem - Memory-intensive workload\n");
    fprintf(stderr, "  io  - I/O-intensive workload\n");
    fprintf(stderr, "\nnum_processes: Number of child processes to create (default: 2)\n");
    fprintf(stderr, "\nExamples:\n");
    fprintf(stderr, "  %s cpu     # Creates 2 processes\n", program_name);
    fprintf(stderr, "  %s cpu 5   # Creates 5 processes\n", program_name);
    exit(EXIT_FAILURE);
}

/* 
 * Function: select_worker
 * -----------------------
 * Returns function pointer to the appropriate worker based on argument
 * 
 * workload_type: String specifying the workload ("cpu", "mem", or "io")
 * Returns: Function pointer to the selected worker function
 */
void (*select_worker(const char *workload_type))(void) {
    if (strcmp(workload_type, "cpu") == 0) {
        return cpu;
    } else if (strcmp(workload_type, "mem") == 0) {
        return mem;
    } else if (strcmp(workload_type, "io") == 0) {
        return io;
    } else {
        return NULL;  // Invalid workload type
    }
}

/* 
 * Function: create_child_process
 * ------------------------------
 * Creates a child process that executes the worker function
 * 
 * worker: Function pointer to the worker function
 * child_num: Child process number (1 or 2) for identification
 * Returns: PID of created child process, or -1 on error
 */
pid_t create_child_process(void (*worker)(void), int child_num) {
    pid_t pid = fork();
    
    if (pid < 0) {
        // Fork failed
        perror("fork() failed");
        return -1;
        
    } else if (pid == 0) {
        // Child process code
        printf("[Child %d] PID: %d, Parent PID: %d\n", 
               child_num, getpid(), getppid());
        printf("[Child %d] Starting worker function...\n", child_num);
        
        // Execute the worker function
        worker();
        
        printf("[Child %d] Worker function completed. Exiting.\n", child_num);
        exit(EXIT_SUCCESS);  // Child must exit to avoid duplicating parent code
        
    } else {
        // Parent process code
        printf("[Parent] Created Child %d with PID: %d\n", child_num, pid);
        return pid;
    }
}

/* 
 * Function: wait_for_children
 * ---------------------------
 * Waits for all child processes to complete and reports their exit status
 * 
 * num_children: Number of children to wait for
 */
void wait_for_children(int num_children) {
    int status;
    pid_t child_pid;
    int children_completed = 0;
    
    printf("\n[Parent] Waiting for %d child processes to complete...\n", 
           num_children);
    
    while (children_completed < num_children) {
        // Wait for any child process
        child_pid = wait(&status);
        
        if (child_pid < 0) {
            perror("wait() failed");
            break;
        }
        
        children_completed++;
        
        // Check how the child terminated
        if (WIFEXITED(status)) {
            printf("[Parent] Child PID %d exited normally with status %d\n", 
                   child_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("[Parent] Child PID %d terminated by signal %d\n", 
                   child_pid, WTERMSIG(status));
        }
    }
    
    printf("[Parent] All children completed.\n");
}

/* 
 * Function: main
 * --------------
 * Entry point of the program
 * Creates N child processes that execute the selected worker function
 */
int main(int argc, char *argv[]) {
    printf("========================================\n");
    printf("MT25082 - Part A - Program A\n");
    printf("Process Creation using fork()\n");
    printf("========================================\n\n");
    
    // Validate command-line arguments
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Error: Invalid number of arguments\n\n");
        display_usage(argv[0]);
    }
    
    // Select the appropriate worker function
    void (*worker_func)(void) = select_worker(argv[1]);
    
    if (worker_func == NULL) {
        fprintf(stderr, "Error: Invalid workload type '%s'\n\n", argv[1]);
        display_usage(argv[0]);
    }
    
    // Get number of processes (default: 2)
    int num_processes = 2;
    if (argc == 3) {
        num_processes = atoi(argv[2]);
        if (num_processes < 1 || num_processes > 20) {
            fprintf(stderr, "Error: num_processes must be between 1 and 20\n\n");
            display_usage(argv[0]);
        }
    }
    
    printf("[Parent] PID: %d\n", getpid());
    printf("[Parent] Workload type: %s\n", argv[1]);
    printf("[Parent] Creating %d child processes...\n\n", num_processes);
    
    // Create N child processes
    pid_t *child_pids = malloc(num_processes * sizeof(pid_t));
    if (child_pids == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < num_processes; i++) {
        child_pids[i] = create_child_process(worker_func, i + 1);
        if (child_pids[i] < 0) {
            fprintf(stderr, "Error: Failed to create Child %d\n", i + 1);
            // Clean up: wait for already created children
            for (int j = 0; j < i; j++) {
                wait(NULL);
            }
            free(child_pids);
            exit(EXIT_FAILURE);
        }
    }
    
    // Parent waits for all children to complete
    wait_for_children(num_processes);
    
    free(child_pids);
    
    printf("\n[Parent] Program completed successfully.\n");
    printf("========================================\n");
    
    return EXIT_SUCCESS;
}
