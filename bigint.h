#ifndef BIGINT_H_INCLUDED
#define BIGINT_H_INCLUDED
#include <iostream>
#include <string>
#include <cmath>

class BigInt {
public:
    BigInt();
    BigInt(const BigInt& B);
    BigInt(BigInt&& B) noexcept;
    BigInt(long long int number);
    explicit BigInt(const std::string S);
    ~BigInt();

    void zero();

    bool isNeg() const;
    int size() const;
    bool isZero() const;
    long long int toInt() const;

    void division(const BigInt& D, BigInt& Q, BigInt& R) const;

    // sobrecarga de operadores
    BigInt& operator++();
    BigInt& operator--();
    BigInt operator++(int);
    BigInt operator--(int);

    const BigInt& operator+() const;
    BigInt operator-() const;
    BigInt operator+(const BigInt& B) const;
    BigInt operator-(const BigInt& B) const;

    BigInt operator*(const BigInt& B) const;
    BigInt operator!() const;
    BigInt operator<<(int N) const;
    BigInt operator>>(int N) const;
    BigInt operator/(const BigInt& D) const;
    BigInt operator%(const BigInt& D) const;

    bool operator==(const BigInt& B) const;
    bool operator!=(const BigInt& B) const;
    bool operator<(const BigInt& B) const;
    bool operator>(const BigInt& B) const;
    bool operator<=(const BigInt& B) const;
    bool operator>=(const BigInt& B) const;

    int operator[](const int index) const;
    BigInt& operator=(const BigInt& B);
    BigInt& operator=(BigInt&& B) noexcept;

    friend BigInt abs(const BigInt& B);
    friend std::istream& operator>>(std::istream& I, BigInt& B);
    friend std::ostream& operator<<(std::ostream& O, const BigInt& B);

private:
    BigInt(const bool isNeg, const int Size);

    bool    neg;
    int     nDig;
    int8_t* d;

    void correct();
    void increment();
    void decrement();
};

#endif // BIGINT_H_INCLUDED
