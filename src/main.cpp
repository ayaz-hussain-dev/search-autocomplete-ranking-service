#include "search/autocomplete_index.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
void load(search::AutocompleteIndex& index,const std::string& path){std::ifstream in(path);if(!in)throw std::runtime_error("failed to open "+path);std::string line;std::getline(in,line);while(std::getline(in,line)){std::stringstream s(line);std::string id,name,freq;if(!std::getline(s,id,','))continue;if(!std::getline(s,name,','))continue;if(!std::getline(s,freq))continue;index.insert({std::stoull(id),name,std::stoull(freq)});}}
void print(const std::vector<search::Product>& products){for(const auto& p:products)std::cout<<p.id<<'\t'<<p.frequency<<'\t'<<p.name<<'\n';}
int main(int argc,char** argv){try{search::AutocompleteIndex index;load(index,argc>1?argv[1]:"data/products.csv");if(argc>2){print(index.search(argv[2],argc>3?std::stoul(argv[3]):10));return 0;}std::cout<<"Loaded "<<index.product_count()<<" products. Enter a prefix.\n";std::string prefix;while(std::cout<<"> "&&std::getline(std::cin,prefix))print(index.search(prefix,10));return 0;}catch(const std::exception& e){std::cerr<<"error: "<<e.what()<<'\n';return 1;}}
