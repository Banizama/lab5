#include <iostream>
#include <string>
#include <thread>
#include <future>
#include <chrono>
#include <mutex>

using namespace std;

mutex cout_mutex;

void process(const string& name, int duration_sec) {
    this_thread::sleep_for(chrono::seconds(duration_sec));

    lock_guard<mutex> lock(cout_mutex);
    cout << name << " completed (" << duration_sec << "s)" << endl;
}

void work() {
    {
        lock_guard<mutex> lock(cout_mutex);
        cout << "Start computations..." << endl;
    }

    auto start_time = chrono::high_resolution_clock::now();

    auto handle_C_branch = async(launch::async, []() {
        process("A4", 1);
        process("A3", 7);
        process("C", 1);
        });

    auto handle_A2 = async(launch::async, []() {
        process("A2", 7);
        });

    process("A1", 1);

    handle_A2.get();

    process("B", 1);
    process("D", 1);

    handle_C_branch.get();

    auto end_time = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end_time - start_time;

    lock_guard<mutex> lock(cout_mutex);
    cout << "\n---------------------" << endl;
    cout << "Work is done!" << endl;
    cout << "Total execution time: " << elapsed.count() << " seconds." << endl;
}

int main() {
    work();
    return 0;
}