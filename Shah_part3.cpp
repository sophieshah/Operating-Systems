#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <algorithm>
#include <cstdlib>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 6) {
        return -1;
    }

    int nums[5];
    for (int i = 0; i < 5; i++) {
        nums[i] = stoi(argv[i + 1]);
    }
    int median;
    int pipe1[2], pipe2[2], pipe3[2], pipe4[2];
    pipe(pipe1);
    pipe(pipe2);
    pipe(pipe3);
    pipe(pipe4);

    int child1 = fork();
    if (child1 == 0) {
        close(pipe1[1]);
        read(pipe1[0], nums, sizeof(nums));
        close(pipe1[0]);
        sort(nums, nums + 5);

        close(pipe4[0]);
        write(pipe4[1], nums, sizeof(nums));
        close(pipe4[1]);

        close(pipe2[0]);
        write(pipe2[1], nums, sizeof(nums));
        close(pipe2[1]);

        exit(0);
    }

    int child2 = fork();
    if (child2 == 0) {
        close(pipe2[1]);
        read(pipe2[0], nums, sizeof(nums));
        close(pipe2[0]);

        median = nums[2];

        close(pipe3[0]);
        write(pipe3[1], &median, sizeof(median));
        close(pipe3[1]);

        exit(0);
    }

    close(pipe1[0]);
    write(pipe1[1], nums, sizeof(nums));
    close(pipe1[1]);

    wait(NULL);

    close(pipe4[1]);
    read(pipe4[0], nums, sizeof(nums));
    close(pipe4[0]);

    cout << "Sorted List: ";
    for (int i = 0; i < 5; i++) {
        cout << nums[i] << "  ";
    }
    cout << endl;
    wait(NULL);

    close(pipe3[1]);
    read(pipe3[0], &median, sizeof(median));
    close(pipe3[0]);
    cout << "Median: " << median << endl;

    return 0;
}
