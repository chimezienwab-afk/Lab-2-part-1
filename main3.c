#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

void child_process() {
    pid_t pid = getpid();
    
    // Seed the random number generator. 
    // We XOR with the process ID to ensure each child gets a unique seed,
    // otherwise they might generate the exact same random numbers if they start at the exact same second.
    srandom(time(NULL) ^ pid);

    // Random number of iterations: up to 30 (1 to 30)
    int iterations = random() % 30 + 1; 

    for (int i = 0; i < iterations; i++) {
        printf("Child Pid: %d is going to sleep!\n", pid);

        // Sleep for a random amount of time: up to 10 seconds (1 to 10)
        int sleep_time = random() % 10 + 1; 
        sleep(sleep_time);

        // Fetch the parent PID using getppid()
        pid_t ppid = getppid();
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", pid, ppid);
    }
    
    // Terminate the child process successfully once the loop is done
    exit(0);
}

int main() {
    pid_t pid1, pid2;
    int status;

    // Fork the first child process
    pid1 = fork();
    if (pid1 < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (pid1 == 0) {
        // This block is executed only by the first child
        child_process();
    }

    // Fork the second child process
    pid2 = fork();
    if (pid2 < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (pid2 == 0) {
        // This block is executed only by the second child
        child_process();
    }

    // This block is executed only by the parent process.
    // The parent must wait for both child processes to complete.
    pid_t completed_pid;
    for (int i = 0; i < 2; i++) {
        completed_pid = wait(&status);
        printf("Child Pid: %d has completed\n", completed_pid);
    }

    return 0;
}