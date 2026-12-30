#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstdio>

using namespace std;

int main() {

    char buffer[32];

    // Open source file for reading
    int source_fd = open("source.txt", O_RDONLY);

    if (source_fd == -1) {
        perror("Error opening source.txt");
        return 1;
    }

    // Create or overwrite backup.txt
    int backup_fd = open("backup.txt",
                         O_WRONLY | O_CREAT | O_TRUNC,
                         0644);

    if (backup_fd == -1) {
        perror("Error opening backup.txt");
        close(source_fd);
        return 1;
    }

    // Read and write file contents
    ssize_t bytesRead;

    while ((bytesRead = read(source_fd, buffer, sizeof(buffer))) > 0) {

        ssize_t totalWritten = 0;

        while (totalWritten < bytesRead) {
            ssize_t bytesWritten = write(
                backup_fd,
                buffer + totalWritten,
                bytesRead - totalWritten
            );

            if (bytesWritten == -1) {
                perror("Error writing to backup.txt");
                close(source_fd);
                close(backup_fd);
                return 1;
            }

            totalWritten += bytesWritten;
        }
    }

    if (bytesRead == -1) {
        perror("Error reading source.txt");
        close(source_fd);
        close(backup_fd);
        return 1;
    }

    // Close both files
    close(source_fd);
    close(backup_fd);

    cout << "File copied successfully!" << endl;

    return 0;
}
