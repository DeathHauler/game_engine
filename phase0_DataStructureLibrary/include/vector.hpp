//
// Created by bhava on 6/12/2026.
//

//
#pragma once
#define growth_factor 2
#include <iostream>

template<typename T> class vector
{
    T *ptr_;
    size_t size_;
    size_t capacity_;

    // Meant for push_back only. Make Changes if you want to use for Other Methods
    void resize()
    {
        if (capacity_==0)
            capacity_ = 1;
        else
            capacity_ *= growth_factor;
        T *temp = new T[capacity_];
        for (size_t i = 0; i < size_; i++)
            temp[i] = ptr_[i];
        delete[] ptr_;
        ptr_ = temp;
    }
    public:
    vector()
    {
        ptr_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }
    explicit vector(const size_t new_size) : vector()
    {
        size_ = new_size;
        while (capacity_ <size_) capacity_ *= growth_factor;
        ptr_ = new T[capacity_];
    }
    vector(size_t new_size, const T& value) : vector(new_size)
    {
        for (size_t i = 0; i < size_; i++)
            ptr_[i] = value;
    }
    vector(const vector &v) : vector()
    {
        size_ = v.size_;
        capacity_ = v.capacity_;
        ptr_ = new T[capacity_];
        for (size_t i = 0; i < size_; i++)
        {
            ptr_[i] = v[i];
        }
    }

    ~vector()
    {
        delete[] ptr_;
    }

    T& operator[] (int index)
    {
        return ptr_[index];
    }

    const T& operator[](int index) const
    {
        return ptr_[index];
    }

    vector& operator=(const vector& other)
    {
        if (this == &other)
            return *this;

        delete[] ptr_;

        size_ = other.size_;
        capacity_ = other.capacity_;

        ptr_ = new T[capacity_];

        for (size_t i = 0; i < size_; ++i)
        {
            ptr_[i] = other.ptr_[i];
        }

        return *this;
    }


    T* content ()
    {
        return ptr_;
    }


    size_t size() const
    {
        return size_;
    }

    size_t capacity() const
    {
        return capacity_;
    }

    void push_back(const T& value)
    {

        if (size_ >= capacity_)
            resize();
        size_++;
        ptr_[size_-1]=value;
    }

    void pop_back()
    {
        if (size_ == 0)
        {
            std::cerr<<"vector is empty"<<std::endl;
            return;
        }
        --size_;
    }

    void shrink_to_fit()
    {
        T *temp = new T[size_];
        for (size_t i = 0; i < size_; i++)
            temp[i] = ptr_[i];
        delete[] ptr_;
        ptr_ = temp;
        capacity_ = size_;
    }








};



