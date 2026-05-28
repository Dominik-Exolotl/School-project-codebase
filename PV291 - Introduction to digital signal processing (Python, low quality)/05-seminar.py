#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 05 - Properties of Fourier transform
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
#
# useful functions:
# - from numpy.fft: fft, ifft, fftshift
# - from scipy.ndimage: convolve1d
#
###########################################################################
"""

import numpy as np
import matplotlib.pyplot as plt
import scipy

def sigprint(sig, mode='row'):
    """
    Customized print of signals as row or column vectors
    
    """
    if mode == 'row':
        print(sig)
    elif mode == 'col':
        print(sig[:, np.newaxis])
    else:
        print("Unsupported mode of printing!")

"""
Topic A - Basic properties of discrete Fourier transform
"""

# check the output of forward discrete Fourier transform for an even signal
even_sig = np.array([1, 2, 2, 4, 5, 7, 7, 5, 4, 2, 2])
F_even_sig = np.fft.fft(even_sig, norm='ortho')
sigprint(F_even_sig, mode='col')

# check the output of forward discrete Fourier transform for an odd signal
odd_sig = np.array([0, 1, 4, 8, -2, 2, -8, -4, -1])
F_odd_sig = np.fft.fft(odd_sig, norm='ortho')
sigprint(F_odd_sig, mode='col')

# generate a pseudorandom signal with 10 samples from the [0, 8] interval 
rng = np.random.default_rng(0)
rnd_sig = rng.integers(low=0, high=8, size=10)
sigprint(rnd_sig, mode='row')

# circularly shift the original signal by one position to the right
rolled_rnd_sig = np.roll(rnd_sig, 1)
sigprint(rolled_rnd_sig, mode='row')

# compute forward discrete Fourier transform for the original signal
F_rnd_sig = np.fft.fft(rnd_sig, norm='ortho')
sigprint(F_rnd_sig, mode='col')

# compute forward discrete Fourier transform for the shifted signal
F_rolled_rnd_sig = np.fft.fft(rolled_rnd_sig, norm='ortho')
sigprint(F_rolled_rnd_sig, mode='col')

# compare the magnitudes and phases of the corresponding frequency coefficients
sigprint(np.abs(F_rnd_sig) - np.abs(F_rolled_rnd_sig), mode='col')
sigprint(np.degrees(np.angle(F_rnd_sig)) - np.degrees(np.angle(F_rolled_rnd_sig)), mode='col')

#%%
"""
Topic B - Signal filtering using the convolution theorem
"""
#----------------------------------------------------------------------------
# Task 1:
#
# Design a low-pass filter that retains six lowest frequencies in a given 
# 1-D signal and zeroes the other frequencies. Using the created filter, filter
# the given signal in both the time and frequency domains, and compare the 
# outputs of both approaches.
#
# Note: Think over the boundary conditions used when applying the convolutional
# operator and the origin of the filter in the time and frequency domains. 
# You may find useful 'np.fft.fftshift()' and 'scipy.ndimage.convolve1d()'.
#
#----------------------------------------------------------------------------

# generate a pseurandom signal with 300 samples as input
rng = np.random.default_rng(0)
sig = rng.integers(low=0, high=100, size=300)/100.0
sig = scipy.ndimage.convolve1d(sig, np.ones(100)/100, mode='wrap')

# create the requested low-pass filter in the frequency domain
mask_freq = [1 for _ in range(6)] + [0 for _ in range(289)] + [1 for _ in range(5)]

# filter the input signal through the frequency domain
sig_filt_freq = np.fft.fft(sig) * mask_freq
sig_filt_freq = np.fft.ifft(sig_filt_freq)

# verify that the imaginary part of the input signal filtered through 
# the frequency domain is negligible
print(np.min(sig_filt_freq.imag), np.max(sig_filt_freq.imag))

# reconstruct the created low-pass filter in the time domain
mask_time = np.fft.ifft(mask_freq)
mask_time = np.fft.ifftshift(mask_time)

# verify that the imaginary part of the kernel in the time domain is negligible
print(np.min(mask_time.imag), np.max(mask_time.imag))

# filter the input signal in the time domain
sig_filt_time = scipy.ndimage.convolve1d(sig, mask_time)

# display the results and kernels
plt.figure()
plt.subplot(4,2,1)
plt.plot(sig)
plt.title('Input signal')

plt.subplot(4,2,3)
plt.plot(sig_filt_freq.real)
plt.title('The result of filtering through the frequency domain')

plt.subplot(4,2,4)
plt.plot(mask_freq)
plt.title('Kernel (Frequency domain)')

plt.subplot(4,2,5)
plt.plot(sig_filt_time)
plt.title('The result of filtering in the time domain')

plt.subplot(4,2,6)
plt.plot(mask_time.real)
plt.title('Kernel (Time domain)')

plt.subplot(4,2,7)
plt.plot(sig_filt_freq.real - sig_filt_time)
plt.title('Difference of filtering results')

plt.tight_layout()

#%%
#---------------------------------------------------------------------------

"""
Task for bonus points (*)

Complete the implementation of fast forward discrete Fourier transform of 
a given input signal from scratch.

"""

def my_fft(sig):
    
    '''
    Compute fast forward discrete Fouried transform of the given input signal 
    from scratch. Assume that the lenght of the input signal is a power of 2.
    '''
    # check the length of the input signal
    assert sig.size and not(sig.size & (sig.size - 1)), 'The length of the input signal is not a power of 2!'
    
    return np.zeros(sig.size, dtype='complex') # IMPLEMENT CORRECTLY
    
# compare the results of your implementation with the official one
rng = np.random.default_rng(0)
sig = rng.integers(low=0, high=100, size=256)
assert np.allclose(my_fft(sig), np.fft.fft(sig, norm='ortho')), 'Your solution is incorrect!'
print('Your solution is correct!')