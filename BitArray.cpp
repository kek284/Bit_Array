#include "BitArray.h"
#include <string>
#include <algorithm>
#include <stdexcept>

BitArray::BitArray() : data(nullptr), num_bits(0) {}

BitArray::~BitArray() {
    delete[] data;
} 

BitArray::BitArray(int num_bits, unsigned long value) {
    this->num_bits = num_bits;
    
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    data = new unsigned long[num_longs];
    data[0] = value;
    for (size_t i = 1; i < num_longs; i++) { 
        data[i] = 0;
    }   
}

BitArray::BitArray(const BitArray& b) {
    this->num_bits = b.num_bits; 
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    data = new unsigned long[num_longs];
    for (size_t i = 0; i < num_longs; i++) {
        data[i] = b.data[i];
    }
}

bool BitArray::get(int index) const {
    if (index < 0 || index >= num_bits) {
        throw std::out_of_range("Bit index out of range");
    }
    
    size_t long_index = index / (sizeof(long)*8);
    int bit_offset = index % (sizeof(long)*8);
    
    return (data[long_index] >> bit_offset) & 1;
}

void BitArray::set(int index, bool value) {
    if (index < 0 || index >= num_bits) {
        throw std::out_of_range("Bit index out of range");
    }
    
    size_t long_index = index / (sizeof(long)*8);
    int bit_offset = index % (sizeof(long)*8);
    unsigned long mask = 1UL << bit_offset;
    
    if (value) {
        data[long_index] |= mask;
    } else {
        data[long_index] &= ~mask;
    }
}

void BitArray::swap(BitArray& b) {
    unsigned long *temp_array = this->data;
    int temp_bits = this->num_bits;

    this->data = b.data;
    this->num_bits = b.num_bits;

    b.data = temp_array;
    b.num_bits = temp_bits;
}

BitArray& BitArray::operator=(const BitArray& b) {
    if (this != &b) {
        BitArray temp(b);
        swap(temp);
    }
    return *this;
}

