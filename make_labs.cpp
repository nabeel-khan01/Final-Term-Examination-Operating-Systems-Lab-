#include <iostream>
#include <string>
#include <sys/stat.h>
#include <cerrno>
#include <cstring>

using namespace std;

int main() {
    int n;

    cout << "Enter number of lab sessions (1 to 5): ";
    if (!(cin >> n)) {
        cerr << "Invalid input. Please enter an integer." << endl;
        return 1;
    }

    if (n < 1 || n > 5) {
        cerr << "Please enter a number between 1 and 5." << endl;
        return 1;
    }

    for (int i = 1; i <= n; ++i) {
        string dirName = "lab" + to_string(i);

        if (mkdir(dirName.c_str(), 0777) == -1) {
            if (errno == EEXIST) {
                cerr << "Directory already exists: " << dirName << endl;
            } else {
                cerr << "Failed to create " << dirName << ": " << strerror(errno) << endl;
                return 1;
            }
        } else {
            cout << "Created " << dirName << endl;
        }
    }

    cout << "All lab folders created successfully." << endl;
    return 0;
}
