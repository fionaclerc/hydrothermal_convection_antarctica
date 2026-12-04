/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 2011-2016 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------*/
 
/**
 * @file HydrothermalwCrustClayFoam.C
 * @brief The main program of HydrothermalwCrustClayFoam solver.
 * 
 * built on HydrothermalFoam V1 (Guo et al., 2020).
 * 
 * modified by Fiona Clerc to add a solid conductive underlying
 * crustal layer. Also custom permeability structure.
 */
#include "fvOptions.H"
#include "fvCFD.H"
#include "pimpleControl.H" 
#include "simpleMatrix.H"  //for investigating coefficients matrix
// new defined thermophysical model: hydroThermo, htHydroThermo, see libraries
#include "htHydroThermo.H"
//---------------------------------------------
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //
#define CREATE_MESH createMeshes.H 

int main(int argc, char *argv[])
{
    #include "postProcess.H"

    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMeshes.H"
    pimpleControl pimple(mesh);
    #include "createFields.H"
    #include "createCrustFields.H"
    #include "createTimeControls.H"
    #include "initContinuityErrs.H"
    // initialize pressure: correct initial hydrostatic pressure is very important!!!
    if(runTime.timeName()=="0")
    {
        Info<<"Initialize hydrostatic pressure"<<endl;
        #include "initpEqn.H"
        #include "updateProps.H"
        #include "initpEqn.H"
        Info<<"Initialize hydrostatic pressure end"<<endl;
    }
    // Get some constant values
    const scalar endTime( readScalar(runTime.controlDict().lookup("endTime")));
    const scalar sec_year = 86400*365;

    while (runTime.run())
    {
        #include "readTimeControls.H"
        #include "compressibleCourantNo.H"
        #include "setDeltaT.H"

        runTime++;

	#include "coupleHeatFlow.H"
	#include "TEqn.H"       
	#include "coupleTemperature.H"	
	#include "EEqn.H"
        #include "pEqn.H"
	#include "updateProps.H"        
        // ---------------------------------------
        runTime.write();
        
        #include "reportTotalExecutionTime.H"
    }

    Info<< "End\n" << endl;

    return 0;
}


// ************************************************************************* //
