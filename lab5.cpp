#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <ctime>      // Стандартна бібліотека часу С

using namespace std;

mutex cout_mutex;

// Функція затримки без Sleep і без chrono
// Це так званий "Busy wait" - процесор працює в циклі, перевіряючи час
void simple_sleep(int seconds) {
    time_t start_time = time(NULL);
    // Чекаємо поки поточний час не стане більшим за час старту + затримка
    while (time(NULL) < start_time + seconds) {
        // Просто крутимося в циклі
        // Можна додати std::this_thread::yield(), щоб трохи розвантажити процесор,
        // але це вимагає <thread>, який у нас є.
        std::this_thread::yield();
    }
}

// Універсальна функція роботи
void process(string name, int delay_sec) {
    // Використовуємо наш таймер
    simple_sleep(delay_sec);

    lock_guard<mutex> lock(cout_mutex);
    cout << name << " completed (" << delay_sec << "s)" << endl;
}

// Потік для гілки C (A4 -> A3 -> C)
void thread_branch_C() {
    process("A4", 1);
    process("A3", 7);
    process("C", 1);
}

// Потік для задачі A2
void thread_task_A2() {
    process("A2", 7);
}

void work() {
    time_t start_time = time(NULL);

    {
        lock_guard<mutex> lock(cout_mutex);
        cout << "Start computations..." << endl;
    }

    // --- ЗАПУСК ПОТОКІВ ---

    // 1. Потік для гілки C
    thread t_branch_C(thread_branch_C);

    // 2. Потік для A2
    thread t_A2(thread_task_A2);

    // --- ГОЛОВНИЙ ПОТІК ---

    // 3. A1
    process("A1", 1);

    // 4. Чекаємо A2 перед запуском B
    if (t_A2.joinable()) {
        t_A2.join();
    }

    // Тепер можна B
    process("B", 1);

    // 5. D
    process("D", 1);

    // 6. Чекаємо завершення гілки C
    if (t_branch_C.joinable()) {
        t_branch_C.join();
    }

    // --- ЗАВЕРШЕННЯ ---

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