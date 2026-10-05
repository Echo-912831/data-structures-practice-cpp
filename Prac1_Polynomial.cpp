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
        Polynomial(int, int);
        ~Polynomial() { delete[] termArray; }
        void NewTerm(float coefficient, int exponent);
        Polynomial Add(Polynomial &b);
        Polynomial Multiply(Polynomial &b);

    private:
        Term *termArray;
        int capacity, terms;
};

Polynomial::Polynomial(int c, int t):capacity(c), terms(t){
    termArray = new Term[1];
}

// copy entire array for every term expansion, O(N^2) to build size N polynomial
/*
void Polynomial::NewTerm(float coefficient, int exponent){
    //create a temporary list that is one-size bigger than original list
    Term *temp = new Term[terms + 1]; 
    if (termArray){
        copy(termArray, termArray + terms, temp);
        delete[] termArray; //release space
    }
    termArray = temp;

    termArray[terms].coef = coefficient;
    termArray[terms++].exp = exponent;
}
*/

// double capacity when term overflows
// total copy to build size N polynomial: 1 + 2 + 4... + N/2 = N-1 --> O(N)
void Polynomial::NewTerm(const float coefficient, const int exponent){
    if (terms == capacity) {
        capacity *= 2;  //doubling the capacity
        Term *temp = new Term[capacity];
        copy(termArray, termArray + terms, temp);
        delete[] termArray; //release space
        termArray = temp;
    }
    
    termArray[terms].coef = coefficient;
    termArray[terms++].exp = exponent;
}

Polynomial Polynomial::Add(Polynomial &b){
    Polynomial c(1, 0);
    int aPos = 0, bPos = 0;
    while ((aPos < terms) && (bPos < b.terms)){
        if (termArray[aPos].exp == b.termArray[bPos].exp){
            float t = termArray[aPos].coef + b.termArray[bPos].coef;
            if (t)
                c.NewTerm(t, termArray[aPos].exp);
            aPos++;
            bPos++;
        }
        else if (termArray[aPos].exp < b.termArray[bPos].exp){
            c.NewTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);
            bPos++;
        }
        else{
            c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);
            aPos++;
        }
    }

    //store the remained terms of two polynimials
    for (; aPos < terms; aPos++){
        c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);
    }

    for (; bPos < b.terms; bPos++){
        c.NewTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);
    }

    return c;
}

Polynomial Polynomial::Multiply(Polynomial &b){
    Polynomial c(1, 0);
    float mult_coef, mult_exp;
    for (int i = 0; i < terms; i++){
        for (int j = 0; j < b.terms; j++){
            mult_coef = termArray[i].coef * b.termArray[j].coef;
            mult_exp = termArray[i].exp + b.termArray[j].exp;
            //check if the exponent has already existed in c
            bool new_exp = true;
            for (int k = 0; k < c.terms; k++){
                if (mult_exp == c.termArray[k].exp){
                    c.termArray[k].coef += mult_coef;
                    new_exp = false;
                    break;
                }                 
            }
            //store the new exponent into c
            if(new_exp){
                c.NewTerm(mult_coef, mult_exp);
            }
        }
    }
    return c;
}