#ifndef P2_CC
#define P2_CC

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <new>
#include <stdexcept>
#include <utility>

class Dynarray {
public:
    Dynarray() noexcept : data_(nullptr), size_(0) {}

    explicit Dynarray(std::size_t n) : data_(nullptr), size_(0) {
        if (n > 0) {
            data_ = new int[n]();
            size_ = n;
        }
    }

    Dynarray(std::size_t n, int x) : data_(nullptr), size_(0) {
        if (n > 0) {
            data_ = new int[n];
            for (std::size_t i = 0; i < n; ++i) {
                data_[i] = x;
            }
            size_ = n;
        }
    }

    Dynarray(const int *begin, const int *end) : data_(nullptr), size_(0) {
        if (begin != nullptr && end != nullptr && end > begin) {
            std::size_t n = static_cast<std::size_t>(end - begin);
            data_ = new int[n];
            for (std::size_t i = 0; i < n; ++i) {
                data_[i] = begin[i];
            }
            size_ = n;
        }
    }

    Dynarray(const Dynarray &other) : data_(nullptr), size_(0) {
        if (other.size_ > 0) {
            data_ = new int[other.size_];
            for (std::size_t i = 0; i < other.size_; ++i) {
                data_[i] = other.data_[i];
            }
            size_ = other.size_;
        }
    }

    Dynarray(Dynarray &&other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    Dynarray &operator=(const Dynarray &other) {
        if (this != &other) {
            delete[] data_;
            data_ = nullptr;
            size_ = 0;
            if (other.size_ > 0) {
                data_ = new int[other.size_];
                for (std::size_t i = 0; i < other.size_; ++i) {
                    data_[i] = other.data_[i];
                }
                size_ = other.size_;
            }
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

    std::size_t size() const noexcept {
        return size_;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    int &at(std::size_t n) {
        if (n >= size_) {
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }

    const int &at(std::size_t n) const {
        if (n >= size_) {
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }

private:
    int *data_;
    std::size_t size_;
};

#endif