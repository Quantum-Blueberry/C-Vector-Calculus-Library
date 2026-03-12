


#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>


template <int N>
struct Vector {
    double val[N];

    //adds two vectors together
    Vector<N> add(const Vector<N>& other) const {
        Vector<N> result;
        for(int i = 0; i < N; i++) {
            result.val[i] = val[i] + other.val[i];
        }
        return result;
    }

    //subtracts vector input from original vector
    Vector<N> sub(const Vector<N>& other) const {
        Vector<N> result;
        for(int i = 0; i < N; i++) {
            result.val[i] = val[i] - other.val[i];
        }
        return result;
    }

    double mag() const{
        double result = 0;
        for(int i = 0; i < N; i++) {
            result += val[i];
        }
        result = std::sqrt(result);
        return result;
    }

    //dots the given vectors together
    double dot(const Vector<N>& other) {
        double result = 0;
        for(int i = 0; i < N; i++) {
            result += val[i] * other.val[i];
        }
        return result;
    }
};

template <int N>
std::ostream& operator<<(std::ostream& os, const Vector<N>& vec) {
    if(N == 0) return os << "[]";
    os << "[";
    for(int i = 0; i < (N-1); i++) {
        os << vec.val[i] << ",";
    }
    os << vec.val[N-1] << "]";
    return os;
}

int main() {
    Vector<3> newVec = {1,2,3};
    Vector<3> newerVec = {4,5,6};
    std::cout << newVec << std::endl;
    std::cout << newerVec << std::endl;
    std::cout << newVec.add(newerVec) << std::endl;
    std::cout << newVec.mag() << std::endl;
    std::cout << newerVec.mag() << std::endl;
}

//spent about 45 minutes on this code

