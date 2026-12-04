#pragma once

#include "mx.hpp"
#include <chrono>
#include <iostream>
#include <algorithm>
#include <iostream>
#include <thread>
#include <set>

namespace mach
{
    void test_threads()
    {   
        std::cout<<"thread testing\n"<<std::endl;
        std::cout<<"press enter to continue\n"<<std::endl;
        std::string s{};
        std::getline(std::cin, s);

        Matrix<double> matrix1{10, 10, 1};
        auto view1 = matrix1.V();
        auto view2 = matrix1.V();


        std::cout<<"the matrix only uses locking in the view safety management to prevent id mismatches\n";
        std::cout<<"otherwise the matrix lib does not lock any matrices for freedom to do a multitude of programs\n";
        std::cout<<"it does however offer few tools to help locking the matrix/view for when needed\n"<<std::endl;
        std::getline(std::cin, s);
        std::cout<<"matrix.get_mutex() returns the lock of matrix \n";
        std::cout<<"matrix_view.get_mutex() returns the lock of matrix view it is pointing at\n";
        std::getline(std::cin, s);
        std::cout<<"running two sets of different operations on the matrix 1000 times, if the matrix is all ones the test worked \n";
        std::getline(std::cin, s);

        auto f_ptr1 = [&view1](){
            for(int i{} ; i<1000 ; i++){
                std::lock_guard<std::mutex> lock(view1.get_mutex());
                view1 *= 3;
                view1 /= 3;
                view1 += 10;
                view1 -=10;
            }
        };

        auto f_ptr2 = [&view1](){
            for(int i{} ; i<1000 ; i++)
            {
                std::lock_guard<std::mutex> lock(view1.get_mutex());
                view1 -=5;
                view1 += 5;
                view1 /= 6;
                view1 *= 6;
            }
        };

        std::thread t1(f_ptr1);
        std::thread t2(f_ptr2);

        t1.join();
        t2.join();

        std::cout<<matrix1;

        std::cout<<"also we can test what happens when we create multiple matrices at the same time\n";
        std::cout<<"the id system should lock and allow id's to be unique\n";

        std::getline(std::cin, s);

        std::vector<Matrix<int>> v1;
        std::vector<Matrix<int>> v2;
        std::vector<Matrix<int>> v3;
    
        std::cout<<"the id system should lock and allow id's to be unique\n";
        std::cout<<"if the id's are all different, the lock worked\n";

        std::getline(std::cin, s);

        auto f_ptr3 = [&](){
            for(int i{} ; i<10 ; i++)
            {   
                v1.emplace_back(10,1,0);
            }
        };
        auto f_ptr4 = [&](){
            for(int i{} ; i<10 ; i++)
            {
                v2.emplace_back(10000,1000,0);
            }
        };
        auto f_ptr5 = [&](){
            for(int i{} ; i<10 ; i++)
            {
                v3.emplace_back(178,10,0);
            }
        };

        std::thread t3(f_ptr3);
        std::thread t4(f_ptr4);
        std::thread t5(f_ptr5);

        t3.join();
        t4.join();
        t5.join();

        std::set<long long> set{};

        for(auto& m : v1){
            
            set.insert(m.get_id());
            auto num = m.get_id();
            std::cout<<num<<' ';
            
        }
        std::cout<<'\n';
        for(auto& m : v2){
            set.insert(m.get_id());
            auto num = m.get_id();
            std::cout<<num<<' ';
            
        }

        std::cout<<'\n';
        for(auto& m : v3){
            set.insert(m.get_id());
            auto num = m.get_id();
            std::cout<<num<<' ';
        }
        std::cout<<'\n';
        std::cout<<"there are "<<set.size()<<" unique id's out of 30 matrices created";
    }

    void devep_test_ground()
    {   
        Matrix<float> matrix{5, 6, 2};
        matrix.randomize_uniform(-10, 10);
        std::cerr<<matrix;
        std::cerr<<matrix.rolling_mean(2);

    };

