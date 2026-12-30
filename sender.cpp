#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>

using namespace std;

int main() {
    const char* fifo = "msg_fifo";
    const char* message = "Hello OS";

    // Open the existing FIFO for writing.
    int fd = open(fifo, O_WRONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    size_t length = strlen(message);
    ssize_t bytesWritten = write(fd, message, length);

    if (bytesWritten == -1) {
        perror("write");
        close(fd);
        return 1;
    }

    if (static_cast<size_t>(bytesWritten) != length) {
        cerr << "Incomplete message written." << endl;
        close(fd);
        return 1;
    }

    cout << "Message sent: " << message << endl;

    if (close(fd) == -1) {
        perror("close");
        return 1;
    }

    cout << "FIFO closed successfully." << endl;
    return 0;
}
