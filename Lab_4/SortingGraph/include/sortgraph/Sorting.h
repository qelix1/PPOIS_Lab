#ifndef SORTGRAPH_SORTING_H
#define SORTGRAPH_SORTING_H

#include <array>
#include <cstddef>
#include <functional>
#include <iterator>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace sortgraph {

/// Ключ по умолчанию: ключом сортировки служит сам элемент.
struct IdentityKey {
    template<class T>
    constexpr const T& operator()(const T& value) const noexcept {
        return value;
    }
};

/// Сортировка Шелла для диапазона итераторов произвольного доступа.
/// Не требует конструктора по умолчанию и оператора присваивания копированием.
template<class RandomIt, class Compare = std::less<>>
void shellSort(RandomIt first, RandomIt last, Compare comp = {}) {
    using difference_type = typename std::iterator_traits<RandomIt>::difference_type;
    const difference_type count = last - first;
    if (count < 2) {
        return;
    }
    for (difference_type gap = count / 2; gap > 0; gap /= 2) {
        for (difference_type i = gap; i < count; ++i) {
            auto temp = std::move(first[i]);
            difference_type j = i;
            for (; j >= gap && comp(temp, first[j - gap]); j -= gap) {
                first[j] = std::move(first[j - gap]);
            }
            first[j] = std::move(temp);
        }
    }
}

/// Сортировка Шелла для C-массива.
template<class T, std::size_t N, class Compare = std::less<>>
void shellSort(T (&items)[N], Compare comp = {}) {
    shellSort(std::begin(items), std::end(items), comp);
}

/// Сортировка Шелла для std::vector.
template<class T, class Allocator, class Compare = std::less<>>
void shellSort(std::vector<T, Allocator>& items, Compare comp = {}) {
    shellSort(std::begin(items), std::end(items), comp);
}

/// Поразрядная сортировка LSD для диапазона итераторов произвольного доступа.
/// Ключевая функция key должна возвращать целочисленный тип; ключ вычисляется
/// один раз на элемент, сортировка устойчива.
template<class RandomIt, class Key = IdentityKey>
void lsdRadixSort(RandomIt first, RandomIt last, Key key = {}) {
    using value_type = typename std::iterator_traits<RandomIt>::value_type;
    using key_type = std::decay_t<std::invoke_result_t<Key&, const value_type&>>;
    static_assert(std::is_integral<key_type>::value && !std::is_same<key_type, bool>::value,
                  "lsdRadixSort: ключевая функция должна возвращать целочисленный тип (не bool)");
    using U = std::make_unsigned_t<key_type>;

    const auto count = last - first;
    if (count < 2) {
        return;
    }
    const std::size_t size = static_cast<std::size_t>(count);

    // Знаковый ключ переводим в беззнаковый со сдвигом знакового бита:
    // так отрицательные значения идут раньше неотрицательных.
    std::vector<U> keys(size);
    std::size_t index = 0;
    for (RandomIt it = first; it != last; ++it, ++index) {
        U bits = static_cast<U>(key(*it));
        if constexpr (std::is_signed<key_type>::value) {
            bits ^= U{1} << (std::numeric_limits<U>::digits - 1);
        }
        keys[index] = bits;
    }

    std::vector<U> nextKeys(size);
    std::vector<std::optional<value_type>> buffer(size);

    for (std::size_t byte = 0; byte < sizeof(U); ++byte) {
        const unsigned shift = static_cast<unsigned>(byte * 8);
        std::array<std::size_t, 256> counts{};
        for (std::size_t i = 0; i < size; ++i) {
            ++counts[static_cast<unsigned>((keys[i] >> shift) & static_cast<U>(0xFFu))];
        }
        std::array<std::size_t, 256> offsets{};
        std::size_t running = 0;
        for (std::size_t digit = 0; digit < 256; ++digit) {
            offsets[digit] = running;
            running += counts[digit];
        }
        RandomIt source = first;
        for (std::size_t i = 0; i < size; ++i, ++source) {
            const unsigned digit =
                static_cast<unsigned>((keys[i] >> shift) & static_cast<U>(0xFFu));
            const std::size_t destination = offsets[digit]++;
            buffer[destination].emplace(std::move(*source));
            nextKeys[destination] = keys[i];
        }
        RandomIt destination = first;
        for (std::size_t i = 0; i < size; ++i, ++destination) {
            *destination = std::move(*buffer[i]);
            buffer[i].reset();
        }
        keys.swap(nextKeys);
    }
}

/// Поразрядная сортировка LSD для C-массива.
template<class T, std::size_t N, class Key = IdentityKey>
void lsdRadixSort(T (&items)[N], Key key = {}) {
    lsdRadixSort(std::begin(items), std::end(items), key);
}

/// Поразрядная сортировка LSD для std::vector.
template<class T, class Allocator, class Key = IdentityKey>
void lsdRadixSort(std::vector<T, Allocator>& items, Key key = {}) {
    lsdRadixSort(std::begin(items), std::end(items), key);
}

} // namespace sortgraph

#endif
