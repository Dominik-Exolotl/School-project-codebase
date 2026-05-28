#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 06 - Fast discrete cosine transform, downsampling, upsampling
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
###########################################################################
"""

import numpy as np
import matplotlib.pyplot as plt
import scipy

"""
Topic A - Fast discrete cosine transform
"""

#----------------------------------------------------------------------------
# Task 1:
#
# Complete the implementation of fast forward discrete cosine transform of 
# a given input signal from scratch.
#
#----------------------------------------------------------------------------
#%%
def my_fdct(sig):
    '''
    Compute fast forward discrete cosine transform of the given input signal 
    from scratch. Assume that the lenght of the input signal is a power of 2.
    '''
    # check the length of the input signal
    assert sig.size and not(sig.size & (sig.size - 1)), 'The length of the input signal is not a power of 2!'
    augmented_sig = np.concatenate((sig[0::2], (sig[1::2])[::-1]))

    normalization = np.exp(1j) * np.arange(0, sig.size) * np.pi / (2 * sig.size)
    normalization[1:] *= np.sqrt(2)


    fourier_coeffs = scipy.fft.fft(augmented_sig, norm = 'ortho')
    cosine_transform = fourier_coeffs * normalization

    return cosine_transform.real

# compare the results of your implementation with the official one
rng = np.random.default_rng(0)
sig = rng.integers(low=0, high=100, size=256)
print(my_fdct(sig))
print(scipy.fftpack.dct(sig, norm='ortho'))
assert np.allclose(my_fdct(sig), scipy.fftpack.dct(sig, norm='ortho')), 'Your solution is incorrect!'
print('Your solution is correct!')
#%%
#---------------------------------------------------------------------------

"""
Topic B - Signal downsampling
"""
#----------------------------------------------------------------------------
# Task 2:
#
# Study the formation of an alias when sampling the original signal at an 
# insufficient sampling rate. What happens when setting 'sampling_step' 
# to 50, 100, and 290?
#
#----------------------------------------------------------------------------

# create the original signal
num_samples = 3000
freq = 30
orig_sig = np.sin(2 * np.pi * np.arange(0, num_samples) * freq / num_samples)

# display the original signal
plt.figure()
plt.plot(orig_sig)

# downsample the original signal at a given sampling rate 
sampling_rate = 50
downsampled_sig = orig_sig[::sampling_rate] 

# display the downsampled signal
plt.plot(np.arange(0, num_samples, sampling_rate), downsampled_sig,'o--')
#%%
#---------------------------------------------------------------------------

"""
Topic C - Signal upsampling
"""
#----------------------------------------------------------------------------
# Task 3:
#
# Design a filter that upsamples a given base signal using nearest-neighbor
# interpolation for a variable, yet integer upsampling factor.
#
#----------------------------------------------------------------------------

def my_upsampling(base_sig, upsampling_factor, kernel):
    
    # upsample the base signal without interpolation
    upsampled_sig = np.zeros(N * (base_sig.size - 1) + 1)
    upsampled_sig[::upsampling_factor] = base_sig[:]
    
    # calculate the unknown values using the given interpolation kernel
    out = scipy.ndimage.convolve1d(upsampled_sig, kernel, mode='constant')
    
    # display the upsampled signal without and with interpolation
    plt.figure()
    plt.subplot(2, 1, 1)
    plt.stem(upsampled_sig)
    plt.title('Upsampled signal without interpolation')
    plt.subplot(2, 1, 2)
    plt.stem(out)
    plt.title('Upsampled signal with interpolated sample values')
    plt.tight_layout()
    
# create a base signal
sig = np.array([1, 3, 7, -1, 14])

# set the upsampling factor
N = 10

# design a nearest-neighbor interpolation kernel
nn_kernel = np.array(np.repeat(1, N)) / 10 # IMPLEMENT CORRECTLY

# upsample the base signal
my_upsampling(sig, N, nn_kernel)
#%%
#---------------------------------------------------------------------------

"""
Task for bonus points (*)

Design a filter that upsamples a given base signal using linear interpolation 
for a variable, yet integer upsampling factor.

"""
# create a base signal
sig = np.array([1, 3, 7, -1, 14])

# set the upsampling factor
N = 10

# design a linear interpolation kernel
kernel = np.array(np.concatenate((np.arange(1, N+1), np.arange(1, N)[::-1]))) # IMPLEMENT CORRECTLY

# upsample the base signal
my_upsampling(sig, N, kernel)


# %%
