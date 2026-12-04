autoPtr<hydroThermo> pThermo(hydroThermo::New(mesh));
hydroThermo& thermo = pThermo();
thermo.validate(args.executable(), "h","T"); 

volScalarField& p=thermo.p();
volScalarField& T=thermo.T();

volVectorField U
(
    IOobject
    (
        "U",
        runTime.timeName(),
        mesh,
        IOobject::READ_IF_PRESENT,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedVector("U",dimensionSet(0,1,-1,0,0,0,0),vector::zero)
);

dimensionedScalar rho_rock=thermo.rho_rock();
dimensionedScalar cp_rock = thermo.cp_rock();
dimensionedScalar porosity0 = thermo.porosity();
dimensionedScalar kr = thermo.kr();
dimensionedScalar k0 = thermo.k0();
dimensionedScalar kpor = kr/cp_rock;



    IOdictionary transportProperties
    (
        IOobject
        (
            "transportProperties",
            runTime.constant(),
            mesh,
            IOobject::MUST_READ,
            IOobject::NO_WRITE
        )
    );

    dimensionedScalar b_sed
    (
        transportProperties.lookup("b_sed")
    );
    dimensionedScalar pmin( transportProperties.lookup("pmin"));
    dimensionedScalar dTdz( transportProperties.lookup("dTdz"));

    dimensionedScalar y0( transportProperties.lookup("y0"));
    dimensionedScalar por_min( transportProperties.lookup("por_min"));
    dimensionedScalar nk( transportProperties.lookup("nk"));
    dimensionedScalar t_glaciation( transportProperties.lookup("t_glaciation"));
    dimensionedScalar porosity1( transportProperties.lookup("porosity1"));
    dimensionedScalar clay_fraction( transportProperties.lookup("clay_fraction"));
    dimensionedScalar z_i( transportProperties.lookup("z_i"));
forAll(mesh.cells(),ii)
{
scalar y = mesh.C()[ii].component(1);
}

volVectorField heatFlux
(
    IOobject
    (
        "heatFlux",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    -kr*fvc::grad(T)
);



#include "readGravitationalAcceleration.H"
#include "readhRef.H"
#include "gh.H"


Info<< "Reading field p_rgh\n" << endl;
volScalarField p_rgh
(
    IOobject
    (
        "p_rgh",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    p - rho_rock*gh
);



label pRefCell = 0;
scalar pRefValue = 0.0;



// Porosity, one can specify uniform porosity in thermophysicalProperties, and also specify it like permeability
volScalarField porosity
(
    IOobject
    (
        "porosity",
        runTime.timeName(),
        mesh,
//        IOobject::NO_READ,
        IOobject::READ_IF_PRESENT,
        IOobject::AUTO_WRITE
    ),
    mesh,
    porosity0
);
// Permeability
volScalarField permeability
(
    IOobject
    (
        "permeability",
        runTime.timeName(),
        mesh,
        IOobject::READ_IF_PRESENT,
        IOobject::AUTO_WRITE
    ),
    k0 * porosity
);
//permeability = k0 * porosity;
// Fluid density
volScalarField rho
(
    IOobject
    (
        "rho",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    thermo.rho()
);
    
// fluid dynamic viscosity
volScalarField mu
(
    IOobject
    (
        "mu",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    thermo.mu()
);

//  specific heat of fluid
volScalarField Cp
(
    IOobject
    (
        "Cp",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    thermo.Cp()
);

//  thermal expansivity
volScalarField alphaP
(
    IOobject
    (
        "alphaP",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    thermo.alphaP()
);

//  compresibility
volScalarField betaT
(
    IOobject
    (
        "betaT",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    thermo.betaT()
);


volVectorField advHeatFlux
(
    IOobject
    (
        "advHeatFlux",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    U * T * rho * Cp
);


#include "compressibleCreatePhi.H"
