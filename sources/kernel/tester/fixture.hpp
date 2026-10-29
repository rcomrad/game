#pragma once

#include <gtest/gtest.h>

#include <cstddef>
#include <type_traits>

// #include <iostream>
// #include <stdio.h>
// #include <unordered_map>

namespace kustest
{

class Fixture : public testing::Test
{
public:
    template <typename T>
    static T constructWithGarbage()
    {
        T result;
        fillWithGarbage(result);
        return result;
    }

    template <typename T>
    static void fillWithGarbage(T& obj)
    {
        fillWithGarbage(reinterpret_cast<unsigned char*>(&obj), sizeof(T));
    }

    static void fillWithGarbage(char* a_ptr, size_t a_count)
    {
        fillWithGarbage(reinterpret_cast<unsigned char*>(a_ptr), a_count);
    }

    static void fillWithGarbage(unsigned char* a_ptr, size_t a_count)
    {
        for (std::size_t i = 0; i < a_count; ++i, ++m_filler_cnt)
        {
            m_filler_cnt %= 'Z' - 'A' + 1;
            a_ptr[i] = static_cast<unsigned char>('A' + m_filler_cnt);
        }
    }

protected:
    Fixture();
    ~Fixture();

private:
    static inline int m_filler_cnt = 0;

    // template <typename... Args>
    // static void print(Args... args)
    // {
    //     ((std::cout << args << " "), ...);
    //     std::cout << std::endl;
    //     std::fflush(stdout);
    //     std::fflush(stderr);
    // }
};

// #define ADD_BREAKPOINT Fixture::print(__func__, __LINE__)

} // namespace kustest
