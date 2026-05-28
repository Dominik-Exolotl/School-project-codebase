#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 01 - Quantization, Periodicity, Simple statistics
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
#
# useful functions:
# - from numpy: min, max, mean, std
# - from matplotlib.pyplot: bar, stem
#
###########################################################################
"""

import numpy as np
import matplotlib.pyplot as plt

"""
Topic A - Quantization

Given the discrete signal 's', derive the digital signal d2, d4, and d10 using 
quantization factor 2, 4, and 10, respectively.
"""
s = np.array([3.4,3.3,10.2,12.3,4.0,3.14,5.3,7.6,2.1,2.1,0.1,13.4,11.23,4.5])
x_values = np.arange(0,len(s))
plt.bar(x_values, s)
plt.show()

delta = 2
d2 = delta * (np.floor(s / delta) + 0.5)
plt.bar(x_values, d2)
plt.show()

delta = 4
d4 = delta * (np.floor(s / delta) + 0.5)
plt.bar(x_values, d4)
plt.show()

delta = 10
d10 = delta * (np.floor(s / delta) + 0.5)
plt.bar(x_values, d10)
plt.show()


"""
Topic B - Periodicity of popular functions

Change the period of sine function from standard 2*pi into a period of any
arbitrary length.
"""

plt.subplot(2, 1, 1)
samples = 20
x_values = np.arange(0, 2*np.pi, 2*np.pi/samples)
y_values = np.sin(x_values)
plt.stem(x_values, y_values)
plt.show()

plt.subplot(2, 1, 2)
x_values = np.arange(0, 2*np.pi, 2*np.pi/samples)
y_values = np.sin(2*np.pi*x_values / 4)
plt.stem(x_values, y_values)

"""
Topic C - Simple statistics

Compute range (min, max), mean and standard deviation for signal 's'
"""
#%%
s_max = np.max(s)
s_min = np.min(s)
s_mean = np.mean(s)
s_sd = np.mean(np.abs(s - s_mean))
print(s_max, s_min, s_mean, s_sd)

#---------------------------------------------------------------------------

"""
Task for bonus points (*)

Without using the build-in functions (such as numpy.histogram or scipy.stats.histogram),
compute the normalized histogram of digital signals d2, d4, and d10 and plot them as 
bar charts. The x-axis will start at the minimum value and stop at the maxium value 
present in the input signal. The bin size is 1. The expected output is attached in the
form of images.
"""

def my_histogram(digital_signal):
    s_min, s_max = int(np.min(digital_signal)), int(np.max(digital_signal))
    aux = [0 for _ in range(s_min, s_max + 1)]
    x_values = np.arange(s_min, s_max + 1)
    for val in digital_signal:
        aux[int(val) - s_min] += 1
    ans = np.array(aux)
    res = ans / len(digital_signal)
    plt.bar(x_values, res)
    plt.xticks(x_values)

#%%
my_histogram(d2)
#%%
my_histogram(d4)
#%%
my_histogram(d10)

# %%
