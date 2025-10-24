// tests/test_bitarray.cpp
#include "../BitArray.h"
#include <gtest/gtest.h>
#include <climits>
#include <string>

// Динамически определяем количество бит в long для портативности
static const int BITS_PER_LONG = sizeof(long) * 8;

// Вспомогательная фабрика: создаёт BitArray длины bits с шаблоном 101010...
static BitArray make_with_pattern(int bits) {
    BitArray b(bits, 0UL);
    for (int i = 0; i < bits; i += 2) b.set(i, true); // LSB=0 -> 1, i=0 установлено
    return b;
}

TEST(ConstructorTests, DefaultConstructor) {
    BitArray b;
    EXPECT_EQ(b.size(), 0);
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(b.to_string(), std::string(""));
}

TEST(ConstructorTests, ValueConstructorSmall) {
    BitArray b(10, 5UL); // 5 = ...00000101
    EXPECT_EQ(b.size(), 10);
    // LSB = index 0
    EXPECT_TRUE(b.get(0));
    EXPECT_FALSE(b.get(1));
    EXPECT_TRUE(b.get(2));
    EXPECT_EQ(b[0], b.get(0)); // operator[]
    // to_string length check
    EXPECT_EQ((int)b.to_string().size(), 10);
}

TEST(ConstructorTests, ValueConstructorMultiLongAndCopy) {
    int bits = BITS_PER_LONG + 5;
    BitArray b(bits, 0xFFFFFFFFUL);
    EXPECT_EQ(b.size(), bits);
    // copy ctor
    BitArray c(b);
    EXPECT_EQ(c.size(), b.size());
    EXPECT_TRUE(c == b);
}

TEST(AccessorsTests, GetSetOutOfRange) {
    BitArray b(8, 0UL);
    EXPECT_THROW(b.get(-1), std::out_of_range);
    EXPECT_THROW(b.get(8), std::out_of_range);
    EXPECT_THROW(b.set(-1, true), std::out_of_range);
    EXPECT_THROW(b.set(8, true), std::out_of_range);
}

TEST(AssignmentAndSwapTests, SwapAndAssign) {
    BitArray a = make_with_pattern(20);
    BitArray b(20, 0UL);
    // запомним a для сравнения
    BitArray a_copy = a;
    a.swap(b);
    // после swap размеры остались, но содержимое поменялось
    EXPECT_EQ(a.size(), 20);
    EXPECT_EQ(b.size(), 20);
    // swap вернул значения обратно, если поменять снова
    a.swap(b);
    EXPECT_TRUE(a == a_copy);

    // operator= (copy-and-swap)
    BitArray c(5, 1UL);
    c = a;
    EXPECT_EQ(c.size(), a.size());
    EXPECT_TRUE(c == a);

    // self-assign (покрытие ветви if (this != &b))
    c = c;
    EXPECT_TRUE(c == a);
}

TEST(ResizeTests, ResizeNoOpAndGrowFill) {
    BitArray b(16, 0xAAUL);
    b.resize(16, false); // no-op
    EXPECT_EQ(b.size(), 16);

    BitArray small(3, 0UL);
    small.resize(10, false);
    EXPECT_EQ(small.size(), 10);

    small.resize(20, true);
    EXPECT_EQ(small.size(), 20);
    EXPECT_TRUE(small.any()); // т.к. заполнен единицами
}

TEST(ResizeTests, ResizeShrinkMasking) {
    int old_bits = BITS_PER_LONG + 5;
    BitArray b(old_bits, 0UL);
    // Установим биты в позиции кратные 3
    for (int i = 0; i < old_bits; ++i) {
        if (i % 3 == 0) b.set(i, true);
    }
    int new_bits = BITS_PER_LONG + 2; // сокращаем до неполного последнего слова
    b.resize(new_bits, false);
    EXPECT_EQ(b.size(), new_bits);
    EXPECT_THROW(b.get(new_bits), std::out_of_range);
}

TEST(ClearPushBackTests, ClearAndPushBack) {
    BitArray b;
    b.push_back(true);
    EXPECT_EQ(b.size(), 1);
    EXPECT_TRUE(b.get(0));
    b.clear();
    EXPECT_EQ(b.size(), 0);
    EXPECT_TRUE(b.empty());

    // push_back после clear
    b.push_back(false);
    EXPECT_EQ(b.size(), 1);
    EXPECT_FALSE(b.get(0));
}

