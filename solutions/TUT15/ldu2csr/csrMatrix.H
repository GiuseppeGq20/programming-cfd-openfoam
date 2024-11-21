#ifndef Foam_csrMatrix_H
#define Foam_csrMatrix_H

#include "lduMatrix.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// Forward Declarations
class fvMesh;

/*---------------------------------------------------------------------------*\
                           Class csrMatrix Declaration
\*---------------------------------------------------------------------------*/


class csrMatrix
{
private:
    //- coefficients
    std::unique_ptr<scalarField> valuePtr_;

    //- column indeces
    std::unique_ptr<scalarField> colIndPtr_;

    //- row indeces
    std::unique_ptr<scalarField> rowIndPtr_;

    const lduMesh& mesh; 	

    // Member Functions

    // Operations
        void convert
	(
	    const scalarField& diag, 
	    const scalarField& upper, 
	    const scalarField& lower
	); 

public:
    // Static Data

        // Declare name of the class and its debug switch
        ClassName("csrMatrix");

    // Constructors
        //- Construct from a fvScalarMatrix
        csrMatrix
	(
	    const lduMatrix& matrix
	);

    //- Destructor
    ~csrMatrix() = default;

    // Member Functions

    // Operations
        //- Matrix multiplication
        void Amul(scalarField& y, const scalarField& x) const;
};

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#ifdef NoRepository
    #include "csrMatrix.C"
#endif

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //

