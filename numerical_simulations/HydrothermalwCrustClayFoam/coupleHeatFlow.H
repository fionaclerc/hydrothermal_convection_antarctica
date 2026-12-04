volVectorField gradTccal = fvc::grad(Tc);
volVectorField gradThcal = fvc::grad(T);


fixedGradientFvPatchScalarField& gradThInterface = refCast<fixedGradientFvPatchScalarField>(Tc.boundaryFieldRef()[crustInterface]);
scalarField& gradTc =  gradThInterface.gradient();

//calculate the vector field of unit surface normals
surfaceVectorField unitNormals1 = mesh.Sf()/mesh.magSf();
surfaceVectorField unitNormals2 = mesh2.Sf()/mesh2.magSf();


const scalarField dh(1.0/mesh.boundary()[hydroInterface].deltaCoeffs());
const scalarField dc(1.0/mesh2.boundary()[crustInterface].deltaCoeffs());
const scalarField Thc(T.boundaryField()[hydroInterface].patchInternalField());
const scalarField Tcc(Tc.boundaryField()[crustInterface].patchInternalField());
const scalarField wh(kr.value()/dh);
const scalarField wc(krc.value()/dc);
const scalarField Tif((wh*Thc + wc*Tcc)/(wh + wc));


gradTc = (Tif - Tcc)/dc;