    void test_data_manip(){
        Matrix<double> matrix{6, 6, 0};
        matrix.randomize_uniform(-4, 10);
        std::cout<<matrix;

        std::cout<<"sum\n";
        std::cout<<matrix.sum()<<'\n'<<'\n';
        
        std::cout<<"row_sum\n";
        std::cout<<matrix.row_sum();

        std::cout<<"col_sum\n";
        std::cout<<matrix.col_sum();

        std::cout<<"mean\n";
        std::cout<<matrix.mean()<<'\n'<<'\n';
        
        std::cout<<"row_mean\n";
        std::cout<<matrix.row_mean();

        std::cout<<"col_mean\n";
        std::cout<<matrix.col_mean();
        
        std::cout<<"var\n";
        std::cout<<matrix.var()<<'\n'<<'\n';
        
        std::cout<<"row_var\n";
        std::cout<<matrix.row_var();

        std::cout<<"col_var\n";
        std::cout<<matrix.col_var();

        std::cout<<"std\n";
        std::cout<<matrix.std()<<'\n'<<'\n';
        
        std::cout<<"row_std\n";
        std::cout<<matrix.row_std();

        std::cout<<"col_std\n";
        std::cout<<matrix.col_std();

        std::cout<<"min\n";
        std::cout<<matrix.min()<<'\n'<<'\n';
        
        std::cout<<"row_min\n";
        std::cout<<matrix.row_min();

        std::cout<<"col_min\n";
        std::cout<<matrix.col_min();

        std::cout<<"max\n";
        std::cout<<matrix.max()<<'\n'<<'\n';
        
        std::cout<<"row_max\n";
        std::cout<<matrix.row_max();

        std::cout<<"col_max\n";
        std::cout<<matrix.col_max();

        std::cout<<"min_max // 0-1\n";
        std::cout<<matrix.copy().min_max(0, 1);

        std::cout<<"z_scores\n";
        std::cout<<matrix.copy().z_scores();

        std::cout<<"robust_scale\n";
        std::cout<<matrix.copy().robust_scale();

        std::cout<<"robust_z\n";
        std::cout<<matrix.copy().robust_z(0.1, 0.9);

        std::cout<<"batch_norm\n";
        std::cout<<matrix.copy().batch_norm();

        std::cout<<"layer_norm scale\n";
        std::cout<<matrix.copy().layer_norm();

        std::cout<<"group_norm // two groups \n";
        std::cout<<matrix.copy().group_norm(2);

        std::cout<<"abs\n";
        std::cout<<matrix.copy().abs();

        std::cout<<"rank //ascending = true, duplicates share rank = true\n";
        std::cout<<matrix.copy().rank(true, true);

        std::cout<<"quantile\n";
        std::cout<<matrix.copy().quantile();

        std::cout<<"bucket // b = 6\n";
        std::cout<<matrix.copy().bucket(6);

        std::cout<<"fit_gaussian\n";
        std::cout<<matrix.copy().fit_gaussian();

        std::cout<<"clip //-2, 5\n";
        std::cout<<matrix.copy().clip(-2, 5);

        std::cout<<"clip_Q percerntiles//0.1, 0.9\n";
        std::cout<<matrix.copy().clip_Q(0.1, 0.9);

        std::cout<<"clip_to_zero // -0.3, 0.3 (z-scored) \n";
        std::cout<<matrix.copy().z_scores().clip_to_zero(-0.3, 0.3);

        std::cout<<"copy \n";
        std::cout<<matrix.copy();

        std::cout<<"shift_rows(-2) \n";
        std::cout<<matrix.copy().shift_rows(-2);

        std::cout<<"drop_nan_rows \n";
        std::cout<<matrix.copy().shift_rows(-2).drop_nan_rows();

        std::cout<<"shift_cols(2) \n";
        std::cout<<matrix.copy().shift_cols(2);

        std::cout<<"drop_nan_cols \n";
        std::cout<<matrix.copy().shift_cols(2).drop_nan_cols();

        std::cout<<"auto random mask \n";
        auto mask = matrix>0;
        std::cerr<<mask;

        std::cout<<"row_mask(true) //and \n";
        std::cerr<<mask.row_mask(true);

        std::cout<<"row_mask(false) \n";
        std::cerr<<mask.row_mask(false);

        std::cout<<"col_mask(true) \n";
        std::cerr<<mask.col_mask(true);

        std::cout<<"col_mask(or) \n";
        std::cerr<<mask.col_mask(false);

        std::cerr<<"matrix\n";
        std::cerr<<matrix;

        std::cout<<"new_from_rows({0, 2, 4}) \n";
        std::cerr<<matrix.new_from_rows({0, 2, 4});

        std::cout<<"new_from_cols({1, 2, 5}) \n";
        std::cerr<<matrix.new_from_cols({1, 2, 5});

        std::cout<<"ref_rows({1, 2, 4}) \n";
        std::cerr<<matrix.ref_rows({1, 2, 4});

        std::cout<<"ref_cols({1, 2, 4}) \n";
        std::cerr<<matrix.ref_cols({1, 2, 4});
    }   


    void flag_test(){

        Matrix<double> matrix{6, 6, 0};
        matrix.randomize_uniform(-4, 10);
        std::cout<<matrix;

        const Matrix<double> const_matrix{matrix*1.5};

        std::cout<<"matrix.M() < 1.5 = -1\n";
        matrix.M() < 1.5 = -1;
        std::cout<<matrix;

        std::cout<<"matrix.RMA() <8 //rows where all vals are under 8\n";
        std::cout<<(matrix.RMA() < 8);

        std::cout<<"matrix.RMO() >8 //rows where atleast one col has val over 8\n";
        std::cout<<(matrix.RMO() > 8);

        std::cout<<"matrix.CMA() <8 //cols where all vals are under 8\n";
        std::cout<<(matrix.CMA() < 8);

        std::cout<<"matrix.CMO() >8 //cols where atleast one row has val over 8\n";
        std::cout<<(matrix.CMO() > 8);

        std::cerr<<"const_matrix\n";
        std::cout<<const_matrix;

        std::cerr<<"matrix\n";
        std::cout<<matrix;

        std::cout<<"also work on const, return non mutable references to matrices\n";
        std::cout<<"matrix.M() < const_matrix = const_matrix.M() >= matrix;\n";
        matrix.M() < const_matrix = const_matrix.M()>=matrix;
        std::cout<<matrix;

        std::cout<<"const_matrix.RMA() <11 //rows where all vals are under 11\n";
        std::cout<<(const_matrix.RMA() < 11);

        std::cout<<"const_matrix.RMO() >11 //rows where atleast one col has val over 11\n";
        std::cout<<(const_matrix.RMO() > 11);

        std::cout<<"const_matrix.CMA() <11 //cols where all vals are under 11\n";
        std::cout<<(const_matrix.CMA() < 11);

        std::cout<<"const_matrix.CMO() >11 //cols where atleast one row has val over 11\n";
        std::cout<<(const_matrix.CMO() > 11);

    }


