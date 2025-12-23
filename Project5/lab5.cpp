//Сливець Ярослав Олегович      варіант 12
#include <iostream>
#include <string>
#include <thread>
#include <future>
#include <chrono>
#include <syncstream>

using namespace std;
using namespace chrono;

void compute(const string& name, int seconds)
{
    this_thread::sleep_for(seconds * 1s);
    osyncstream(cout) << name << endl;
}

void work()
{
    auto start = steady_clock::now();
    osyncstream(cout) << "Starting work (Variant 12)" << endl;

    auto fA1 = async(launch::async, compute, "A1", 7).share();

    auto fA2 = async(launch::async, compute, "A2", 1).share();

    auto fB1 = async(launch::async, [&]() {
        fA1.get();
        compute("B1", 7);
        });

    auto fC1 = async(launch::async, [&]() {
        fA1.get();
        compute("C1", 1);
        });

    auto fB2 = async(launch::async, [&]() {
        fA2.get();
        compute("B2", 1);
        });

    auto fC2 = async(launch::async, [&]() {
        fA2.get();
        compute("C2", 1);
        });

    auto fD = async(launch::async, [&]() {
        fB1.get();
        fB2.get();
        compute("D", 1);
        });

    fC1.get();
    fC2.get();
    fD.get();

    auto end = steady_clock::now();
    double seconds = duration<double>(end - start).count();

    osyncstream(cout)
        << "Work is done!" << endl
        << "Time: " << seconds << " seconds" << endl;
}

int main()
{
    work();
    return 0;
}
