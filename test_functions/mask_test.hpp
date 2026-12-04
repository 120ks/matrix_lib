#pragma once 
#include "mx.hpp"

namespace mach
{
    void mask_test()
    {   
        std::cout<<"testing masking\n"<<std::endl;
        std::cout<<"press enter to continue\n"<<std::endl;
        std::string s{};
        std::getline(std::cin, s);

        Matrix<int> matrix1{5, 5};
        Matrix<int> matrix2{5, 5};
        Matrix<double> matrix3{5, 10};

        matrix1.randomize_uniform(1, 10);
        matrix2.randomize_uniform(1, 10);
        matrix3.randomize_uniform(1, 10);
        
        auto matrix1_copy = matrix1.copy();

        std::cout<<"matrix1"<<std::endl;
        std::cout<<matrix1;

        std::cout<<"matrix2"<<std::endl;
        std::cout<<matrix2;

        std::cout<<"matrix3"<<std::endl;
        std::cout<<matrix3;

        std::getline(std::cin, s);

        std::cout<<"matrix1 values under 2.5 will be 3"<<std::endl;
        matrix1[matrix1<2.5] = 3;
        std::cout<<matrix1<<'\n'; 

        std::getline(std::cin, s);

        std::cout<<"matrix2 values that are under matrix 1 values will be *2"<<std::endl;
        matrix2[matrix2<matrix1] *=2;
        std::cout<<matrix2<<'\n';

        std::getline(std::cin, s);

        std::cout<<"matrix 3 values of left side under the values of right side will be 0 right side"<<std::endl;
        std::cout<<"using mask flag .M() for less syntax"<<std::endl;

        matrix3(sl{}, sl{0, 5}).M() < matrix3(sl{}, sl{5, 0}) = 0;
        std::cout<<matrix3<<'\n';

        std::getline(std::cin, s);

        std::cout<<"new matrix from the values of matrix1 vals over matrix 2 "<<std::endl;
        Matrix<int> matrix_trues = (matrix1[matrix1 > matrix2]);
        std::cout<<matrix_trues<<'\n';

        std::getline(std::cin, s);

        std::cout<<"logical operations"<<std::endl;
        std::cout<<"matrix1 values under matrix2 and over 3 will be 0 (&&)"<<std::endl;
        matrix1[(matrix1<matrix2) && (matrix1>3)] = 0;
        std::cout<<matrix1<<'\n';

        std::getline(std::cin, s);

        std::cout<<"same but reversed should make all in matrix1 be 0 (!)"<<std::endl;
        matrix1[!((matrix1<matrix2) && (matrix1>3))] = 0;
        std::cout<<matrix1;
        std::getline(std::cin, s);

        std::cout<<"gladly .copy() was used to create a copy of matrix1"<<std::endl;
        matrix1 = matrix1_copy;
        std::cout<<matrix1<<'\n';

        std::getline(std::cin, s);

        std::cout<<"last logical :  and (||) operator to make all values 3, 5 and 9 = 0"<<std::endl;
        matrix1[(matrix1==3) || (matrix1==5) || (matrix1==9)] = 0;
        std::cout<<matrix1<<'\n';

        
    }  




} // namespace mach
