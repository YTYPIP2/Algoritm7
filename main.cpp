#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <stack>
#include <utility>
#include <vector>
using namespace std;

void quickSort(vector<int>& a) {
    if (a.size() < 2)
        return;
    // отрезки хранятся в стеке
    stack<pair<int, int>> ranges;
    ranges.push({0, static_cast<int>(a.size()) - 1});
    while (!ranges.empty()) {
        auto [left, right] = ranges.top();
        ranges.pop();
        int i = left, j = right;
        int pivot = a[left + (right - left) / 2];
        // указатели идут навстречу
        while (i <= j) {
            while (i <= right && a[i] < pivot)
                ++i;
            while (j >= left && a[j] > pivot)
                --j;
            if (i <= j) {
                swap(a[i], a[j]);
                ++i;
                --j;
            }
        }
        if (left < j)
            ranges.push({left, j});
        if (i < right)
            ranges.push({i, right});
    }
}

int main() {
    vector<int> sample = {4, 2, 4, -1, 3};
    quickSort(sample);
    cout << "Sorted:";
    for (int x : sample)
        cout << ' ' << x;
    cout << "\nSize Random Nearly Equal\n";
    mt19937 random(7);
    for (int n : {100, 1000, 10000}) {
        cout << n;
        for (int mode = 0; mode < 3; ++mode) {
            vector<int> a(n, 7);
            for (int i = 0; i < n; ++i) {
                if (mode == 0)
                    a[i] = static_cast<int>(random() % 10000);
                if (mode == 1)
                    a[i] = i;
            }
            if (mode == 1)
                swap(a[n / 2], a[n / 2 - 1]);
            auto expected = a;
            sort(expected.begin(), expected.end());
            auto start = chrono::steady_clock::now();
            quickSort(a);
            auto elapsed = chrono::steady_clock::now() - start;
            if (a != expected)
                return 1;
            cout << ' ' << chrono::duration_cast<chrono::microseconds>(elapsed).count() << "us";
        }
        cout << '\n';
    }
}
