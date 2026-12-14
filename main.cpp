#include<iostream>

#include "Exceptions.h"

void verifyJob(const int gpuCerute, const int gpuDisponibile) {
    if (gpuCerute>gpuDisponibile) {
        throw JobTooBigException("bert",gpuCerute,gpuDisponibile);
    }
    std::cout<<"Jobul Incape\n";
}

int main() {
    try {
        verifyJob(2,4);
        verifyJob(8,4);
        std::cout<<"Linia NU se execcuta\n";
    }
    catch (const SimException& e) {
        std::cout<<"Prins: "<<e.what()<<'\n';
    }
    try {
        throw DuplicateJobException("bert");
    } catch (const SimException& e) {
        std::cout << "Prins: " << e.what() << '\n';
    }

    try {
        throw InvalidInputException("asteptam un numar");
    } catch (const std::exception& e) {
        std::cout << "Prins ca std::exception: " << e.what() << '\n';
    }

    return 0;
}



