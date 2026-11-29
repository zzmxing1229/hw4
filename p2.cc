#pragma once
#include <stdexcept>
#include <algorithm>
#include <cstddef>

class Dynarray {
private:
    int* data;
    std::size_t sz;

public:
    Dynarray() : data(nullptr), sz(0) {}

    Dynarray(std::size_t n, int x) : sz(n), data(new int[n]) {
        for (std::size_t i = 0; i < n; ++i) data[i] = x;
    }

    Dynarray(const int* begin, const int* end) : sz(end - begin), data(new int[end - begin]) {
        for (std::size_t i = 0; i < sz; ++i) data[i] = begin[i];
    }

    Dynarray(const Dynarray& other) : sz(other.sz), data(new int[other.sz]) {
        for (std::size_t i = 0; i < sz; ++i) data[i] = other.data[i];
    }

    Dynarray(Dynarray&& other) noexcept : data(other.data), sz(other.sz) {
        other.data = nullptr;
        other.sz = 0;
    }

    ~Dynarray() {
        delete[] data;
    }

    Dynarray& operator=(const Dynarray& other) {
        if (this == &other) return *this;
        delete[] data;
        sz = other.sz;
        data = new int[sz];
        for (std::size_t i = 0; i < sz; ++i) data[i] = other.data[i];
        return *this;
    }

    Dynarray& operator=(Dynarray&& other) noexcept {
        if (this == &other) return *this;
        delete[] data;
        data = other.data;
        sz = other.sz;
        other.data = nullptr;
        other.sz = 0;
        return *this;
    }

    std::size_t size() const { return sz; }

    void push_back(int val) {
        int* nd = new int[sz + 1];
        for (std::size_t i = 0; i < sz; ++i) nd[i] = data[i];
        nd[sz] = val;
        delete[] data;
        data = nd;
        ++sz;
    }

    void pop_back() {
        if (sz == 0) return;
        int* nd = new int[sz - 1];
        for (std::size_t i = 0; i < sz - 1; ++i) nd[i] = data[i];
        delete[] data;
        data = nd;
        --sz;
    }

    void resize(std::size_t new_size) {
        if (new_size == sz) return;
        int* nd = new int[new_size]();
        std::size_t keep = std::min(sz, new_size);
        for (std::size_t i = 0; i < keep; ++i) nd[i] = data[i];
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
        if (index < 0 || index >= static_cast<int>(sz)) throw std::out_of_range("index out of range");
        return data[index];
    }

    const int& at(int index) const {
        if (index < 0 || index >= static_cast<int>(sz)) throw std::out_of_range("index out of range");
        return data[index];
    }

    int& operator[](int index) { return data[index]; }

    const int& operator[](int index) const { return data[index]; }
};