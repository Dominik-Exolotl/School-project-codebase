#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 10 - Wavelet transform
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
###########################################################################
"""

import numpy as np
import pywt.data

#----------------------------------------------------------------------------
# Task 1:
#
# Download and test the WTutor1D application that is available at 
#
# https://cbia.fi.muni.cz/software/wtutor1d.html
#
#----------------------------------------------------------------------------    

# define a simple signal with four samples
sig = np.array([[1, 4, -3, 0]])

# perform 1-level decomposition using the built-in function 'dwt' 
# using Haar wavelet
[cA, cD] = pywt.dwt(sig, 'haar', mode='periodic')
print("approximation coefficients [A]= ",cA)
print("detail coefficients [D]= ", cD)

# Altenatively, we can perform 1-level decomposition using the built-in 
# function 'dwt' using Daubechies-2 wavelet. Pay attention to periodicity of 
# the results for Daubechies wavelets. You can ignore the repeated items in the
# 'cA' and 'cD' arrays. As a result, you get the expected length the output.
[cA, cD] = pywt.dwt(sig, 'db2', mode='periodic')
print("approximation coefficients [A]= ",cA)
print("detail coefficients [D]= ", cD)

# list the families of wavelets available
for family in pywt.families():
    print("%s family: " % family + ', '.join(pywt.wavelist(family)))
#%%    
#----------------------------------------------------------------------------
# Task 2:
#
# Perform two levels of decomposition of the given signal using the Haar 
# wavelet transform. 
#
# To this end, use pen and paper and follow the matrix-based approach.
#----------------------------------------------------------------------------    

# fetch the scaling and wavelet functions from the database (trim useless zeros
# and normalize the functions)
w = pywt.Wavelet('haar')
phi, psi, _ = w.wavefun(level=1)
phi = np.trim_zeros(phi)
phi /= np.linalg.norm(phi)
psi = np.trim_zeros(psi)
psi /= np.linalg.norm(psi)

# construct the matrix for the first level
Haar_1 = np.array([
        [phi[0], phi[1], 0, 0],
        [0, 0, phi[0], phi[1]],        
        [psi[0], psi[1], 0, 0],
        [0, 0, psi[0], psi[1]]])
    
# construct the matrix for the next level
Haar_next = np.array([
        [phi[0], phi[1], 0, 0],         
        [psi[0], psi[1], 0, 0],
        [0, 0, 1, 0],
        [0, 0, 0, 1]])    

# construct the matrix for 2-level decomposition    
Haar_0 = np.matmul(Haar_next, Haar_1)
    
# perform 2-level decomposition of the given signal
out = np.transpose(np.matmul(Haar_0, np.transpose(sig)))
print(out)

# compare the output with that of the built-in function 'wavedec'
print(pywt.wavedec(sig, 'haar', mode='periodic', level=2))
#%%
#----------------------------------------------------------------------------
# Task 3:
#
# Reconstuct the given signal using the inverse Haar wavelet transform. 
#
# To this end, follow the matrix-based approach.
#----------------------------------------------------------------------------    

rec_sig = np.zeros(sig.size)
print(rec_sig)

rec_sig = np.transpose(np.matmul(np.transpose(Haar_0), np.transpose(out)))

assert np.allclose(sig, rec_sig), 'Your solution is incorrect!'
print('Your solution is correct!')

#---------------------------------------------------------------------------
#%%
"""
Task for bonus points (*)

Perform 2-level wavelet decomposition and reconstruction using the Daubechies-2 
family of wavelets applied to a signal with eight samples. 
      
In particular, take the following steps:
      
1) Construct and pritn matrices 'A' and 'B' that are responsible for the first 
   and second level of decomposition, respectively.    
2) Using 'A' and 'B', construct and print a matrix 'M' responsible for the 
   2-level decomposition of a signal with eight samples.
3) Apply the matrix 'M' to an original signal [1, 0, 0, 0, 1, 0, -1, 0] and 
   print its 2-level decomposed counterpart.
4) Reconstruct the original signal from its decomposed counterpart and print it.

"""
       
# fetch the scaling and wavelet functions from the database (trim useless zeros
# and normalize the functions)
w = pywt.Wavelet('db2')
phi, psi, _ = w.wavefun(level=1)
phi = np.trim_zeros(phi)
phi /= np.linalg.norm(phi)
psi = np.trim_zeros(psi)
psi /= np.linalg.norm(psi)
