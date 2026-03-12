//function order matters in C++ unless a "function prototype" is declared first, allowing for the compiler to 
//know that the function def comes later. looks like int thing(){}; 
//void, int, String, Vector (array), 


//TO DO: Add, subtract, multiply vectors by scalars. Also allow vector * vector using knowledge from linear algebra
//compute dot product, find angles between vectors, and length of vectors
//find projection of vectors onto other vectors

//note, learn exception handling

#include <vector>
#include <iostream>
#include <cmath>

//adds two C++ vectors together.
//as of 1.5 hrs in trying to decide if I should just fault completely if the vectors are different sizes or if one
//vector should be scaled up to the same size as the other with the empty slots being filled with zeros for the 
//scaled up vector.
std::vector<double> vecAdd(std::vector<double> a, std::vector<double> b) {
    //if a is not the same size as b, fails
    if(a.size() == b.size()) {
        std::vector<double> output = {};
        //for every element in a and b adds together the values for the vectors.
        //note: I have been spoiled by python/julia not requiring type declarations :'(
        for(int i=0; i < a.size(); i++) {
            //cannot use output[i] since C++ doesn't use dynamically sized arrays, as such must use pushback()
            output.push_back(a[i] + b[i]);
        }
        return output;
    }
    else {
        return {};
    }
}

//multiplies a given vector by a double scalar. Could use a float, but idk what precision the end user wants.
std::vector<double> vecMult(std::vector<double> a, double b) {
    std::vector<double> output = {};
    //for every element in a and b adds together the values for the vectors.
    //note: I have been spoiled by python/julia not requiring type declarations :'(
    for(int i=0; i < a.size(); i++) {
        //cannot use output[i] since C++ doesn't use dynamically sized arrays, as such must use pushback()
        output.push_back(a[i] * b);
    }
    return output;
    
}


//subtracts the first vector from the second
//copied code from vector add, was easier :)
std::vector<double> vecSub(std::vector<double> a, std::vector<double> b) {
    if(a.size() == b.size()) {
        std::vector<double> output = {};
        //for every element in a and b adds together the values for the vectors.
        //note: I have been spoiled by python/julia not requiring type declarations :'(
        for(int i=0; i < a.size(); i++) {
            //cannot use output[i] since C++ doesn't use dynamically sized arrays, as such must use pushback()
            output.push_back(a[i] - b[i]);
        }
        return output;
    }
    else {
        return {};
    }
}

double vecDot(std::vector<double> a, std::vector<double> b) {
    if(a.size() != b.size() or a.size() == 0) return {};
    double output = 0;
    for(int i = 0; i < a.size(); i++) {
        output += a[i] * b[i];
    }
    return output;
}

double vecMag(std::vector<double> a) {
    double output = 0;
    for(int i = 0; i < a.size(); i++) {
        output += a[i] * a[i];
    }
    return std::sqrt(output);
}

//finds the angle between two vectors of any given size
double vecAng(std::vector<double> a, std::vector<double> b) {
    if(a.size() != b.size() or a.size() == 0) return {};
    double output = ( vecDot(a,b) / (vecMag(a) * vecMag(b)));
    output = (std::acos(output) * 180) / M_PI; 
    return output;
}

//projects vector a onto vector b
std::vector<double> vecProj(std::vector<double> a, std::vector<double> b) {
    if(a.size() != b.size() or a.size() == 0) return {};
    double bMag = vecMag(b);
    if(bMag == 0) {
        return {};
    }
    double output = vecDot(a,b) / (bMag * bMag);
    return vecMult(b,output);
}

//turns a vector into a string since vector -> string functionality isn't built into std

//note: while debugging I used AI to help me, and it tried proposing a slight change that replaced my outputVec.back().
//I decided to keep this, as I'm trying to form good habits for high preformance physics programming in the future,
//in which if statements are expensive. When I told this to the AI just so it would stop trying to rewrite my code, it
//actually gave me something that I feel silly for not having figured out myself, but I'll give myself the pass
//this time since I'm unfamiliar with C++. Short version, fail the function in the first line if the code is invalid 
//instantly return a void/fail condition instead of running any of the actual main code block, then if statements
//from inside the code block can be reduced.
//Overall, not a super important thing to this specific assignment, but a good thing to keep in mind for future functions
//and things inside programming in general.
std::string printVector(std::vector<double> vec) {
    std::string outputVec;
    if(!vec.empty()){
        outputVec = "[";
        for(int i = 0; i < vec.size(); i++) {
            outputVec.append(std::to_string(vec[i]));
            outputVec.append(",");
        }
        //overwrites the last character, which in this case should be a ,
        outputVec.back() = ']';
    } 
    else {
        outputVec = "Input vector was null";
    }
    return outputVec;
}



//program should be able to be used as either a library or as a calculator. cin to intake user data.
int main() {
    std::vector<double> num1 = {1,2,3,4,5};
    std::vector<double> num2 = {6,7,8,9,10};
    std::cout << printVector(vecAdd(num1,num2)) << "\n";
    std::cout << printVector(vecSub(num1,num2)) << "\n";
    std::cout << printVector(vecMult(num1,3.8)) << "\n";
    std::cout << vecDot(num1,num2) << "\n";
    std::cout << vecMag(num1) << "\n";
    std::cout << vecMag(num2) << "\n";
    std::cout << vecAng(num1,num2) << "\n";
    std::cout << printVector(vecProj(num1,num2)) << "\n";
    std::cout << printVector(vecProj(num2,num1)) << "\n";
    //reached this level of progress at 2 hours and 36 minutes


    return 0;
}



//talked to AI for about 2 hours last night about how to optimize C++ code. If possible, I will atatch this conversation to the final document so you can review the questions I asked.
//I was not at my PC, so this was purely meant to educate me on how C++ optimization worked.