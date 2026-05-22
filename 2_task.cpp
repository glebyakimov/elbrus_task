#include <iostream>
#include <vector>
#include <cstdint>
#include <string>

class Bit_vector {

private:
    std::vector<uint64_t> storage;
    size_t bit_size;

public:
    bool get_bit(size_t index) {
        return (storage[index / 64] >> (index % 64)) & 1;
    }

    void set_bit(size_t index, bool value) {
        if (value) {
            storage[index / 64] |=  (1ULL << (index % 64));
        } else {
            storage[index / 64] &= ~(1ULL << (index % 64));
        }
    }

    template<typename T>
    Bit_vector(size_t n, const T* arr) {

        bit_size          = n;
        size_t elem_count = (n + 63) / 64;
        storage.assign(elem_count, 0);  

        size_t bit_per_elem = sizeof(T) * 8;
        size_t total_elem   = (n + bit_per_elem - 1) / bit_per_elem;  

        for (size_t i = 0; i < total_elem; i++) {
            for (size_t bit = 0; bit < bit_per_elem; bit++) {

                size_t global_bit = i * bit_per_elem + bit;

                if (global_bit >= n) break;

                if ((arr[i] >> bit) & 1) {
                    storage[global_bit / 64] |= (1ULL << (global_bit % 64));
                }
            }
        }
    }

    size_t size() {
        return bit_size;
    }

    void set_field(size_t start, size_t size, uint64_t num) {
        for (size_t i = 0; i < size; i++) {
            set_bit(start + i, (num >> i) & 1);
        }
    }

    void set_field(size_t start, Bit_vector& bv) {
        for (size_t i = 0; i < bv.size(); i++) {
            set_bit(start + i, bv.get_bit(i));
        }
    }

    Bit_vector get_field(size_t start, size_t size) {

        uint64_t zero = 0;
        Bit_vector res(size, &zero);

        for (size_t i = 0; i < size; i++)
            res.set_bit(i, get_bit(i + start));

        return res;
    }

    uint64_t get_field_int(size_t start, size_t size) {

        uint64_t res = 0;

        for (size_t i = 0; i < size; i++) {
            if (get_bit(start + i)) {
                res |= (1ULL << i);
            }
        }

        return res;
    }

    template<typename T>
    void to_array(T* arr) {

        size_t bit_per_elem = sizeof(T) * 8;
        size_t total_elem   = (bit_size + bit_per_elem - 1) / bit_per_elem;

        for (size_t i = 0; i < total_elem; i++)
            arr[i] = 0;

        for (size_t i = 0; i < bit_size; i++) {
            if (get_bit(i))
                arr[i / bit_per_elem] |= (T(1) << (i % bit_per_elem));
        }
    }

    std::string to_hex_string() {

        std::string res = "";

        long long int i = (long long int)bit_size - 1;

        while (i >= 0) {
            int start = i - 3;
            uint8_t symvol = 0;

            for (int bit = i; bit >= std::max(start, 0); bit--) {
                symvol <<= 1;
                symvol |= get_bit(bit);
            }

            if (start < 0)
                symvol <<= (-start);

            if (symvol < 10)
                res += ('0' + symvol     );
            else
                res += ('A' + symvol - 10);

            i -= 4;
        }

        return res;
    }

};


int main(){}