TEST(BitwiseOpsTests, AndOrXorAndExceptions) {
    BitArray a = make_with_pattern(16);
    BitArray b = make_with_pattern(16);

    BitArray copyA = a;
    copyA &= b;
    EXPECT_EQ(copyA, a & b);

    copyA = a;
    copyA |= b;
    EXPECT_EQ(copyA, a | b);

    copyA = a;
    copyA ^= b;
    EXPECT_EQ(copyA, a ^ b);

    // размер не совпадает -> исключения
    BitArray small(8, 0UL);
    EXPECT_THROW(a &= small, std::invalid_argument);
    EXPECT_THROW(a |= small, std::invalid_argument);
    EXPECT_THROW(a ^= small, std::invalid_argument);

    // свободные операторы & | ^
    BitArray r_and = a & b;
    EXPECT_EQ(r_and.size(), a.size());
    EXPECT_EQ(r_and, a & b);

    EXPECT_THROW(BitArray r = a & small, std::invalid_argument);
    EXPECT_THROW(BitArray r = a | small, std::invalid_argument);
    EXPECT_THROW(BitArray r = a ^ small, std::invalid_argument);
}

TEST(ShiftTests, LeftAndRightShiftBehaviors) {
    BitArray b = make_with_pattern(16);
    BitArray orig = b;

    // n <= 0: ничего не делает
    b <<= 0;
    EXPECT_EQ(b, orig);
    b >>= -1;
    EXPECT_EQ(b, orig);

    // n >= num_bits: все нули
    BitArray c = make_with_pattern(8);
    c <<= 100;
    EXPECT_FALSE(c.any());
    BitArray d = make_with_pattern(8);
    d >>= 100;
    EXPECT_FALSE(d.any());

    // Проверка логики сдвигов (меньший массив для простоты)
    BitArray e(8, 0UL);
    for (int i = 0; i < 8; ++i) if (i % 2 == 0) e.set(i, true); // pattern 10101010 (LSB index 0 -> '0' в MSB side)
    BitArray e_sh = e;
    e_sh <<= 1;
    for (int i = 1; i < 8; ++i) EXPECT_EQ(e_sh.get(i), e.get(i-1));
    EXPECT_FALSE(e_sh.get(0));

    BitArray e_sh_r = e;
    e_sh_r >>= 1;
    for (int i = 0; i < 7; ++i) EXPECT_EQ(e_sh_r.get(i), e.get(i+1));
    EXPECT_FALSE(e_sh_r.get(7));
}

TEST(SetResetAnyNoneComplementCountTests, MiscFeatures) {
    BitArray b(20, 0UL);
    EXPECT_FALSE(b.any());
    EXPECT_TRUE(b.none());

    b.set(); // все биты в 1 (маска в последнем слове)
    EXPECT_TRUE(b.any());
    EXPECT_FALSE(b.none());
    EXPECT_GT(b.count(), 0);

    b.reset(0);
    EXPECT_FALSE(b.get(0));

    b.reset();
    EXPECT_FALSE(b.any());

    BitArray z(10, 0UL);
    z.set(0, true);
    BitArray nz = ~z;
    // т.к. z имел единицу в 0, ~z должен иметь 0 в нулевом бите
    EXPECT_FALSE(nz.get(0));

    // to_string length
    EXPECT_EQ((int)z.to_string().size(), 10);
}

TEST(CountEdgeCases, CountAcrossMultipleLongs) {
    int bits = BITS_PER_LONG + BITS_PER_LONG / 2;
    BitArray b(bits, 0UL);
    for (int i = 0; i < bits; ++i) b.set(i, true);
    EXPECT_EQ(b.count(), bits);
}

TEST(EqualityTests, EqNeqAndSizes) {
    BitArray a(12, 0xFUL);
    BitArray b(12, 0xFUL);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);

    BitArray c(13, 0xFUL);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a != c);
}

TEST(IndexSizeEmptyTests, IndexSizeEmpty) {
    BitArray b(5, 0UL);
    EXPECT_EQ(b.size(), 5);
    EXPECT_FALSE(b.empty());
    // operator[] уже проверен через get; out_of_range тестирован выше
}

// Небольшой тест на_string конкретного известного шаблона (контроль)
TEST(ToStringKnownPattern, ToStringCheck) {
    BitArray b(4, 0UL); // все нули
    b.set(0, true); // LSB
    // to_string выводит биты от старшего к младшему
    // для 4 бит: индексы 3 2 1 0 -> expected: 0001
    EXPECT_EQ(b.to_string(), std::string("0001"));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
