#pragma once
#include <iostream>
#include "uarray.H"
#include "macros.H"

namespace minifoam
{
//fwd declaration
template<typename T> class array;

//template<typename T>
//std::ostream& operator<<(std::ostream& os, const array<T>& v);

template <typename T>
class array
: public uarray<T>
{
private:
    void do_alloc();
    void clear();

public:


    //constructor
    array();

    array(int n);

    array(int n, const T value);

    //copy constructor
    array(const array<T>& arr);

    //desctructor
    ~array();

    //member function
    void fill(const T& value);

    void resize(const int n);

    //memeber operators
    inline void operator= (const T& value);

    inline void operator= (const array<T>& arr);

};

template<typename T>
array<T>::array()
: uarray<T>()
{};

template<typename T>
array<T>::array(int n)
: uarray<T>(nullptr,n)
{
    do_alloc();
};

template<typename T>
array<T>::array(int n, const T value)
: uarray<T>(nullptr,n)
{
    do_alloc();
    fill(value);
};

template<typename T>
array<T>::array(const array<T>& arr)
: uarray<T>(nullptr,arr.size())
{
    std::cout<<"my copy constructor"<<std::endl;
    this->v_ = new T[this->n_];

    std::copy(arr.cbegin(),arr.cend(),this->begin());
}

template<typename T>
array<T>::~array()
{
    clear();
};

template<typename T>
void array<T>::do_alloc()
{
    if(!this->v_ && this->n_>0)
        this->v_ = new T[this->n_];
}

template<typename T>
void array<T>::clear()
{
    if(this->v_)
    {
        delete[] this->v_;
        this->v_ = nullptr;
        this->n_ = 0;
    }
}

template<typename T>
void array<T>::fill(const T& value)
{
    if (this->v_)
    {
        forAll(this->n_,i)
        {
            this->v_[i] = value;
        }
    }

}

template<typename T>
void array<T>::resize(const int n)
{
    if( n == this->n_) return;

    if (this->n_ > 0)
    {
        const int overlap = min(this->n_, n);

        if (overlap > 0)
        {
            // Recover overlapping content when resizing
            T* old = this->v_;
            this->n_ = n;
            this->v_ = new T[n];

            // Can dispatch with
            // - std::execution::parallel_unsequenced_policy
            // - std::execution::unsequenced_policy
            std::move(old, (old + overlap), this->v_);

            delete[] old;
        }
        else
        {
            // No overlapping content
            delete[] this->v_;
            this->n_ = n;
            this->v_ = new T[n];
        }
    }

}

//member operator
template<typename T>
inline void array<T>::operator=(const T& value)
{
    fill(value);
}

template<typename T>
inline void array<T>::operator=(const array<T>& arr)
{
    std::cout<<"my copy operator"<<std::endl;
    if (this == &arr)
    {
        return; // self-assignemnet is a no-op
    }

    clear();
    this->n_ = arr.size();
    do_alloc();
    std::copy(arr.cbegin(),arr.cend(),this->v_); 
}

} //end namespace minifoam

// stream operator
template<typename T>
std::ostream& operator<<(std::ostream& os, const minifoam::array<T>& v)
{
    forAll(v.size(),i)
    {
        os<< v[i] << " ";
    }
    return os;
}
