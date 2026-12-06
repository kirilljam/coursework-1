#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>

using namespace std;

// Функция линейного поиска (Алгоритм А)
int linearSearch(const vector<int>& arr, int key)
{
    int n = arr.size();
    for (int i = 0; i < n; ++i)
    {
        if (arr[i] == key) return i;
    }
    return -1;
}

// Функция бинарного поиска (Алгоритм Б)
int binarySearch(const vector<int>& arr, int key)
{
    int low = 0;
    int high = arr.size() - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) return mid;
        else if (arr[mid] > key) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

int main() {
    vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000 };
    int runs = 1000;

    random_device rd;
    mt19937 gen(rd());

    cout << "Size\tLinear(ns)\tBinary(ns)\tStdBinary(ns)\tSort+Binary(ns)\n";
    long long totalChecksum = 0;

    for (int size : sizes) {
        long long totalLinear = 0;
        long long totalBinary = 0;
        long long totalStdBinary = 0;
        long long totalSortBinary = 0;

        // Создаем и заполняем массив
        vector<int> baseArr(size);
        for (int i = 0; i < size; ++i) {
            baseArr[i] = (gen() % (size * 10)) + 1;
        }

        // Сохраняем неотсортированную копию для замера Sort + Binary
        vector<int> unsortedArr = baseArr;

        sort(baseArr.begin(), baseArr.end());

        for (int r = 0; r < runs; ++r) {
            int key = (gen() % (size * 10)) + 1;

            // Тестирование линейного поиска
            chrono::high_resolution_clock::time_point t1 = chrono::high_resolution_clock::now();
            int res1 = linearSearch(baseArr, key);
            chrono::high_resolution_clock::time_point t2 = chrono::high_resolution_clock::now();
            totalLinear += chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();

            // Тестирование бинарного поиска
            chrono::high_resolution_clock::time_point t3 = chrono::high_resolution_clock::now();
            int res2 = binarySearch(baseArr, key);
            chrono::high_resolution_clock::time_point t4 = chrono::high_resolution_clock::now();
            totalBinary += chrono::duration_cast<chrono::nanoseconds>(t4 - t3).count();

            // Тестирование встроенного binary_search
            chrono::high_resolution_clock::time_point t5 = chrono::high_resolution_clock::now();
            bool res3 = binary_search(baseArr.begin(), baseArr.end(), key);
            chrono::high_resolution_clock::time_point t6 = chrono::high_resolution_clock::now();
            totalStdBinary += chrono::duration_cast<chrono::nanoseconds>(t6 - t5).count();

            // Тестирование сортировки + бинарного поиска
            vector<int> tempArr = unsortedArr;
            chrono::high_resolution_clock::time_point t7 = chrono::high_resolution_clock::now();
            sort(tempArr.begin(), tempArr.end());
            int res4 = binarySearch(tempArr, key);
            chrono::high_resolution_clock::time_point t8 = chrono::high_resolution_clock::now();
            totalSortBinary += chrono::duration_cast<chrono::nanoseconds>(t8 - t7).count();

            totalChecksum += res1 + res2 + res3 + res4;
        }

        cout << size << "\t" << totalLinear / runs << "\t\t" << totalBinary / runs << "\t\t" << totalStdBinary / runs << "\t\t" << totalSortBinary / runs << "\n";
    }

    cout << "Checksum: " << totalChecksum << "\n";
    return 0;
}
