#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <ctime>

using namespace std;

mutex cout_mutex;

void simple_sleep(int seconds) {
    time_t start_time = time(NULL);
    while (time(NULL) < start_time + seconds) {
        std::this_thread::yield();
    }
}

void process(string name, int delay_sec) {
    simple_sleep(delay_sec);

    lock_guard<mutex> lock(cout_mutex);
    cout << name << " completed (" << delay_sec << "s)" << endl;
}

void thread_branch_C() {
    process("A4", 1);
    process("A3", 7);
    process("C", 1);
}

void thread_task_A2() {
    process("A2", 7);
}

void work() {
    time_t start_time = time(NULL);

    {
        lock_guard<mutex> lock(cout_mutex);
        cout << "Start computations..." << endl;
    }

    thread t_branch_C(thread_branch_C);
    thread t_A2(thread_task_A2);

    process("A1", 1);

    if (t_A2.joinable()) {
        t_A2.join();
    }

    process("B", 1);
    process("D", 1);

    if (t_branch_C.joinable()) {
        t_branch_C.join();
    }

    time_t end_time = time(NULL);
    double seconds = difftime(end_time, start_time);

    {
        lock_guard<mutex> lock(cout_mutex);
        cout << "\n---------------------" << endl;
        cout << "Work is done!" << endl;
        cout << "Total execution time: " << seconds << " seconds." << endl;
    }
}

int main() {
    work();
    return 0;
}