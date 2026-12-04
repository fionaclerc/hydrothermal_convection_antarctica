
volScalarField Tc
(
    IOobject
    (
        "Tc",
        runTime.timeName(),
        mesh2,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh2
);

    IOdictionary transportProperties2
    (
        IOobject
        (
            "transportProperties",
            runTime.constant(),
            mesh2,
            IOobject::MUST_READ,
            IOobject::NO_WRITE
        )
    );

    dimensionedScalar krc
    (
        transportProperties2.lookup("krc")
    );

    dimensionedScalar cpc
    (
        transportProperties2.lookup("cpc")
    );

    dimensionedScalar rhoc
    (
        transportProperties2.lookup("rhoc")
    );

        fv::options& fvOptions(fv::options::New(mesh2));

if (!fvOptions.optionList::size())
{
     Info << "No finite volume options present" << endl;
}
   
volVectorField HFC
(
    IOobject
    (
        "HFC",
        runTime.timeName(),
        mesh2,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    -krc*fvc::grad(Tc)
);


