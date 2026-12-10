#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MAX_ITERATIONS 30
#define MAX_SLEEP_SEC 10
#define NUM_CHILDREN 2

void run_child(int child_index) {
    /* Seed per child so both children do not produce identical sequences */
    unsigned int seed = (unsigned int)time(NULL) ^ (unsigned int)getpid() ^ (unsigned int)(child_index * 7919);
    srandom(seed);

    int iterations = (int)(random() % MAX_ITERATIONS) + 1;
    pid_t pid = getpid();
    pid_t ppid = getppid();

    for (int i = 0; i < iterations; i++) {
        printf("Child Pid: %d is going to sleep!\n", pid);
        fflush(stdout);

        unsigned int sleep_time = (unsigned int)(random() % MAX_SLEEP_SEC) + 1;
        sleep(sleep_time);

        ppid = getppid();
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", pid, ppid);
        fflush(stdout);
    }

    exit(0);
}

int main(void) {
    pid_t pid;

    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }
        if (pid == 0) {
            run_child(i);
        }
    }

    int status;
    pid_t completed_pid;
    while ((completed_pid = wait(&status)) > 0) {
        printf("Child Pid: %d has completed\n", completed_pid);
        fflush(stdout);
    }

    return 0;
}
