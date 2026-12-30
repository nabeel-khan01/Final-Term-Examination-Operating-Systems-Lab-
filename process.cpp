#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main() {
    // Create a child process
    pid_t pid = fork();

    if (pid < 0) {
        // fork() failed
        perror("fork");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        cout << "Child Process ID: " << getpid() << endl;
        exit(0);
    }
    else {
        // Parent process waits for the child to finish
        if (wait(NULL) == -1) {
            perror("wait");
            return 1;
        }

        cout << "Parent Process ID: " << getpid() << endl;
        cout << "Child completed" << endl;
    }

    return 0;
}
