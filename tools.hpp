#ifndef _TOOLS_HPP_
#define _TOOLS_HPP_

#include <iostream>
#include <chrono>
#include <functional>
#include <sstream>

template <typename First>
void printn(First first)
{
    std::cout << first << '\n' << std::flush;
}

/**
 * @brief 打印任意数量、类型的数据，使用方法为 `printn(...)`
 */
template <typename First, typename... Args>
void printn(First first, Args... args)
{
    std::cout << first << ' ';
    printn(args...);
}

/** 
 * @note 对于带参数的函数，需要用 Lambda 函数包裹再使用
 * */ 
template <typename Func, typename... Args>
int64_t timeCost(Func fn, Args&&... args)
{
    auto beg = std::chrono::high_resolution_clock::now();
    fn(args...);
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - beg).count();
}

template <typename Iterator>
void printContainer(Iterator it, Iterator stop, char sep = ' ', char end = '\n') {
    std::cout << '[';
    while (it != stop) {
        std::cout << *it << sep;
        it++;
    }
    std::cout << ']' << end << std::flush;
}

template <typename Iterator>
std::string stringifyContainer(Iterator it, Iterator stop, char sep = ' ', char end = '\n') {
    std::stringstream ss;
    ss << '[';
    while (it != stop) {
        ss << *it << sep;
        it++;
    }
    ss << ']' << end << std::flush;
    return ss.str();
}

template <typename Tp, typename = void>
struct is_container : std::false_type {};

template <typename Tp> 
struct is_container<Tp, std::void_t<
    typename Tp::iterator,
    typename Tp::value_type,
    decltype(std::declval<Tp>().begin()),
    decltype(std::declval<Tp>().end())
    >
> : std::true_type {};

template <typename Tp>
void formatImpl(std::string &source, Tp value) {
    size_t bracketPos = std::string::npos;
    for (int i = 0; i < source.length(); i++) {
        if (source[i] == '{' && (i + 1 < source.length())) {
            if (source[i + 1] == '{') {
                source.erase(i + 1, 1);
                continue;
            }
            else if (source[i + 1] == '}') {
                bracketPos = i;
                break;
            }
        }
        else if (source[i] == '}' && (i + 1 < source.length())) {
            if (source[i + 1] == '}') {
                source.erase(i + 1, 1);
                continue;
            }
        }
    }
    if (bracketPos == std::string::npos) {
        return;
    }
    if constexpr (std::is_arithmetic_v<Tp>) {
        if constexpr (std::is_same_v<Tp, char>) {
            char cstr[] = {value, '\0'};
            source.replace(bracketPos, 2, std::string(cstr));
        }
        else if constexpr (std::is_same_v<Tp, bool>) {
            source.replace(bracketPos, 2, value ? "true" : "false");
        }
        else {
            source.replace(bracketPos, 2, std::to_string(value));            
        }
    }
    else if constexpr (
        std::is_same_v<Tp, const char *>    ||
        std::is_same_v<Tp, char *>          ||
        std::is_same_v<Tp, std::string>
    ) {
        source.replace(bracketPos, 2, value);
    }
    else if constexpr (is_container<Tp>) {
        source.replace(bracketPos, 2, stringifyContainer(begin(value), end(value)));
    }
    else {
        static_assert(false, "Formatting failed. Supported types are: arithmetic, (const) char *, std::string, containers");
    }
}

template <typename First>
std::string format(const std::string &source, First first) {
    std::string copy = source;
    formatImpl(copy, first);
    return copy;
}

template <typename First, typename... Args>
std::string format(const std::string &source, First first, Args&&... args) {
    std::string copy = source;
    formatImpl(copy, first);
    return format(copy, args...);
}

template <typename... Args>
void printlnFormatted(const std::string &source, Args&&... args) {
    std::cout << format(source, args...) << std::endl;
}

template <typename Tp>
std::string toBinary(Tp value) {
    constexpr size_t bytes = sizeof(Tp);
    char *ptr = reinterpret_cast<char *>(&value);
    std::string buffer;
    buffer.reserve(bytes * 9); // 8x bits + 1x space
    for (size_t current = 0; current < bytes; current++) {
        char currentByte = *ptr;
        for (int i = 0; i < 8; i++) { 
            bool currentBit = (currentByte & (1 << i)) != 0;
            buffer += currentBit ? '1' : '0';
        }
        ptr++;
        buffer += ' ';
    }
    return buffer;
}

#endif