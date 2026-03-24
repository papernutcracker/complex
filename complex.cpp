#include <iostream>
#include <string>
#include <cmath> // Для функції abs()

using namespace std;

class Complex {
private:
    double real;
    double imag;
    string* name;

public:
    Complex(double r = 0, double i = 0, string compName = "Result") {
        real = r;
        imag = i;
        name = new string(compName);
    }

    Complex(const Complex& other) {
        real = other.real;
        imag = other.imag;
        name = new string(*(other.name));
    }
    ~Complex() {
        delete name;
    }

    void print() const {
        cout << "{" << *name << "}" << endl;
        cout << " " << real << (imag >= 0 ? " + " : " - ") << abs(imag) << "i" << endl;
    }

    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag, "Sum");
    }

    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imag - other.imag, "Difference");
    }

    Complex operator*(const Complex& other) const {
        double new_real = (real * other.real) - (imag * other.imag);
        double new_imag = (real * other.imag) + (imag * other.real);
        return Complex(new_real, new_imag, "Product");
    }

    Complex operator/(const Complex& other) const {
        double denominator = (other.real * other.real) + (other.imag * other.imag);

        if (denominator == 0) {
            cout << "Error: Division by zero (denominator is 0)!" << endl;
            return Complex(0, 0, "Error");
        }

        double new_real = ((real * other.real) + (imag * other.imag)) / denominator;
        double new_imag = ((imag * other.real) - (real * other.imag)) / denominator;
        return Complex(new_real, new_imag, "Division");
    }

    friend istream& operator>>(istream& in, Complex& c) {
        cout << "Enter real part (a): ";
        in >> c.real;
        cout << "Enter imaginary part (b): ";
        in >> c.imag;
        return in;
    }

    friend ostream& operator<<(ostream& out, const Complex& c) {
        out << "(" << c.real << (c.imag >= 0 ? " + " : " - ") << abs(c.imag) << "i)";
        return out;
    }
};

int main() {
    cout << "\t" << "---Complex Numbers Calculator---" << endl;

    Complex c1(0, 0, "First Complex");
    Complex c2(0, 0, "Second Complex");

    cin >> c1;
    cin >> c2;

    cout << "---------------------------------" << endl;
    cout << "You entered the first complex number:" << endl;
    c1.print();

    cout << "You entered the second complex number:" << endl;
    c2.print();
    cout << "---------------------------------" << endl << endl;

    cout << "==Result==" << endl;

    Complex resAdd = c1 + c2;
    cout << "[Addition Equation]: " << c1 << " + " << c2 << " = " << resAdd << endl;
    resAdd.print();

    Complex resDif = c1 - c2;
    cout << "[Subtraction Equation]: " << c1 << " - " << c2 << " = " << resDif << endl;
    resDif.print();

    Complex resMul = c1 * c2;
    cout << "[Multiplication Equation]: " << c1 << " * " << c2 << " = " << resMul << endl;
    resMul.print();

    Complex resDiv = c1 / c2;
    cout << "[Division Equation]: " << c1 << " / " << c2 << " = " << resDiv << endl;
    resDiv.print();

    return 0;
}
