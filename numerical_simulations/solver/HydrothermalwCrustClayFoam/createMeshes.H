Foam::Info
    << "Create mesh for time = "
    << runTime.timeName() << Foam::nl << Foam::endl;

Foam::fvMesh mesh
(
    Foam::IOobject
    (
        "hydro",
        runTime.timeName(),
        runTime,
        Foam::IOobject::MUST_READ
    )
);

Foam::fvMesh mesh2
(
    Foam::IOobject
    (
        "crust",
        runTime.timeName(),
        runTime,
        Foam::IOobject::MUST_READ
    )
);
label crustInterface = mesh2.boundaryMesh().findPatchID("top");
label hydroInterface = mesh.boundaryMesh().findPatchID("bottom");
