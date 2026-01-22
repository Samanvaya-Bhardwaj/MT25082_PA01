/*
 * MT25082 - Operating Systems Assignment
 * Part A - Program B: Thread Creation using pthread_create()
 * 
 * Purpose: Creates N threads that execute worker functions
 *          based on command-line arguments (workload type and number of threads)
 * 
 * Author: MT25082
 * Date: January 21, 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

/* 
 * Worker function declarations
 * These functions are defined in a separate file and linked during compilation
 */
extern void cpu(void);  // CPU-intensive workload
extern void mem(void);  // Memory-intensive workload
extern void io(void);   // I/O-intensive workload

/*
 * Structure to pass data to thread function
 * Contains thread ID and function pointer to worker
 */
typedef struct {
    int thread_id;              // Thread identifier (1 or 2)
    void (*worker_func)(void);  // Pointer to worker function to execute
} thread_data_t;

/* 
 * Function: display_usage
 * -----------------------
 * Displays proper usage of the program and exits
 */
void display_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <workload_type> [num_threads]\n", program_name);
    fprintf(stderr, "Workload types:\n");
    fprintf(stderr, "  cpu - CPU-intensive workload\n");
    fprintf(stderr, "  mem - Memory-intensive workload\n");
    fprintf(stderr, "  io  - I/O-intensive workload\n");
    fprintf(stderr, "\nnum_threads: Number of threads to create (default: 2)\n");
    fprintf(stderr, "\nExamples:\n");
    fprintf(stderr, "  %s cpu     # Creates 2 threads\n", program_name);
    fprintf(stderr, "  %s cpu 7   # Creates 7 threads\n", program_name);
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
 * Function: thread_function
 * -------------------------
 * Entry point for each thread
 * Executes the worker function assigned to this thread
 * 
 * arg: Pointer to thread_data_t structure containing thread info
 * Returns: NULL (standard for pthread functions)
 */
void* thread_function(void *arg) {
    // Cast the argument back to thread_data_t pointer
    thread_data_t *data = (thread_data_t *)arg;
    
    printf("[Thread %d] Started - Thread ID: %lu\n", 
           data->thread_id, pthread_self());
    printf("[Thread %d] Executing worker function...\n", data->thread_id);
    
    // Execute the worker function
    data->worker_func();
    
    printf("[Thread %d] Worker function completed. Exiting.\n", data->thread_id);
    
    // Thread returns NULL to indicate successful completion
    return NULL;
}

/* 
 * Function: create_threads
 * ------------------------
 * Creates the specified number of threads to execute worker function
 * 
 * worker: Function pointer to the worker function
 * threads: Array to store thread IDs
 * thread_data: Array to store thread data structures
 * num_threads: Number of threads to create
 * Returns: 0 on success, -1 on error
 */
int create_threads(void (*worker)(void), pthread_t *threads, 
                   thread_data_t *thread_data, int num_threads) {
    int rc;
    
    printf("\n[Main] Creating %d threads...\n\n", num_threads);
    
    for (int i = 0; i < num_threads; i++) {
        // Initialize thread data
        thread_data[i].thread_id = i + 1;
        thread_data[i].worker_func = worker;
        
        // Create thread
        rc = pthread_create(&threads[i], NULL, thread_function, 
                          (void *)&thread_data[i]);
        
        if (rc != 0) {
            fprintf(stderr, "[Main] ERROR: pthread_create() failed with code %d\n", rc);
            return -1;
        }
        
        printf("[Main] Created Thread %d\n", i + 1);
    }
    
    return 0;
}

/* 
 * Function: join_threads
 * ----------------------
 * Waits for all threads to complete execution
 * 
 * threads: Array of thread IDs
 * num_threads: Number of threads to join
 */
void join_threads(pthread_t *threads, int num_threads) {
    int rc;
    void *thread_return;
    
    printf("\n[Main] Waiting for %d threads to complete...\n", num_threads);
    
    for (int i = 0; i < num_threads; i++) {
        // Wait for thread to complete
        rc = pthread_join(threads[i], &thread_return);
        
        if (rc != 0) {
            fprintf(stderr, "[Main] ERROR: pthread_join() failed for Thread %d with code %d\n", 
                    i + 1, rc);
        } else {
            printf("[Main] Thread %d joined successfully\n", i + 1);
        }
    }
    
    printf("[Main] All threads completed.\n");
}

/* 
 * Function: main
 * --------------
 * Entry point of the program
 * Creates N threads that execute the selected worker function
 */
int main(int argc, char *argv[]) {
    printf("========================================\n");
    printf("MT25082 - Part A - Program B\n");
    printf("Thread Creation using pthread_create()\n");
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
    
    // Get number of threads (default: 2)
    int num_threads = 2;
    if (argc == 3) {
        num_threads = atoi(argv[2]);
        if (num_threads < 1 || num_threads > 20) {
            fprintf(stderr, "Error: num_threads must be between 1 and 20\n\n");
            display_usage(argv[0]);
        }
    }
    
    printf("[Main] Main Thread ID: %lu\n", pthread_self());
    printf("[Main] Workload type: %s\n", argv[1]);
    
    // Define arrays to store thread information
    pthread_t *threads = malloc(num_threads * sizeof(pthread_t));
    thread_data_t *thread_data = malloc(num_threads * sizeof(thread_data_t));
    
    if (threads == NULL || thread_data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        free(threads);
        free(thread_data);
        exit(EXIT_FAILURE);
    }
    
    // Create threads
    if (create_threads(worker_func, threads, thread_data, num_threads) != 0) {
        fprintf(stderr, "Error: Failed to create threads\n");
        free(threads);
        free(thread_data);
        exit(EXIT_FAILURE);
    }
    
    // Wait for all threads to complete
    join_threads(threads, num_threads);
    
    free(threads);
    free(thread_data);
    
    printf("\n[Main] Program completed successfully.\n");
    printf("========================================\n");
    
    return EXIT_SUCCESS;
}
