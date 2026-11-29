#pragma once
#include <stdexcept>
#include <algorithm>

class Dynarray {
private:
    int* data;
    int sz;

public:
    Dynarray() : data(nullptr), sz(0) {}

    explicit Dynarray(int n) {
        if (n < 0) throw std::invalid_argument("negative size");
        sz = n;
        data = (n > 0) ? new int[n]() : nullptr;
    }

    Dynarray(const int* arr, int n) {
        if (n < 0) throw std::invalid_argument("negative size");
        sz = n;
        data = (n > 0) ? new int[n] : nullptr;
        for (int i = 0; i < n; ++i) data[i] = arr[i];
    }

    Dynarray(const Dynarray& other) {
        sz = other.sz;
        data = (sz > 0) ? new int[sz] : nullptr;
        for (int i = 0; i < sz; ++i) data[i] = other.data[i];
    }

    ~Dynarray() {
        delete[] data;
    }

    Dynarray& operator=(const Dynarray& other) {
        if (this == &other) return *this;
        delete[] data;
        sz = other.sz;
        data = (sz > 0) ? new int[sz] : nullptr;
        for (int i = 0; i < sz; ++i) data[i] = other.data[i];
        return *this;
    }

    int size() const { return sz; }

    void push_back(int val) {
        int* nd = new int[sz + 1];
        for (int i = 0; i < sz; ++i) nd[i] = data[i];
        nd[sz] = val;
        delete[] data;
        data = nd;
        ++sz;
    }

    void pop_back() {
        if (sz == 0) return;
        int* nd = new int[sz - 1];
        for (int i = 0; i < sz - 1; ++i) nd[i] = data[i];
        delete[] data;
        data = nd;
        --sz;
    }

    void resize(int new_size) {
        if (new_size < 0) throw std::invalid_argument("negative size");
        if (new_size == sz) return;
        int* nd = (new_size > 0) ? new int[new_size]() : nullptr;
        int keep = std::min(sz, new_size);
        for (int i = 0; i < keep; ++i) nd[i] = data[i];
        delete[] data;
        data = nd;
        sz = new_size;
    }

    void clear() {
        delete[] data;
        data = nullptr;
        sz = 0;
    }

    int& at(int index) {
        if (index < 0 || index >= sz) throw std::out_of_range("index out of range");
        return data[index];
    }

    const int& at(int index) const {
        if (index < 0 || index >= sz) throw std::out_of_range("index out of range");
        return data[index];
    }

    int& operator[](int index) { return data[index]; }

    const int& operator[](int index) const { return data[index]; }
};