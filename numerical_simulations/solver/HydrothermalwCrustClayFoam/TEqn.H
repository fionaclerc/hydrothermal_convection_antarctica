        fvScalarMatrix TEqn
        (
            fvm::ddt( Tc) 
          - (
              fvm::laplacian(krc/(rhoc * cpc), Tc, "laplacian(krc,Tc)")
            )
           ==
	   fvOptions(Tc)
	  
        );

        TEqn.relax();

        fvOptions.constrain(TEqn);

        TEqn.solve();

        fvOptions.correct(Tc);

