#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

mutex fork1, fork2, fork3, fork4, fork5;

void philosopher1() {
    while (true) {
        cout << "Philosopher 1 is thinking\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork1.lock();
        fork2.lock();

        cout << "Philosopher 1 is eating\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork2.unlock();
        fork1.unlock();
    }
}

void philosopher2() {
    while (true) {
        cout << "Philosopher 2 is thinking\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork2.lock();
        fork3.lock();

        cout << "Philosopher 2 is eating\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork3.unlock();
        fork2.unlock();
    }
}

void philosopher3() {
    while (true) {
        cout << "Philosopher 3 is thinking\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork3.lock();
        fork4.lock();

        cout << "Philosopher 3 is eating\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork4.unlock();
        fork3.unlock();
    }
}

void philosopher4() {
    while (true) {
        cout << "Philosopher 4 is thinking\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork4.lock();
        fork5.lock();

        cout << "Philosopher 4 is eating\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork5.unlock();
        fork4.unlock();
    }
}

// Last philosopher picks forks in reverse order (deadlock prevention)
void philosopher5() {
    while (true) {
        cout << "Philosopher 5 is thinking\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork1.lock();
        fork5.lock();

        cout << "Philosopher 5 is eating\n";
        this_thread::sleep_for(chrono::seconds(1));

        fork5.unlock();
        fork1.unlock();
    }
}

int main() {
    thread p1(philosopher1);
    thread p2(philosopher2);
    thread p3(philosopher3);
    thread p4(philosopher4);
    thread p5(philosopher5);

    p1.join();
    p2.join();
    p3.join();
    p4.join();
    p5.join();

    return 0;
}
