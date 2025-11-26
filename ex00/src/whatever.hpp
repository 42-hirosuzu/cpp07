#ifndef WHATEVER_HPP
#define WHATEVER_HPP

// ex00: swap / min / max templates
// Must be in global namespace because main calls ::swap, ::min, ::max

template <typename T>
void swap(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <typename T>
const T &min(const T &a, const T &b)
{
    // If equal, return second argument (b)
    return (a < b) ? a : b;
}

template <typename T>
const T &max(const T &a, const T &b)
{
    // If equal, return second argument (b)
    return (a > b) ? a : b;
}

#endif
