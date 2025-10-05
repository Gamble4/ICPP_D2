#include "src/D1.hpp"
#include <iostream>
#include <random>


void printVec(std::vector<int>& v)
{
    std::cout << "( ";
    for (int& i : v)
    {
        std::cout << i << ", ";
    }
    std::cout << ")\n";
}

int main(void)
{
    constexpr int npoints = 8;
    //std::cout << "please enter the length of set (int): ";
    //std::cin >> npoints;
    std::random_device rd;    
    std::uniform_int_distribution<int> dist(0, 9);
    int sample;
    
    std::set<int> set;
    std::vector<int> total;
    total.reserve(npoints);
    
    for (int i=0; i< npoints; i++)
    {        
        sample = dist(rd);
        total.push_back(sample);
        set.insert(sample);
    }
    
    std::cout << "generated numbers: \n" ;
    printVec(total);

    std::set<int>::iterator found_ubound, lbound = set.begin();
    std::cout << "set representation: \n";
    printSet( set.begin(), set.end()); 
    std::cout << "\n";

    for (;lbound != set.end();)
    {
        found_ubound = findCoherentSet(lbound, set.end());
        std::cout << "subset: ";        
        printSet( lbound, found_ubound);
        std::cout << " interval: ";
        printInterval(lbound, --found_ubound);
        std::cout << "\n";
        lbound = ++found_ubound;
    }


}
