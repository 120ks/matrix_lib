#pragma once 
#include "mx.hpp"

namespace mach
{
    void operator_test()
    {
        std::cout<<"operator testing\n"<<std::endl;
        std::cout<<"press enter to continue\n"<<std::endl;

        std::string s{};

        std::getline(std::cin, s);

        Matrix<int> matrix1{4, 4};
        Matrix<int> matrix2{4, 4};
        Matrix<double> matrix3{8, 8};

        matrix1.randomize_uniform(1, 10);
        matrix2.randomize_uniform(1, 10);
        matrix3.randomize_uniform(1, 10);

        std::cout<<"matrix1"<<std::endl;
        std::cout<<matrix1;

        std::cout<<"matrix2"<<std::endl;
        std::cout<<matrix2;

        std::cout<<"matrix3"<<std::endl;
        std::cout<<matrix3<<std::endl;

        std::getline(std::cin, s);

        std::cout<<"member +=, -= *= /= with single value on other side"<<std::endl<<std::endl;
        
        std::getline(std::cin, s);

        std::cout<<"matrix1 += 4"<<std::endl;
        matrix1 += 4;
        std::cout<<matrix1;

        std::getline(std::cin, s);

        std::cout<<"matrix1 -= 3"<<std::endl;
        matrix1 -= 3;
        std::cout<<matrix1;

        std::getline(std::cin, s);

        std::cout<<"matrix1 *= 6.5"<<std::endl;
        matrix1 *= 6.5;
        std::cout<<matrix1;

        std::getline(std::cin, s);

        std::cout<<"matrix1 /= 5"<<std::endl;
        matrix1 /= 5.0;
        std::cout<<matrix1;

        std::getline(std::cin, s);

        std::cout<<"binary operations between matrices with +, - * / and val"<<std::endl;
        std::cout<<"nota that with binary operations the larger type (int, double) -> double remains"<<std::endl<<std::endl;

        std::getline(std::cin, s);

        std::cout<<"matrix1 + 1.2"<<std::endl;
        std::cout<<matrix1+1.2;

        std::getline(std::cin, s);

        std::cout<<"matrix2 - 3"<<std::endl;
        std::cout<<matrix2 - 3;

        std::getline(std::cin, s);

        std::cout<<"matrix3 * 2"<<std::endl;
        std::cout<<matrix3 * 2;

        std::getline(std::cin, s);

        std::cout<<"matrix1 / 0.5"<<std::endl;
        std::cout<<matrix1 / 1.5;

        std::getline(std::cin, s);
        

        std::cout<<"member +=, -= *= /= with other mx on other side"<<std::endl;
        std::cout<<"note that on some operations the other side is larger / smaller by dims, but always divisible"<<std::endl<<std::endl;

        std::getline(std::cin, s);

        std::cout<<"matrix1 += matrix2"<<std::endl;
        matrix1 += matrix2;
        std::cout<<matrix1;

        std::getline(std::cin, s);

        std::cout<<"matrix3 -= matrix2"<<std::endl;
        matrix3 -= matrix2;
        std::cout<<matrix3;

        std::getline(std::cin, s);

        std::cout<<"matrix2 *= matrix2"<<std::endl;
        matrix2 *= matrix2.copy();
        std::cout<<matrix2;

        std::getline(std::cin, s);

        std::cout<<"matrix2 /= (matrix1+=1)"<<std::endl;
        matrix2 /= (matrix1+=1);
        std::cout<<matrix2;

        std::getline(std::cin, s);

        std::cout<<"binary operations between matrices with +, - * / and matrix"<<std::endl;
        std::cout<<"nota that with binary operations the larger type (int, double) -> double remains, also left side of dims"<<std::endl<<std::endl;

        std::getline(std::cin, s);

        std::cout<<"matrix1 + matrix2"<<std::endl;
        std::cout<<matrix1 + matrix2;

        std::getline(std::cin, s);

        std::cout<<"matrix2 - matrix3"<<std::endl;
        std::cout<<matrix2 - matrix3;

        std::getline(std::cin, s);

        std::cout<<"matrix3 * matrix1"<<std::endl;
        std::cout<<matrix3 * matrix1;

        std::getline(std::cin, s);

        std::cout<<"matrix1 / (matrix2 + 1)"<<std::endl;
        std::cout<<matrix1 / (matrix2 + 1);

        std::getline(std::cin, s);
    }
}
