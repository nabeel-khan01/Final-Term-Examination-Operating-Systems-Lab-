#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>

using namespace std;

int main() {
    const char* fifo = "msg_fifo";
    char buffer[100];

    // Create the named pipe. Remove a stale FIFO first if one exists.
    if (mkfifo(fifo, 0666) == -1) {
        perror("mkfifo");
        return 1;
    }

    cout << "FIFO created successfully." << endl;
    cout << "Waiting for message..." << endl;

    // Open FIFO for reading; this waits until a writer opens it.
    int fd = open(fifo, O_RDONLY);
    if (fd == -1) {
        perror("open");
        unlink(fifo);
        return 1;
    }

    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        cout << "Message received: " << buffer << endl;
    } else if (bytesRead == 0) {
        cout << "No message received." << endl;
    } else {
        perror("read");
    }

    if (close(fd) == -1) {
        perror("close");
    }

    if (unlink(fifo) == -1) {
        perror("unlink");
        return 1;
    }

    cout << "FIFO closed and removed." << endl;
    return (bytesRead < 0) ? 1 : 0;
}
