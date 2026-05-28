#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 04 - Fourier transform
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
#
# useful functions:
# - from numpy.fft: fft, ifft, ifftshift
# - from scipy.signal.windows: gaussian
#
###########################################################################
"""

import numpy as np
import matplotlib.pyplot as plt
import scipy.signal.windows as filters


"""
Topic A - Discrete Fourier transform
"""

#----------------------------------------------------------------------------
# Task 1:
#
# Compute forward discrete Fourier transform of a signal f = [1, 2, 3, 5] 
# by hand. Avoid unnecessary calculations.
#
#----------------------------------------------------------------------------

# repeat Task 1 in NumPy to validate the manually computed result 
# define the original signal
f = np.array([1, 2, 3, 5])
print(f)

# compute forward discrete Fourier transform of the original signal
F = np.fft.fft(f, norm='ortho')
print(F)
#%%
#----------------------------------------------------------------------------
# Task 2:
#
# Zero the zero-frequency coefficient obtained in Task 1 and reconstruct
# the modified signal using inverse discrete Fourier transform. Discuss the
# difference between the original and modified signal in the spatial domain.
#
#----------------------------------------------------------------------------
F[0] = 0
new_f = np.fft.ifft(F)
print(new_f)
#%%
"""
Topic B - Correspondence between spatial and frequence domains
"""

#----------------------------------------------------------------------------
# Task 3:
#
# Inspect how Fourier transform behaves over Gauss and box functions with
# different parameters
#  
#----------------------------------------------------------------------------

# number of samples
N = 301

# generate a normalized Gauss function of the given standard deviation 
sig_gauss = filters.gaussian(N, std=3, sym=True)
sig_gauss /= np.sum(sig_gauss)

# shift its peak to the origin of the coordinate system
sig_gauss_for_fft = np.fft.ifftshift(sig_gauss)

# show the original (in blue) and zero-frequency-shifted (in orange) functions 
plt.figure()
plt.plot(sig_gauss)
plt.plot(sig_gauss_for_fft)

# compute forward discrete Fourier transform
F_sig_gauss = np.fft.fft(sig_gauss_for_fft, norm='ortho')

# show its original (in blue) and zero-frequency-centered (in orange) amplitude spectra
plt.figure()
plt.plot(np.abs(F_sig_gauss))
plt.plot(np.fft.fftshift(np.abs(F_sig_gauss)))

# show its original phase spectrum
plt.figure()
plt.plot(np.imag(F_sig_gauss))

#%%
#---------------------------------------------------------------------------

# generate a normalized box function of the given box half width 
box_half_width = 10
sig_box = np.zeros(N)
sig_box[N//2-box_half_width:N//2+box_half_width+1] = 1
sig_box /= np.sum(sig_box)

# shift its peak to the origin of the coordinate system
sig_box_for_fft = np.fft.ifftshift(sig_box)

# show the original (in blue) and zero-frequency-shifted (in orange) functions 
plt.figure()
plt.plot(sig_box)
plt.plot(sig_box_for_fft)

# compute forward discrete Fourier transform
F_sig_box = np.fft.fft(sig_box_for_fft, norm='ortho')

# show its original (in blue) and zero-frequency-centered (in orange) amplitude spectra
plt.figure()
plt.plot(np.abs(F_sig_box))
plt.plot(np.fft.fftshift(np.abs(F_sig_box)))

# show its original phase spectrum
plt.figure()
plt.plot(np.imag(F_sig_box))

#%%
#---------------------------------------------------------------------------

"""
Task for bonus points (*)

Compute forward Fourier transform of a pseudorandomly generated signal s 
using matrix multiplication (i.e., np.fft.fft(s) == np.matmul(A,s)).

"""

# generate a pseudorandom signal
rng = np.random.default_rng()
s = rng.integers(low=1, high=100, size=20)
s = np.array([1,2,3,5])

# build the transformation matrix
A = np.zeros((s.size, s.size), dtype=complex)

# PREPARE THE TRANSFORMATION MATRIX 'A' HERE
A += (1 / s.size ** 0.5)
for k in range(s.size):
    for m in range(s.size):
        A[k][m] *= np.e ** (-2 * np.pi * 1j * m * k / s.size)

# check the solution
assert np.allclose(np.matmul(A,s), np.fft.fft(s, norm='ortho')), "Your solution is incorrect!"
print("Your solution is correct!")

#%%