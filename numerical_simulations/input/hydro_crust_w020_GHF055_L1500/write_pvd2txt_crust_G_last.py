from paraview.simple import *
import numpy as np
import glob
import re
files = glob.glob("crust/*vtk")

file_num = []
nl = []
for ti in range(0,len(files)):
        nl.append(len(files[ti]))




nlstart = np.min(nl)-5
for ti in range(0,len(files)):
	if len(files[ti])>np.min(nl):
		file_num.append(int(files[ti][nlstart:nl[ti]-4]))


file_num_sorted = np.sort(file_num)
prestr = files[ti][0:nlstart]
poststr = files[ti][nl[ti]-4:]


#for ti in range(40, len(file_num_sorted)):
for ti in range(len(file_num)-1,len(file_num)):
#for ti in range(320,420):
    #for ti in range(0,len(file_num)):
	filename = "%s%d%s" % (prestr,file_num_sorted[ti],poststr)
	file_out = "out_Tc_%05d.txt" % (file_num_sorted[ti])
	ofile = open(file_out,'w')
	strs = ['Tc']
	#strs = ['U','T','heatFlux','p','permeability']
	reader = OpenDataFile(filename)
	data = servermanager.Fetch(reader)
	npts = data.GetNumberOfPoints()
	points = data.GetPoints()
	point_data = data.GetPointData()
	P = []
	x = []
	y = []
	qx = []
	K = []
	vx = []
	vy = []
	vz = []
	T = []
	values = []
	dtype = [('x',float),('y',float),('Tc',float)]
	#dtype = [('x',float),('y',float),('P',float),('qx',float),('qy',float),('K',float),('vx',float),('vy',float),('T',float),('qcx',float),('qcy',float)]
	for i in range(npts):
		values.append((points.GetData().GetValue(3*i), points.GetData().GetValue(3*i+1),point_data.GetArray("Tc").GetValue(i)))
		#values.append((points.GetData().GetValue(3*i), points.GetData().GetValue(3*i+1), point_data.GetArray("p").GetValue(i),point_data.GetArray("heatFlux").GetValue(3*i), point_data.GetArray("heatFlux").GetValue(3*i+1),  point_data.GetArray("permeability").GetValue(i), point_data.GetArray("U").GetValue(3*i), point_data.GetArray("U").GetValue(3*i+1), point_data.GetArray("T").GetValue(i), point_data.GetArray("advHeatFlux").GetValue(3*i), point_data.GetArray("advHeatFlux").GetValue(3*i+1) ))
	a = np.unique(np.array(values, dtype=dtype))
	a = np.sort(np.sort(a, order='x'), order='y')
	ax = []
	ay = []
#        ay_min = np.min()
#        print('len(a): %d \n' % len(a))
	for i in range(len(a)):
		if (a[i][0]==0.0):
			ax.append(a[i])
		if (a[i][1]==a[0][1]):
			ay.append(a[i])
#        print('len(ax): %d \n' % len(ax))
 #       print('len(ay): %d \n' % len(ay))
	if len(ax)*len(ay) != len(a):
		raise Exception('error with dimensions')
	#ofile.write('# POINTS: %d %d\n' % (len(ay), len(ax)))
	for i in range(len(a)):
		ofile.write('%g\t%g\t%g\n'% (a[i][0], a[i][1],a[i][2]))
		#ofile.write('%g\t%g\t%g\t%g\t%g\t%g\t%g\t%g\t%g\t%g\t%g\n' % (a[i][0], a[i][1], a[i][2], a[i][3], a[i][4], a[i][5], a[i][6], a[i][7], a[i][8], a[i][9], a[i][10]))
	ofile.close()
