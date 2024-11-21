#pragma once

namespace minifoam
{


template<typename T>
class uarray
{
protected:
    //array size
    int n_;

    //ptr to underlying data
    T* v_;


public:

    typedef T* iterator;
    typedef const T* const_iterator;


    inline constexpr uarray() noexcept;
    inline uarray(T* ptr, const int n);
    ~uarray()=default;

    //member functions
    inline int size() const { return n_;};

    //member operator
    inline T& operator[](const int i);
    inline const T& operator[](const int i) const;

    // iterators
    inline iterator begin() noexcept;
    inline iterator end() noexcept;

    inline const_iterator cbegin() const noexcept;
    inline const_iterator cend() const noexcept;
};

template<typename T>
inline  constexpr uarray<T>::uarray() noexcept
: n_(0), v_(nullptr)
{}

template<typename T>
inline uarray<T>::uarray(T* ptr, const int n)
: n_(n),v_(ptr)
{}

template<typename T>
inline T& uarray<T>::operator[](const int i)
{
    return v_[i];
}

template<typename T>
inline const T& uarray<T>::operator[](const int i) const
{
    return v_[i];
}


template<typename T>
inline typename uarray<T>::iterator 
uarray<T>::begin() noexcept
{
    return v_;
};

template<typename T>
inline typename uarray<T>::const_iterator 
uarray<T>::cbegin() const noexcept
{
    return v_;
}

template<typename T>
inline typename uarray<T>::iterator 
uarray<T>::end() noexcept
{
    return (v_ + n_);
};

template<typename T>
inline typename uarray<T>::const_iterator 
uarray<T>::cend() const noexcept
{
    return (v_ + n_);
};


} // namespace minifoam
