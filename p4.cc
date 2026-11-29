#ifndef P4_CC
#define P4_CC

#include <cstddef>
#include <utility>

template <class T>
class UniquePtr {
public:
    using element_type = T;
    using pointer = T *;

    UniquePtr() noexcept : ptr_(nullptr) {}

    explicit UniquePtr(pointer p) noexcept : ptr_(p) {}

    UniquePtr(const UniquePtr &) = delete;

    UniquePtr &operator=(const UniquePtr &) = delete;

    UniquePtr(UniquePtr &&other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    UniquePtr &operator=(UniquePtr &&other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    ~UniquePtr() {
        delete ptr_;
    }

    T &operator*() noexcept {
        return *ptr_;
    }

    const T &operator*() const noexcept {
        return *ptr_;
    }

    T *operator->() noexcept {
        return ptr_;
    }

    const T *operator->() const noexcept {
        return ptr_;
    }

    explicit operator bool() const noexcept {
        return ptr_ != nullptr;
    }

    T *get() const noexcept {
        return ptr_;
    }

    void reset(T *p = nullptr) noexcept {
        if (ptr_ != p) {
            delete ptr_;
            ptr_ = p;
        }
    }

    T *release() noexcept {
        T *old = ptr_;
        ptr_ = nullptr;
        return old;
    }

private:
    T *ptr_;
};

template <class T>
class SharedPtr {
public:
    using element_type = T;
    using pointer = T *;

    SharedPtr() noexcept : ptr_(nullptr), count_(nullptr) {}

    explicit SharedPtr(pointer p) : ptr_(p), count_(new std::size_t(1)) {
        if (p == nullptr) {
            delete count_;
            count_ = nullptr;
        }
    }

    SharedPtr(const SharedPtr &other) noexcept : ptr_(other.ptr_), count_(other.count_) {
        if (count_ != nullptr) {
            ++(*count_);
        }
    }

    SharedPtr(SharedPtr &&other) noexcept : ptr_(other.ptr_), count_(other.count_) {
        other.ptr_ = nullptr;
        other.count_ = nullptr;
    }

    SharedPtr &operator=(const SharedPtr &other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            count_ = other.count_;
            if (count_ != nullptr) {
                ++(*count_);
            }
        }
        return *this;
    }

    SharedPtr &operator=(SharedPtr &&other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            count_ = other.count_;
            other.ptr_ = nullptr;
            other.count_ = nullptr;
        }
        return *this;
    }

    ~SharedPtr() {
        release();
    }

    T &operator*() const noexcept {
        return *ptr_;
    }

    T *operator->() const noexcept {
        return ptr_;
    }

    explicit operator bool() const noexcept {
        return ptr_ != nullptr;
    }

    T *get() const noexcept {
        return ptr_;
    }

    std::size_t use_count() const noexcept {
        return count_ == nullptr ? 0 : *count_;
    }

    void reset(pointer p = nullptr) noexcept {
        if (ptr_ == p) {
            return;
        }
        release();
        if (p != nullptr) {
            ptr_ = p;
            count_ = new std::size_t(1);
        }
    }

    T *release() noexcept {
        T *old = ptr_;
        if (count_ != nullptr) {
            --(*count_);
            if (*count_ == 0) {
                delete ptr_;
                delete count_;
            }
        }
        ptr_ = nullptr;
        count_ = nullptr;
        return old;
    }

private:
    void release() noexcept {
        if (count_ != nullptr) {
            --(*count_);
            if (*count_ == 0) {
                delete ptr_;
                delete count_;
            }
            count_ = nullptr;
        }
        ptr_ = nullptr;
    }

    T *ptr_;
    std::size_t *count_;
};

#endif