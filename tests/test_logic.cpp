#include <cassert>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "../firmware/revised/IntellTyre/AlertLogic.h"
int main(int argc,char**argv){
  assert(argc==2);std::ifstream f(argv[1]);assert(f.good());
  std::string line;std::getline(f,line);int n=0;
  while(std::getline(f,line)){
    if(line.empty())continue;
    std::stringstream ss(line);std::vector<std::string> a;std::string v;
    while(std::getline(ss,v,','))a.push_back(v);
    assert(a.size()==8);
    auto r=evaluateAlert(std::stol(a[1]),a[2]=="1",a[3]=="1");
    assert(r.valid==(a[4]=="1"));assert(r.low==(a[5]=="1"));
    assert(r.alarm==(a[6]=="1"));assert(r.message==a[7]);
    ++n;std::cout<<"PASS "<<a[0]<<"\n";
  }
  assert(n==14);std::cout<<n<<" C++ cases passed\n";
}
