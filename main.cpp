#include "kmeans/kmeans.hpp"

int main(){

    Matrix X(4, 2);

    X(0, 0) = 1.0;  X(0, 1) = 1.0;
    X(1, 0) = 1.5;  X(1, 1) = 2.0;
    X(2, 0) = 10.0; X(2, 1) = 10.0;
    X(3, 0) = 10.5; X(3, 1) = 11.0;

    Kmeans_res RESULT = LLoid_algorithm(X, 2, 50, (TELEM)0.00001 );

    std::cout << RESULT;

    return 0;
}