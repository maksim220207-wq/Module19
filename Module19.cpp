#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <algorithm>
#include <numeric>
#include <random>

const int ARRAY_SIZE = 100;

long long sum_result = 0;
int max_result = 0;
int min_result = 101;

std::mutex result_mutex;

void findSum(const std::vector<int>& arr) {
    long long local_sum = std::accumulate(arr.begin(), arr.end(), 0LL);

    std::lock_guard<std::mutex> lock(result_mutex);
    sum_result = local_sum;
    std::cout << "Thread 1: Sum calculation finished." << std::endl;
}

void findMax(const std::vector<int>& arr) {
    int local_max = *std::max_element(arr.begin(), arr.end());

    std::lock_guard<std::mutex> lock(result_mutex);
    max_result = local_max;
    std::cout << "Thread 2: Max calculation finished." << std::endl;
}

void findMin(const std::vector<int>& arr) {
    int local_min = *std::min_element(arr.begin(), arr.end());

    std::lock_guard<std::mutex> lock(result_mutex);
    min_result = local_min;
    std::cout << "Thread 3: Min calculation finished." << std::endl;
}

int main() {
    std::cout << " Parallel Array Operations Demo " << std::endl;

    std::vector<int> data(ARRAY_SIZE);
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(1, 100);

    std::cout << "Generating array of " << ARRAY_SIZE << " elements (1-100)..." << std::endl;
    for (int& val : data) {
        val = distribution(generator);
    }

    std::cout << "First 5 elements: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << data[i] << " ";
    }
    std::cout << "..." << std::endl;
   

    std::thread t1(findSum, std::ref(data));
    std::thread t2(findMax, std::ref(data));
    std::thread t3(findMin, std::ref(data));

    std::cout << "Main thread waiting for all worker threads to complete..." << std::endl;

    t1.join();
    t2.join();
    t3.join();

    
    std::cout << "All threads completed. Results:" << std::endl;
    std::cout << "Total Sum: " << sum_result << std::endl;
    std::cout << "Maximum Element: " << max_result << std::endl;
    std::cout << "Minimum Element: " << min_result << std::endl;
    

    return 0;
}