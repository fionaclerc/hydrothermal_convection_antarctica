from paraview.simple import *
import numpy as np
import glob
import re

# we just want to get heat flux at top.

files = glob.glob("*/crust/HFC")

file_num=[]
file_times=[]
for ti in range(0,len(files)):
    file_num.append(int(re.findall(r'\d+',files[ti])[0]))
    file_times.append(float(files[ti][:-15]))    


filename=glob.glob("VTK/hydro/*_0.vtk")

reader = OpenDataFile(filename)

data = servermanager.Fetch(reader)
point_data = data.GetPointData()
npts = data.GetNumberOfPoints()
print(npts)
points = data.GetPoints()

values = []

for i in range(npts):
    values.append((points.GetData().GetValue(3*i),points.GetData().GetValue(3*i+1), points.GetData().GetValue(3*i+2)))

dtype = [('x',float),('y',float),('z',float)]


file_out="out_grid.txt"
ofile = open(file_out,'w')


a = np.array(values, dtype=dtype)
for i in range(len(a)):
    ofile.write('%f\t%f\t%f\n' % (a[i][0], a[i][1], a[i][2]))

ofile.close()




x = np.unique(a['x'])
x = x[1:-1]
GHF_surf = np.zeros((len(files),len(x)))


file_G="out_GHF_crust.txt"
gfile = open(file_G,'w')
gfile.write('%f\t' % -1)
for ti in range(len(files)):
        gfile.write('%f\t' % file_times[ti])
        with open(files[ti]) as file:
                lines = [line.rstrip() for line in file]
        ind0=[]
        indf =[]
        for i in range(len(lines)):
                if (lines[i]=='('):
                        ind0.append(i)
                elif (lines[i]==')'):
                        indf.append(i)

        top_HFs = []
        for i in range(ind0[3]+1,indf[3]-1):
                h=lines[i].split('(')[-1].split(')')[0].split(' ')
                top_HFs.append(h[1])
                #gfile.write('%f',)
        GHF_surf[ti,:] = np.array(top_HFs,dtype=float)
gfile.write('\n')


for xi in range(len(x)):
        gfile.write('%f\t' % x[xi])
        for ti in range(len(files)):
                gfile.write('%f\t' % GHF_surf[ti,xi])
        gfile.write('\n')


gfile.close()
