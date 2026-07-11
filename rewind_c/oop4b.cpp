#include <iostream>
using namespace std;

class Math {
    public:
    int add(int a, int b) {
        return a+b;
    }

    double add(double a, double b) {
        return a+b;
    }
};

int main() {
    Math m;
    cout << "Sum (int) : " << m.add(5,6) << endl;
    cout << "Sum (double) : " << m.add(5.45,6.90) << endl;
    return 0;
}

// What is virtual function?
// a virtual func is a mem func in a base class that you expect to  redefine that is overwrite in derived classes
// it is declared using the key virtual in the base class.
// when a base class pointer points to a derived classs obj the derived class ver of the func is executed at runtime hence we csll it runtime polymorphism