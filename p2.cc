#ifndef P2_CC
#define P2_CC

#include <algorithm>
#include <cstddef>
#include <new>
#include <stdexcept>
#include <utility>

class Dynarray {
public:
    Dynarray() noexcept : data_(nullptr), size_(0) {}

    explicit Dynarray(std::size_t n)
        : data_(n > 0 ? new int[n]() : nullptr), size_(n > 0 ? n : 0) {}

    Dynarray(std::size_t n, int x)
        : data_(n > 0 ? new int[n] : nullptr), size_(n > 0 ? n : 0) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = x;
        }
    }

    Dynarray(const int *begin, const int *end)
        : data_((begin != nullptr && end != nullptr && end > begin)
                    ? new int[static_cast<std::size_t>(end - begin)]
                    : nullptr),
          size_((begin != nullptr && end != nullptr && end > begin)
                    ? static_cast<std::size_t>(end - begin)
                    : 0) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = begin[i];
        }
    }

    Dynarray(const Dynarray &other)
        : data_(other.size_ > 0 ? new int[other.size_] : nullptr),
          size_(other.size_ > 0 ? other.size_ : 0) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Dynarray(Dynarray &&other) noexcept
        : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    Dynarray &operator=(const Dynarray &other) {
        if (this != &other) {
            int *new_data = nullptr;
            if (other.size_ > 0) {
                new_data = new int[other.size_];
                for (std::size_t i = 0; i < other.size_; ++i) {
                    new_data[i] = other.data_[i];
                }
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