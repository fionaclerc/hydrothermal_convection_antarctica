
scalarField Thydro = T.boundaryFieldRef()[hydroInterface];
scalarField Tcrust = Tc.boundaryField()[crustInterface];
T.boundaryFieldRef()[hydroInterface] == Tcrust;