    void cov_and_corr(){

        Matrix<float> matrix{6, 6, 0};
        matrix.randomize_uniform(-4, 10);

        Matrix<float> matrix2{6, 6, 0};
        matrix2.randomize_uniform(-4, 10);

        std::cerr<<"matrix\n";
        std::cerr<<matrix;

        std::cerr<<"matrix2\n";
        std::cerr<<matrix2;
        
        std::cerr<<"all default samples, add 0 to arguments for full population\n\n";

        std::cerr<<"matrix.cov(matrix2)\n";
        std::cerr<<matrix.cov(matrix2)<<'\n'<<'\n';

        std::cerr<<"matrix.cov_matrix() \n";
        std::cerr<<matrix.cov_matrix();

        std::cerr<<"matrix.row_cov(matrix2)// covariance between rows cov(row i, row j) \n";
        std::cerr<<matrix.row_cov(matrix2);

        std::cerr<<"matrix.col_cov(matrix2)\n";
        std::cerr<<matrix.col_cov(matrix2); 

        std::cerr<<"matrix.corr(matrix2)\n";
        std::cerr<<matrix.corr(matrix2)<<'\n'<<'\n';

        std::cerr<<"matrix.auto_corr(lag = 1) \n";
        std::cerr<<matrix.auto_corr(1)<<'\n'<<'\n';

        std::cerr<<"matrix.row_corr(matrix2)\n";
        std::cerr<<matrix.row_corr(matrix2);

        std::cerr<<"matrix.col_corr(matrix2)\n";
        std::cerr<<matrix.col_corr(matrix2);
    }

        void searching(){
            Matrix<double> matrix{6, 6, 0};
            matrix.randomize_uniform(-4, 10);
            std::cout<<matrix;
            const Matrix<double> const_matrix{matrix};


            std::cerr<<"all returned values / matrices are references and they can be used to change the values\n\n";
            std::cerr<<"upper is for non const, lower for const\n\n";

            std::cerr<<"min()\n";
            std::cerr<<matrix.min()<<'\n';
            std::cerr<<const_matrix.min()<<'\n';

            std::cerr<<"max()\n";
            std::cerr<<matrix.max()<<'\n';
            std::cerr<<const_matrix.max()<<'\n';

            std::cerr<<"row_min()\n";
            std::cerr<<matrix.row_min();
            std::cerr<<const_matrix.row_min();

            std::cerr<<"col_min()\n";
            std::cerr<<matrix.col_min();
            std::cerr<<const_matrix.col_min();

            std::cerr<<"row_max()\n";
            std::cerr<<matrix.row_max();
            std::cerr<<const_matrix.row_max();

            std::cerr<<"col_max()\n";
            std::cerr<<matrix.col_max();
            std::cerr<<const_matrix.col_max();

            std::cerr<<"closest(0)\n";
            std::cerr<<matrix.closest(0)<<'\n';
            std::cerr<<const_matrix.closest(0)<<'\n';

            std::cerr<<"changing values to 1.2345 for all selected values\n\n";

            std::cerr<<"min()\n";
            matrix.min() = 1.2345;
            std::cerr<<matrix<<'\n';

            std::cerr<<"max()\n";
            matrix.max() = 1.2345;
            std::cerr<<matrix<<'\n';

            std::cerr<<"row_min()\n";
            matrix.row_min() = 1.2345;
            std::cerr<<matrix<<'\n';

            std::cerr<<"col_max()\n";
            matrix.col_max() = 1.2345;
            std::cerr<<matrix<<'\n';

            std::cerr<<"closest(0) is\n";
            std::cerr<<matrix.closest(0)<<'\n';

            auto& closest = matrix.closest(0) = 1.2345;
            std::cerr<<"same position is now\n";
            std::cerr<<closest<<'\n';
            std::cerr<<matrix<<'\n';
        }   


    void test_rolling(){
        Matrix<double> matrix{6, 6, 0};
        matrix.randomize_uniform(-4, 10);
        std::cerr<<matrix<<'\n';


        //TEST: test rolling here
        std::cout<<matrix;

    }

}

