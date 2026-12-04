#!/bin/sh

#dir='hydro_crust_w050_GHF150_ilmenit_1000_WHR'
#mkdir ~/HydrothermalFoam_runs/$dir
#rm -rf ~/HydrothermalFoam_runs/$dir/VTK
foamToVTK -region hydro
foamToVTK -region crust

#rm -rf ~/HydrothermalFoam_runs/$dir
#cp -rf VTK ~/HydrothermalFoam_runs/$dir

pvpython extract_HF.py 
pvpython extract_HF_crust.py

pvpython extract_temp_ave_xy.py
pvpython extract_temp_crust_ave_xy.py
pvpython extract_HF_ave_xy.py

cp write_pvd2txt_hydro_G.py VTK
cp write_pvd2txt_crust_G.py VTK
cp write_pvd2txt_hydro_G_last.py VTK
cp write_pvd2txt_crust_G_last.py VTK

cd VTK
pvpython write_pvd2txt_hydro_G.py
pvpython write_pvd2txt_crust_G_last.py
pvpython write_pvd2txt_crust_G.py
pvpython write_pvd2txt_hydro_G_last.py