void BitArray::resize(int n_num_bits, bool value) {
    if (n_num_bits == num_bits) return;

    size_t new_longs = (n_num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    size_t old_num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    unsigned long *new_array = new unsigned long[new_longs];

    // Сначала копируем старые данные
    size_t num_longs = std::min(new_longs, old_num_longs);
    for(size_t i = 0; i < num_longs; i++) {
        new_array[i] = data[i];
    }
    
    // Затем инициализируем оставшуюся часть
    unsigned long fill_value = value ? ~0UL : 0UL;
    for (size_t i = num_longs; i < new_longs; i++) {
        new_array[i] = fill_value;
    }
    
    // Если value = true, нужно также установить новые биты в существующих long'ах
    if (value && n_num_bits > num_bits) {
        for (int i = num_bits; i < n_num_bits; i++) {
            size_t long_index = i / (sizeof(long)*8);
            int bit_offset = i % (sizeof(long)*8);
            new_array[long_index] |= (1UL << bit_offset);
        }
    }
    
    // Обрезка для уменьшения размера
    if(n_num_bits < num_bits && n_num_bits % (sizeof(long)*8) != 0) {
        int bits_to_keep = n_num_bits % (sizeof(long)*8);
        unsigned long mask = (1UL << bits_to_keep) - 1; 
        new_array[new_longs - 1] &= mask; 
    }
    
    delete[] data;
    data = new_array;
    num_bits = n_num_bits;
}

void BitArray::clear() {
    delete[] data;
    data = nullptr;
    num_bits = 0;
}

void BitArray::push_back(bool bit) {
    int old_num_bits = num_bits;
    resize(num_bits + 1, false);

    if (bit) {
        size_t long_index = old_num_bits / (sizeof(long) * 8);
        int bit_offset = old_num_bits % (sizeof(long) *8);
        unsigned long mask = 1UL << bit_offset;
        data[long_index] |= mask; 
    }
}

BitArray& BitArray::operator&=(const BitArray& b) {
    if (this->num_bits != b.num_bits) {
        throw std::invalid_argument("BitArray sizes must match for &=");
    }
    
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        this->data[i] &= b.data[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b) {
    if (this->num_bits != b.num_bits) {
        throw std::invalid_argument("BitArray sizes must match for |=");
    }
    
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        this->data[i] |= b.data[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b) {
    if (this->num_bits != b.num_bits) {
        throw std::invalid_argument("BitArray sizes must match for ^=");
    }
    
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        this->data[i] ^= b.data[i];
    }
    return *this;
}

BitArray& BitArray::operator<<=(int n) {
    if (n <= 0) return *this;
    if (n >= num_bits) {
        for (int i = 0; i < num_bits; i++) {
            set(i, false);
        }
        return *this;
    }
    
    for (int i = num_bits - 1; i >= n; i--) {
        set(i, get(i - n));
    }
    
    for (int i = 0; i < n; i++) {
        set(i, false);
    }
    
    return *this;
}

BitArray& BitArray::operator>>=(int n) {
    if (n <= 0) return *this;
    if (n >= num_bits) {
        for (int i = 0; i < num_bits; i++) {
            set(i, false);
        }
        return *this;
    }
    
    for (int i = 0; i < num_bits - n; i++) {
        set(i, get(i + n));
    }
    
    for (int i = num_bits - n; i < num_bits; i++) {
        set(i, false);
    }
    
    return *this;
}

BitArray BitArray::operator<<(int n) const {
    BitArray result(*this);  
    result <<= n;          
    return result;      
}

BitArray BitArray::operator>>(int n) const {
    BitArray result(*this);  
    result >>= n;          
    return result;      
}

BitArray& BitArray::set() {
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    unsigned long all_ones = ~0UL;
    for (size_t i = 0; i < num_longs; i++) {
        data[i] = all_ones;
    } 
    
    int bits_in_last = num_bits % (sizeof(long)*8);
    if (bits_in_last > 0) {
        unsigned long mask = (1UL << bits_in_last) - 1;
        data[num_longs - 1] &= mask;
    }
    
    return *this;
}

BitArray& BitArray::reset(int n) {
    set(n, false);
    return *this;
}

BitArray& BitArray::reset() {
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        data[i] = 0UL;
    } 
    return *this;
}

bool BitArray::any() const {
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        if (data[i] != 0) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const {
    return !any();
}

BitArray BitArray::operator~() const {
    BitArray result(*this);
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        result.data[i] = ~result.data[i];
    }
    
    int bits_in_last = num_bits % (sizeof(long)*8);
    if (bits_in_last > 0) {
        unsigned long mask = (1UL << bits_in_last) - 1;
        result.data[num_longs - 1] &= mask;
    }

    return result;
}

int BitArray::count() const {
    int count = 0;
    size_t num_longs = (num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    
    for (size_t i = 0; i < num_longs; i++) {
        unsigned long value = data[i];
        while (value != 0) {
            count += (value & 1);
            value >>= 1;
        }
    }
    
    return count;
}

bool BitArray::operator[](int i) const {
    return get(i);  
}

int BitArray::size() const {
    return num_bits;
}

bool BitArray::empty() const {
    return num_bits == 0;
}

std::string BitArray::to_string() const {
    std::string result;
    for (int i = num_bits - 1; i >= 0; i--) {
        result += get(i) ? '1' : '0';
    }
    return result;
}

// Friend functions
bool operator==(const BitArray& a, const BitArray& b) {
    if (a.num_bits != b.num_bits) {
        return false;
    }
    
    size_t num_longs = (a.num_bits + sizeof(long)*8 - 1) / (sizeof(long)*8);
    for (size_t i = 0; i < num_longs; i++) {
        if (a.data[i] != b.data[i]) {
            return false;
        }
    }
    
    return true;
}

bool operator!=(const BitArray& a, const BitArray& b) {
    return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2) {
    if (b1.num_bits != b2.num_bits) {
        throw std::invalid_argument("BitArrays must have same size for &");
    }
    
    BitArray result(b1);
    result &= b2;
    return result;
}

BitArray operator|(const BitArray& b1, const BitArray& b2) {
    if (b1.num_bits != b2.num_bits) {
        throw std::invalid_argument("BitArrays must have same size for |");
    }
    
    BitArray result(b1);
    result |= b2;
    return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2) {
    if (b1.num_bits != b2.num_bits) {
        throw std::invalid_argument("BitArrays must have same size for ^");
    }
    
    BitArray result(b1);
    result ^= b2;
    return result;
}