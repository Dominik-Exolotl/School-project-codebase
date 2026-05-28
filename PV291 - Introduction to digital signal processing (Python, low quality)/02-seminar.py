#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 02 - Convolution and Linear filters
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
#
# useful functions:
# - from numpy: matmul, convolve, correlate
# - from mscipy.ndimage: convolve1d
#
###########################################################################
"""

import numpy as np
import matplotlib.pyplot as plt
import scipy

# helper function for plotting input, kernel and output
def show_plots(input_signal, kernel, output_signal):
    plt.figure()
    plt.subplot(2,2,1)
    plt.stem(input_signal)
    plt.xticks(np.arange(0,len(input_signal)))
    plt.title('input')
    plt.subplot(2,2,2)
    plt.stem(kernel)
    plt.xticks(np.arange(0,len(kernel)))
    plt.title('kernel')
    plt.subplot(2,1,2)
    plt.stem(output_signal)
    plt.xticks(np.arange(0,len(output_signal)))
    plt.title('output')


"""
Topic A - Convolution
"""

#----------------------------------------------------------------------------
# Task 1:
#
# Prove that discrete 1D convolution is a linear operator (use pen & paper).
#
#----------------------------------------------------------------------------

# Let's create a simple signal - just one impulse
#%%
s = np.zeros(16)
s[8]=1
plt.stem(s)
plt.xticks(np.arange(0,16))
#%%

# Create a 1D convolution kernel
kernel = np.array([1,2,3,4,5])

# Convolution according to the definition + zero boundary
out = np.convolve(s,kernel)

# Show to input versus output
show_plots(s, kernel, out)
#%%
# Add one more impluse in the vicinity of the first one
s[10]=1
s[0] = 1
s[1] = 2
s[6] = 1
s[4] = 4
s[12] = -2
s[5] = 0
out = np.convolve(s,kernel)
show_plots(s, kernel, out)
#%%

# Let's perfom the same operations as before for slightly modified signal
# and analyze what happens on the borders:
s = np.zeros(16)
s[0] = 1
s[15] = 1
plt.stem(s)
plt.xticks(np.arange(0,len(s)))
#%%



# Convolution according to the definition + zero boundary
out = np.convolve(s,kernel,mode='full')
show_plots(s, kernel, out)
#%%

# Convolution according to the definition + zero boundary + crop
out = np.convolve(s,kernel,mode='same')
show_plots(s, kernel, out)
#%%

# Convolution with periodic with boundary condition
out = scipy.ndimage.convolve1d(s,kernel,mode='wrap')
show_plots(s, kernel, out)
#%%

#----------------------------------------------------------------------------
#
# Task 2
#
# Question: What happens, if the input is a constant signal?
#
#----------------------------------------------------------------------------

s = np.zeros(16)
s += 1
out = np.convolve(s, kernel, mode = 'same') # scipy.ndimage.convolve1d(s,kernel,mode='wrap')
show_plots(s, kernel, out)
#%%

"""
Topic B - Correlation
"""

#----------------------------------------------------------------------------
#
# Task 3
#
# Implement NORMALIZED correlation:
# (a) Kernel si normalized.
# (b) Mean of both signal and kernel is equal to zero.    
#
#----------------------------------------------------------------------------

# prepare the signal (randomly generated)
rng = np.random.default_rng(0)
y_values = rng.integers(low=1, high=10, size=20)

# prepare a correlation kernel (crop from some position)
kernel = y_values[5:12]

# perform the normalized correlation

# COMPUTE THE OUPUT HERE:
nkernel = kernel/sum(kernel)
output = np.correlate(y_values - np.mean(y_values), nkernel - np.mean(nkernel), 'same')
# output = y_values - np.mean(y_values)
# output = [np.mean(y_values[i:min(len(y_values) - 1, i + 7)]) for i in range(12) - np.mean(y_values)]

plt.figure()
plt.subplot(3,1,1)
plt.stem(y_values)
plt.xticks(np.arange(0,len(y_values)))
plt.title('Input signal')

plt.subplot(3,3,5)
plt.stem(kernel)
plt.title('Correlation kernel')

plt.subplot(3,1,3)
plt.stem(output)
plt.xticks(np.arange(0,len(output)))
plt.title('Output')
plt.tight_layout()

#---------------------------------------------------------------------------
#%%
"""
Task for bonus points (*)

Design a matrix that implements the convolution with Gaussian kernel of length 5
using periodic boundary condition and that can be applied to any signal
of length 12.

"""
s = [4,4,5,2,6,3,7,8,2,4,1,0]

# PREPARE THE MATRIX HERE:
kernel = [1, 4, 6, 4, 1]
A = [[kernel[(j - i + 2) % 12] if i <= (j + 2) % 12 < i + 5 else 0 for j in range(12)] for i in range(12)]

np.matmul(A,s)

correct = scipy.ndimage.convolve1d(s,[1,4,6,4,1],mode='wrap')

# output = np.matmul(A, s)

# show_plots(s, kernel, output)
# show_plots(s, kernel, correct)
