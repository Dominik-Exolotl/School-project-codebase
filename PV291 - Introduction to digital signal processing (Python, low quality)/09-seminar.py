#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 09 - Linear recursive filters
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
###########################################################################
"""

import time
import numpy as np
import matplotlib.pyplot as plt

#--------------------------------------------------------------------------
# Task 1 
#
# Let 'g1' be a box filter defined as a kernel
#
# g1 = [*1* 1 1 1 1 1 ... 1]
#  
# of length N with a designated sample as a reference/zero position.
# Further, let 'g2' be a linear resursive filter defined by the formula:
#
#  g2: h(k) = h(k-1) + f(k) - f(k-N)
# 
# Using pen and paper, prove the equivalence of 'g1' a 'g2'.
#--------------------------------------------------------------------------

#%%
#--------------------------------------------------------------------------
# Task 2
#
# Implement the recursive version of a simple box filter from the lecture:
#
# g2: h(k) = h(k-1) + f(k) - f(k-N)
#
# Use zero boundary conditions.
#--------------------------------------------------------------------------

M=100000 # length of signal
N = 50 # size of kernel

# random generation of the signal
rng = np.random.default_rng()
values = rng.integers(low=1, high=10, size=M)

# standard convolution
tic = time.time()
output_FIR = np.zeros(len(values))
for k in range(len(values)):
    accum = 0
    for l in range(N):
        if k>=l:
            accum += values[k-l]    
    output_FIR[k] = accum
toc = time.time()
print("FIR filter: ", toc-tic, 'sec elapsed')

# recursive version
tic = time.time()
output_IIR = np.zeros(len(values))

for i in range(len(values)):
    output_IIR[i] = (output_IIR[i-1] if i > 0 else 0) + values[i] - (values[i - N] if i >= N else 0)

print(output_FIR)
print(output_IIR)

toc = time.time()
print("IIR filter: ", toc-tic, 'sec elapsed')    

assert np.allclose(output_FIR,output_IIR), "The results are NOT equal."
print("The results are equal.")
#%%
#--------------------------------------------------------------------------
# Task 3
#
# Compare the recursive Gaussian with the standard Gaussian.
# 'sigma' is the only one parameter
#--------------------------------------------------------------------------

length = 100
sigma = 500 # change sigma here

# all other parameters are derived from sigma
alfa = np.exp(-1/(2*(sigma**2)))
k = 1/(sigma*np.sqrt(2*np.pi))
p = (alfa/2)*(3-alfa**2 - np.sqrt(9-6*alfa**2-3*alfa**4))
b1 = -3*p
b2 = 3*p**2
b3 = -p**3
a1 = alfa - 3*p
a2 = alfa**4 - 3*alfa*p + 3*p**2
a3 = a1 - b1
a4 = a2 - b2
a5 =  -b3

f = np.zeros(2*length+1)
f[length]=1
h_plus = np.zeros(2*length+1)
h_minus = np.zeros(2*length+1)

# left to right (causal part of the filter)
for n in range(4,2*length+1):
    h_plus[n] = k*(f[n] + a1*f[n-1] + a2*f[n-2]) - (b1*h_plus[n-1] + b2*h_plus[n-2] + b3*h_plus[n-3])

# right to left (anti-causal part of the filter)
for n in range((2*length+1)-4,-1,-1):
    h_minus[n] = k*(a3*f[n+1] + a4*f[n+2] + a5*f[n+3]) - (b1*h_minus[n+1] + b2*h_minus[n+2] + b3*h_minus[n+3])

# add causal and anti-causal parts together
h = h_plus + h_minus

# plot the results
x=np.arange(-length,length+1)
plt.plot(x, k*np.exp(-((x)**2)/(2*sigma**2)), label="Standard Gaussian")
plt.legend()
plt.plot(x, h, label="Recursive Gaussian")
plt.legend()
plt.show()
#%%
#--------------------------------------------------------------------------
# Bonus task
#
# Using pen and paper, prove that a convolution with kernel:
#
#    [1 1 *1* -1 -1 -1]
#
# and a recursive filter:
#    
#     g: h(k) = h(k − 1) + f(k + 2) − 2 * f(k − 1) + f(k − 4)
#
# perform the same operation. Submit your solution as a PDF file!
#--------------------------------------------------------------------------


