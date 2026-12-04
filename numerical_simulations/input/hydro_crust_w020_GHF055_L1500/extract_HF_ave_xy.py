from paraview.simple import *
import numpy as np
import glob
import re

# we just want to get heat flux at top.

filesvtk = sorted(glob.glob("VTK/hydro/*vtk"))
#filesvtk = 
files =  glob.glob("*/hydro/heatFlux")
file_num=[]
file_times=[]
filesT= []
for ti in range(0,len(files)):
    file_num.append(int(re.findall(r'\d+',files[ti])[0]))
    file_times.append(float(files[ti][:-15]))
    filesT.append( files[ti][0:-14] + 'T')

file_times2 = np.sort(file_times)
#filename=glob.glob("VTK/*_0.vtk")
filename = filesvtk[1]
reader = OpenDataFile(filename)

data = servermanager.Fetch(reader)
point_data = data.GetPointData()
npts = data.GetNumberOfPoints()
print(npts)
points = data.GetPoints()

values = []

for i in range(npts):
    values.append((points.GetData().GetValue(3*i),points.GetData().GetValue(3*i+1), points.GetData().GetValue(3*i+2), point_data.GetArray('heatFlux').GetValue(3*i),  point_data.GetArray('heatFlux').GetValue(3*i+1)))

dtype = [('x',float),('y',float),('z',float),('HFx',float),('HFy',float)]


file_out="out_grid.txt"
#ofile = open(file_out,'w')
#y = np.unique(a['y'])
#T_ave = y * 0


a = np.array(values, dtype=dtype)

#for i in range(len(a)):
#    ofile.write('%f\t%f\t%f\n' % (a[i][0], a[i][1], a[i][2]))

#ofile.close()




x = np.unique(a['x'])
#x = x[1:-1]
y = np.unique(a['y'])
z = np.unique(a['z'])
GHF_surf = np.zeros((len(files),len(x)))

nx = len(x)
ny = len(y)
nz = len(z)
#T_grid = np.reshape(a['T'],(nz,ny,nx))
HFx_grid = np.reshape(a['HFx'],(nz,ny,nx))
HFy_grid = np.reshape(a['HFy'],(nz,ny,nx))

X_grid = np.reshape(a['x'],(nz,ny,nx))
Y_grid = np.reshape(a['y'],(nz,ny,nx))
T_dep_ave = np.mean(HFy_grid[0,:,:],axis=1)
T_dep_avex = np.mean(HFx_grid[0,:,:],axis=0)
file_G="out_HF_ave.txt"
file_Gx="out_HF_ave_x.txt"
gfile = open(file_G,'w')
gfilex = open(file_Gx,'w')
gfile.write('%f\t' % -1)
gfilex.write('%f\t' % -1)

for j in range(len(y)):
    gfile.write('%f\t' % y[j])

gfile.write('\n')
#gfile.write('0.0\t')
gfile.write('%f\t' % file_times2[0])

for j in range(len(x)):
    gfilex.write('%f\t' % x[j])

gfilex.write('\n')
#gfilex.write('0.0\t')
gfilex.write('%f\t' % file_times2[0])

for j in range(len(y)):
    gfile.write('%f\t' % T_dep_ave[j])
gfile.write('\n')

for j in range(len(x)):
    gfilex.write('%f\t' % T_dep_avex[j])
gfilex.write('\n')

for ti in range(2,len(filesvtk)):
    reader = OpenDataFile(filesvtk[ti])
    data = servermanager.Fetch(reader)
    point_data = data.GetPointData()
    npts = data.GetNumberOfPoints()
    values = []
    gfile.write('%f\t' % file_times2[ti-1])
    gfilex.write('%f\t' % file_times2[ti-1])
    for i in range(npts):
        values.append((points.GetData().GetValue(3*i),points.GetData().GetValue(3*i+1), points.GetData().GetValue(3*i+2), point_data.GetArray('heatFlux').GetValue(3*i),  point_data.GetArray('heatFlux').GetValue(3*i+1)))
        #        values.append((points.GetData().GetValue(3*i),points.GetData().GetValue(3*i+1), points.GetData().GetValue(3*i+2), point_data.GetArray('T').GetValue(i)))
    aa = np.array(values, dtype=dtype)
    HFx_grid = np.reshape(aa['HFx'],(nz,ny,nx))
    HFy_grid = np.reshape(aa['HFy'],(nz,ny,nx))
    T_dep_ave = np.mean(HFy_grid[0,:,:],axis=1)
    T_dep_avex = np.mean(HFx_grid[0,:,:],axis=0)
    for j in range(len(y)):
        gfile.write('%f\t' % T_dep_ave[j])
    gfile.write('\n')
    for j in range(len(x)):
        gfilex.write('%f\t' % T_dep_avex[j])
    gfilex.write('\n')

gfile.close()
gfilex.close()
