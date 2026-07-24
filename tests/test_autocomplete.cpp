#include "search/autocomplete_index.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
int failures=0;void expect(bool c,const char* m){if(!c){std::cerr<<"FAIL: "<<m<<'\n';++failures;}}
void populate(search::AutocompleteIndex& i){i.insert({1,"Apple iPhone 15",100});i.insert({2,"Apple Watch",80});i.insert({3,"Apple AirPods",120});i.insert({4,"Apricot Jam",40});i.insert({5,"Application Notebook",80});}
int main(){
 {search::AutocompleteIndex i(4,8);populate(i);auto r=i.search("apple",3);expect(r.size()==3,"three apple results");expect(r[0].id==3,"AirPods first");expect(r[1].id==1,"iPhone second");expect(r[2].id==2,"Watch third");}
 {search::AutocompleteIndex i(4,8);populate(i);auto r=i.search("  APPLE   A",10);expect(r.size()==1&&r[0].id==3,"normalisation");}
 {search::AutocompleteIndex i(4,8);populate(i);auto r=i.search("app",10);std::size_t w=0,n=0;for(std::size_t x=0;x<r.size();++x){if(r[x].id==2)w=x;if(r[x].id==5)n=x;}expect(w<n,"tie break by name");}
 {search::AutocompleteIndex i(4,8);populate(i);(void)i.search("apple",3);expect(i.increment_frequency(2,100),"update exists");expect(i.search("apple",3)[0].id==2,"cache invalidation");}
 {search::AutocompleteIndex i(4,8);populate(i);expect(i.search("zzzz",10).empty(),"unknown prefix");expect(i.search("",2).size()==2,"empty prefix global top");expect(i.search("apple",0).empty(),"zero limit");}
 {search::AutocompleteIndex i(4,8);populate(i);bool threw=false;try{i.insert({1,"Duplicate",1});}catch(const std::invalid_argument&){threw=true;}expect(threw,"duplicate rejected");}
 if(!failures)std::cout<<"All autocomplete tests passed\n";return failures?EXIT_FAILURE:EXIT_SUCCESS;}
