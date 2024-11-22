#include "array.H"


using namespace minifoam;

int main(){

    array<int> arr1(10,1);
    array<int> arr2(10,0);

    arr1 = arr2;

    std::cout<<arr1<<std::endl;

    return 0;
}