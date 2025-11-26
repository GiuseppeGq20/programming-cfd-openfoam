#include "IOstreams.H"
#include "foamVersion.H"

using namespace Foam;

int main(){

    Info << "hello Foam, version: " << foamVersion::version  << endl;
    return 0;
}
