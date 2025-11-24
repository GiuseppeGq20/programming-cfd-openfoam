#include "IOstreams.H"
#include "Random.H"
#include "List.H"
#include "scalar.H"
#include "label.H"
#include "vector.H"
#include "SubList.H"

using namespace Foam;

int main(){

    typedef List<scalar> scalarList;

    const label N = 5;
    // create a scalarList of N elements

    scalarList l1(N);

    // initialize with Zero

    l1 = Zero;

    // print the list
    
    Info << "l1:\n" << l1 << endl;

    // construct another scalarList with N elements all equals to 2 and print

    scalarList l2(N,2);
    Info<<"l2\n"<<l2<<endl;

    // copy this list in the first one

    l1=l2;

    // resize the first list to 2N elements

    l1.resize(2*N);
    Info<<"l1 resize\n"<<l1<<endl;

    // loop over the list and assign each element to a random number
    Random rng;
    for(auto& elem: l1)
    {
        elem = rng.sample01<scalar>();
    }

    // print the list
    Info<< "l1 random\n"<<l1<<endl;


    // perform an element wise operation between two lists

    l1.resize(N);
    scalarList l3(N,Zero);
    l1=One; l2=One;
    if (l1.size() == l2.size())
    {
        for(size_t i = 0; i<l1.size(); i++)
        {
            l3[i] = l1[i] + l2[i];
        }
    }
    else
    {
        Info << "list are not the same size" << endl;
    }

    Info << "l3\n" << l3 << endl;
    
    // assign the elements from i=0 to N/2 equal to 0 and copy the to another list
    l1=One;
    SubList(l1,N/2)=Zero;
    Info<<"l1 subList\n"<< l1 << endl;

    return 0;
}