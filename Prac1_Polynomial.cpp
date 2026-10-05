#include <iostream>
using namespace std;

class Polynomial;
class Term{
    friend Polynomial;

    private:
        float coef; //coefficient
        int exp;    //exponent
};

//store the polynomial ax^i + bx^j + cx^k in structure [{a, i}, {b, j}, {c, k}].
//e.g.: 3x^3 + 4x ^ 2 + 5 is stored as [{3, 3}, {4, 2}, {5, 0}]
class Polynomial{
    public:
        Polynomial(): termArray(nullptr), terms(0) {}
        ~Polynomial() { delete[] termArray; }
        void NewTerm(float coefficient, int exponent);

    private:
        Term *termArray;
        int terms;
};