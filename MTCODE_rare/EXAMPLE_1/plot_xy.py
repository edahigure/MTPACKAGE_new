#!/usr/bin/env python
from scipy.interpolate import griddata
import numpy as np
import matplotlib.pyplot as plt
import matplotlib.pyplot as plt_2

import math   # This will import math module

import sys


argv=sys.argv
file_in=argv[1]



max_x=-1000000000.
max_y=-1000000000.
min_y=100000000.
min_x=100000000.


with open(file_in) as f:
	x,y = [], []
	for l in f:
		row = l.split()
		x.append(float(row[0]))
		y.append(float(row[1]))
		if float(row[0])>max_x:
			max_x=float(row[0])			
		if float(row[0])<min_x:
			min_x=float(row[0])
		if float(row[1])>max_y:
			max_y=float(row[1])
		if float(row[1])<min_y:
			min_y=float(row[1])


print(min_x,max_x)
print(min_y,max_y)



plt_2.figure(2)
plt_2.plot(x,y)

plt.show()
plt_2.show()
