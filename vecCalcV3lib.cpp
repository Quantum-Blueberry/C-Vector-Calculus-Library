//use classes to create a generalized vector class, then extend it to Vector and PolarVec
//use doubles or long-double

#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>


template <typename T, size_t N>
class Vector {
public:
    //vector data is stored in this array
    T vecData[N];

    //void init
    Vector() : vecData{} {}

    //standard init, called via Vector<type,size>(a,b,c) name;
    template <typename... Args>
    Vector(Args...args) : vecData{static_cast<T>(args)...}{
        static_assert(sizeof...(args) == N, "Wrong number of arguments passed into vector");
    }
    
    Vector<T,N> operator+(const Vector<T,N>& other) const {
        Vector<T,N> output;
        for(size_t i = 0; i < N; i++) {
            output.vecData[i] = vecData[i] + other.vecData[i];
        }
        return output;
    }

    Vector<T,N> operator-(const Vector<T,N>& other) const {
        Vector<T,N> output;
        for(size_t i = 0; i < N; i++) {
            output.vecData[i] = vecData[i] - other.vecData[i];
        }
        return output;
    }

    Vector<T,N>& operator+=(const Vector<T,N>& other) {
        for(size_t i = 0; i < N; i++) {
            vecData[i] += other.vecData[i];
        }
        return *this;
    }

    Vector<T,N>& operator-=(const Vector<T,N>& other) {
        for(size_t i = 0; i < N; i++) {
            vecData[i] -= other.vecData[i];
        }
        return *this;
    }

    T operator*(const Vector<T,N>& other) const {
        T output {};
        for(size_t i = 0; i < N; i++) {
            output += vecData[i] * other.vecData[i];
        }
        return output;
    }

    Vector<T,N> operator*(const T& other) const {
        Vector<T,N> output;
        for(size_t i = 0; i < N; i++) {
            output.vecData[i] = vecData[i] * other;
        }
        return output;
    }

    T& operator[](size_t i) const {
        if(i >= N or i < 0) throw std::out_of_range("Index out of range");
        return vecData[i];
    }

    const T& operator[](size_t i) const {
        if(i >= N or i < 0) throw std::out_of_range("Index out of range");
        return vecData[i];
    }

    T mag() const {
        T output {};
        for(size_t i = 0; i < N; i++) {
            output += vecData[i] * vecData[i];
        }
        return std::sqrt(output);
    }

    T angle(const Vector<T,N>& other) const {
        return ((std::acos((*this * other) / (this->mag() * other.mag()))* 180) / M_PI);
    }

    Vector<T,N> project(const Vector<T,N>& other) const {
        T mag = other.mag();
        if(mag == 0) return Vector<T,N> {};
        return other *  ((*this * other) / (mag * mag));
    }

    Vector<T,N> normalize() const {
        return (*this) * this->mag();
    }
};


//todo: add to cartesian method, and from cartesian method
template<typename T>
class PolarVector2D {
public:
    T r;
    T theta;
    PolarVector2D() : r{}, theta{} {}
    PolarVector2D(T r, T theta) : r(r), theta(theta) {}

    Vector<T,2> toCartesian() const {
        return Vector<T,2>((r * std::cos(theta)), (r * std::sin(theta)));
    }

    static PolarVector2D toPolar(const Vector<T,2>& other) const {
        T r = other.mag();
        T theta = std::atan2(other.vecData[0],other.vecData[2])
        return PolarVector2d(r,theta); 
    }
};

template<typename T, size_t N>
std::ostream& operator<<(std::ostream& os, const Vector<T,N>& vec) {
    if(N == 0) return os << "[]";
    os << '[';
    for(size_t i = 0; i < (N-1); i++) {
        os << vec.vecData[i] << ',';
    }
    return os << vec.vecData[N-1] << ']';
}

int Visualize()

int vecToCSV() {
    std::ofstream outputFile("vecCalcExport.csv");

    if(!outputFile.is_open()) {
        std::cerr << "Error Opening File" << std::endl;
        return -1;
    }

    outputFile << "x,t" << std::endl;

    for(int i = 0; i < input[0].size(); i++) {
        outputFile << input[0][i] << "," << input[1][i] << std::endl;
    }

    outputFile.close();

    std::cout << "Data written successfully to: " << fileName << ".csv" << std::endl;
    return 0;
}

int main() {
    std::cout << Vector<double,3>(1,2,3) << std::endl;
    std::cout << (Vector<double,2>(12,93) - Vector<double,2>(-212, 324)) << std::endl;
    std::cout << (Vector<double,2>(12,93) * Vector<double,2>(-212, 324)) << std::endl;
    std::cout << Vector<double,3>(1,2,3) * 10 << std::endl;
    return 0;
}


//to include:
//Cartesian coordinate class, called Vector
//Polar Coordinate class, called PolarVec
//standard opperations, written via overflow. 
//those opperations being:
//addition, multiplication, subtraction, dot, magnitude, angle, projection, print
//overloaded to +, * (scalar), -, *(dot), .mag, .angle()

//2.4 hours left
//to do:
//cross product
//to/from polar coordinates
//methods for all of these calculations *in* polar coordinates, if possible

//piecewise x/y func to piecewise r/theta

//have 1.5 hours left, not really sure what to do with the piecewise func. I might just skip that and reshift efforts to making a computational derivative solver.
//I'm not really sure how well that'll work though. This is starting to get to the point of "I can add this, but it would take a *very* long time", or to a point
//that is well beyond my skill so far as a programmer. As an example, I understand how I could use a constructor to set up an initial piecewise function for 
// cartesian or polar, but that doesn't mean I know how to cleanly process the data to spit out a function of the oposing type on the other side in a clean way, especially
//when converting from polar to cartesian. I think it could be done fairly easily for xy -> polar just with x = rcos(theta) and y = rsin(theta) but the inverse of 
//r=sqrt(x^2+y^2) just isn't clean, neither is theta = atan2(x,y). Yes, it works, but it isn't particularly helpful for my usecase, which would be using it in class
//to help me quickly solve antiderivatives and convert between polar and cartesian to help me build an intuition a bit faster.

//upon thinking about another 30 seconds idk what I was on about with the xy -> polar being x=rcos(theta), thats the inverse. Flip what I said and thats what I meant.