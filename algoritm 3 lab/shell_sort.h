#pragma once

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Вывод массива
inline void PrintArr(const vector<int>& a)
{
    for (size_t i = 0; i < a.size(); ++i)
    {
        cout << a[i] << " ";
    }
    cout << "\n";
}

// Проверка на упорядоченность
inline bool Sorted(const vector<int>& a)
{
    for (size_t i = 1; i < a.size(); ++i)
    {
        if (a[i - 1] > a[i])
        {
            return false;
        }
    }
    return true;
}

// Сортировка Шелла (принимает готовый вектор промежутков)
inline void ShellSort(vector<int>& a, const vector<int>& h)
{
    int n = (int)a.size();

    // Проходим по всем промежуткам из вектора h
    for (size_t i = 0; i < h.size(); ++i)
    {
        int s = h[i];

        // Сортировка вставками с шагом s
        for (int b = 0; b < s; ++b)
        {
            int j = b + s;

            while (j < n)
            {
                int x = a[j];
                int k = j - s;

                while (k >= 0 && a[k] > x)
                {
                    a[k + s] = a[k];
                    k = k - s;
                }

                a[k + s] = x;
                j = j + s;
            }
        }
    }
}

// 1. Классическая последовательность Шелла (n/2, n/4, ..., 1)
inline vector<int> GetShell(int n)
{
    vector<int> h;
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        h.push_back(gap);
    }
    if (h.empty() || h.back() != 1)
    {
        h.push_back(1);
    }
    return h;
}

// 2. Последовательность Кнута (1, 4, 13, 40, ...)
inline vector<int> GetKnuth(int n)
{
    vector<int> h;
    int gap = 1;
    while (gap < n)
    {
        h.push_back(gap);
        gap = 3 * gap + 1;
    }
    reverse(h.begin(), h.end());
    return h;
}

// 3. Последовательность Сэджвика (1, 5, 19, 41, 109, ...)
inline vector<int> GetSedgewick(int n)
{
    vector<int> h;
    int j = 0;

    while (true)
    {
        int gap = 0;

        // Формула Сэджвика:
        // Для четных j: 9 * 2^j - 9 * 2^(j/2) + 1
        // Для нечетных j: 8 * 2^j - 6 * 2^((j+1)/2) + 1
        if (j % 2 == 0)
        {
            gap = 9 * (1 << j) - 9 * (1 << (j / 2)) + 1;
        }
        else
        {
            gap = 8 * (1 << j) - 6 * (1 << ((j + 1) / 2)) + 1;
        }

        if (gap >= n)
        {
            break;
        }

        h.push_back(gap);
        j++;
    }

    if (h.empty())
    {
        h.push_back(1);
    }
    else
    {
        reverse(h.begin(), h.end());
    }
    return h;
}