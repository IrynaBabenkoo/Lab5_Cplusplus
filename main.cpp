#include <iostream>
#include <syncstream>
#include <chrono>
#include <future>
#include <iomanip>
#include <thread>

using namespace std;
using namespace std::chrono;

void performTask(const string& name, int duration) {
    this_thread::sleep_for(chrono::seconds(duration));
    osyncstream(cout) << name << endl;
}

void slow(const string& name) { performTask(name, 7); }
void quick(const string& name) { performTask(name, 1); }

void work() {
    auto total_start = steady_clock::now();

    promise<void> pA1, pB1, pA2, pB2, pC1, pC2, pD;
    future<void> fA1 = pA1.get_future(),
        fB1 = pB1.get_future(),
        fA2 = pA2.get_future(),
        fB2 = pB2.get_future(),
        fC1 = pC1.get_future(),
        fC2 = pC2.get_future(),
        fD = pD.get_future();

    future<void> taskA1 = async(launch::async, [&pA1] {
        slow("A1");
        pA1.set_value();
        });

    future<void> taskA2 = async(launch::async, [&pA2] {
        quick("A2");
        pA2.set_value();
        });

    future<void> taskB1 = async(launch::async, [&pB1, &fA1] {
        fA1.wait();
        slow("B1");
        pB1.set_value();
        });

    future<void> taskC1 = async(launch::async, [&pC1, &fA1] {
        fA1.wait();
        quick("C1");
        pC1.set_value();
        });

    future<void> taskB2 = async(launch::async, [&pB2, &fA2] {
        fA2.wait();
        quick("B2");
        pB2.set_value();
        });

    future<void> taskC2 = async(launch::async, [&pC2, &fA2] {
        fA2.wait();
        quick("C2");
        pC2.set_value();
        });

    future<void> taskD = async(launch::async, [&pD, &fB1, &fB2] {
        fB1.wait();
        fB2.wait();
        quick("D");
        pD.set_value();
        });

    taskA1.wait();
    taskA2.wait();
    taskB1.wait();
    taskC1.wait();
    taskB2.wait();
    taskC2.wait();
    taskD.wait();

    auto total_end = steady_clock::now();
    auto duration = duration_cast<milliseconds>(total_end - total_start).count();

    osyncstream(cout) << "\nWork is done!" << endl;
    cout << "Total execution time: " << fixed << setprecision(2)
        << (double)duration / 1000.0 << " seconds" << endl;
}

int main() {
    work();
    return 0;
}