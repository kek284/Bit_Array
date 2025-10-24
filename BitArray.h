#ifndef BITARRAY_H
#define BITARRAY_H

#include <string>
#include <stdexcept>  // Добавить для исключений

class BitArray
{
public:
    BitArray();
    ~BitArray();
    
    explicit BitArray(int num_bits, unsigned long value = 0);
    BitArray(const BitArray& b);

    bool get(int index) const;
    void set(int index, bool value);

    void swap(BitArray& b);
    BitArray& operator=(const BitArray& b);

    void resize(int num_bits, bool value = false);
    void clear();
    void push_back(bool bit);

    // Битовые операции
    BitArray& operator&=(const BitArray& b);
    BitArray& operator|=(const BitArray& b);
    BitArray& operator^=(const BitArray& b);
    
    // Битовый сдвиг
    BitArray& operator<<=(int n);
    BitArray& operator>>=(int n);
    BitArray operator<<(int n) const;
    BitArray operator>>(int n) const;

    // Управление битами
    BitArray& set();
    BitArray& reset(int n);  // Сброс одного бита
    BitArray& reset();       // Сброс всех битов

    // Проверки
    bool any() const;
    bool none() const;
    BitArray operator~() const;
    int count() const;

    // Доступ
    bool operator[](int i) const;
    int size() const;
    bool empty() const;
    
    // Строковое представление
    std::string to_string() const;

    // Дружественные функции
    friend bool operator==(const BitArray& a, const BitArray& b);
    friend bool operator!=(const BitArray& a, const BitArray& b);
    friend BitArray operator&(const BitArray& b1, const BitArray& b2);
    friend BitArray operator|(const BitArray& b1, const BitArray& b2);
    friend BitArray operator^(const BitArray& b1, const BitArray& b2);

private:
    unsigned long *data;
    int num_bits;
};

// Объявления внешних операторов (уже объявлены как friend внутри класса)
bool operator==(const BitArray & a, const BitArray & b);
bool operator!=(const BitArray & a, const BitArray & b);
BitArray operator&(const BitArray& b1, const BitArray& b2);
BitArray operator|(const BitArray& b1, const BitArray& b2);
BitArray operator^(const BitArray& b1, const BitArray& b2);

#endif // BITARRAY_H