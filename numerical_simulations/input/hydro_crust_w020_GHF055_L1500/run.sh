#!/bin/sh
cd ${0%/*} || exit 1    # Run from this directory

# Source tutorial run functions
. $WM_PROJECT_DIR/bin/tools/RunFunctions

application=`getApplication`

./clean.sh
runApplication -s hydro    blockMesh -region hydro
runApplication -s crust    blockMesh -region crust
runApplication blockMesh
runApplication $application
