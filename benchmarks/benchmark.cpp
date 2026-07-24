#include "search/autocomplete_index.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
int main(int argc,char** argv){std::size_t products=argc>1?std::stoull(argv[1]):100000;std::size_t queries=argc>2?std::stoull(argv[2]):20000;search::AutocompleteIndex index(1024,32);for(std::size_t i=0;i<products;++i)index.insert({i+1,"Product "+std::to_string(i)+" Category "+std::to_string(i%50),(i*2654435761ULL)%100000});std::mt19937 gen(42);std::uniform_int_distribution<int> d(0,9);auto start=std::chrono::steady_clock::now();std::size_t returned=0;for(std::size_t i=0;i<queries;++i)returned+=index.search("product "+std::to_string(d(gen)),10).size();auto end=std::chrono::steady_clock::now();double us=std::chrono::duration<double,std::micro>(end-start).count();std::cout<<std::fixed<<std::setprecision(3)<<"products="<<products<<"\nqueries="<<queries<<"\nmean_query_us="<<us/queries<<"\napprox_memory_mb="<<index.approximate_memory_bytes()/1024.0/1024.0<<"\nresults_returned="<<returned<<'\n';}
