#include <iostream>
#include <cstdlib> // for system
#include <chrono>  // for high-resolution timing
#include <string>  // for std::string
#include <thread>  // for std::this_thread::sleep_for (for demonstration of delay, optional)
using namespace std;
using namespace std::chrono;
int main()
{
    // The command to be executed
    string command = "nearest.exe < nearest.in > nearest.out";
    // Record the start time
    auto start = high_resolution_clock::now();
    // Execute the command
    int result = system(command.c_str());
    // Record the end time
    auto end = high_resolution_clock::now();
    // Calculate the duration
    auto duration = duration_cast<milliseconds>(end - start).count();
    // Output the result
    cout << "Command executed with exit code: " << result << endl;
    cout << "Time taken: " << duration << " milliseconds" << endl;
    return 0;
}