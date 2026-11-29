#ifndef P3_CC
#define P3_CC

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>
#include <utility>

class Dynarray {
public:
    using size_type = std::size_t;
    using value_type = int;
    using pointer = int *;
    using reference = int &;
    using const_pointer = const int *;
    using const_reference = const int &;

    Dynarray() noexcept : data_(nullptr), size_(0) {}

    explicit Dynarray(size_type n)
        : data_(n > 0 ? new value_type[n]() : nullptr), size_(n > 0 ? n : 0) {}

    Dynarray(size_type n, value_type x)
        : data_(n > 0 ? new value_type[n] : nullptr), size_(n > 0 ? n : 0) {
        std::fill_n(data_, size_, x);
    }

    Dynarray(const_pointer begin, const_pointer end)
        : data_((begin != nullptr && end != nullptr && end > begin)
                    ? new value_type[static_cast<size_type>(end - begin)]
                    : nullptr),
          size_((begin != nullptr && end != nullptr && end > begin)
                    ? static_cast<size_type>(end - begin)
                    : 0) {
        std::copy_n(begin, size_, data_);
    }

    Dynarray(const Dynarray &other)
        : data_(other.size_ > 0 ? new value_type[other.size_] : nullptr),
          size_(other.size_ > 0 ? other.size_ : 0) {
        std::copy_n(other.data_, size_, data_);
    }

    Dynarray(Dynarray &&other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    Dynarray &operator=(const Dynarray &other) {
        if (this != &other) {
            pointer new_data = nullptr;
            if (other.size_ > 0) {
                new_data = new value_type[other.size_];
                std::copy_n(other.data_, other.size_, new_data);
            }
            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
        }
        return *this;
    }

    Dynarray &operator=(Dynarray &&other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    ~Dynarray() {
        delete[] data_;
    }

    size_type size() const noexcept {
        return size_;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    reference at(size_type n) {
        if (n >= size_) {
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }

    const_reference at(size_type n) const {
        if (n >= size_) {
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }

    reference operator[](size_type n) {
        return data_[n];
    }

    const_reference operator[](size_type n) const {
        return data_[n];
    }

    friend bool operator<(const Dynarray &a, const Dynarray &b) {
        return std::lexicographical_compare(a.data_, a.data_ + a.size_, b.data_, b.data_ + b.size_);
    }

    friend bool operator==(const Dynarray &a, const Dynarray &b) {
        return a.size_ == b.size_ && std::equal(a.data_, a.data_ + a.size_, b.data_);
    }

    friend bool operator!=(const Dynarray &a, const Dynarray &b) {
        return !(a == b);
    }

    friend bool operator<=(const Dynarray &a, const Dynarray &b) {
        return !(b < a);
    }

    friend bool operator>(const Dynarray &a, const Dynarray &b) {
        return b < a;
    }

    friend bool operator>=(const Dynarray &a, const Dynarray &b) {
        return !(a < b);
    }

    friend std::ostream &operator<<(std::ostream &os, const Dynarray &a) {
        os << '[';
        bool first = true;
        for (size_type i = 0; i < a.size_; ++i) {
            if (!first) {
                os << ", ";
            }
            os << a.data_[i];
            first = false;
        }
        os << ']';
        return os;
    }

private:
    pointer data_;
    size_type size_;
};

#endif