#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 03 - Fourier analysis - part I
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
#
# useful functions: np.dot np.matmul
#
###########################################################################
"""

import numpy as np
import matplotlib.pyplot as plt
import scipy


"""
Topic A - Unitary matrices
"""

#----------------------------------------------------------------------------
# Task 1:
#
# Given the four vectors v1, v2, v3, v4 below:
# (1) check that these vectors are mutually orthogonal
# (2) build a unitary matrix A that defines the projection from standard basis
#     into the basis b={v1,v2,v3,v4}
# (3) perform a mapping of vector w=[1,2,3,4] from standard basis to 'b' and
#     back using matrix A and its inverse A^(-1), respectively.
#
#----------------------------------------------------------------------------

v1 = [1,1,1,1]
v2 = [1,-1,1,-1]
v3 = [1,1,-1,-1]
v4 = [1,-1,-1,1]

w = [1,2,3,4]
#%%
# (1) check orthogonality

#
def are_orthogonal(vector1, vector2):
    product = 0
    for i in range(len(vector1)):
        product += vector1[i] * vector2[i]
    return product == 0

print(are_orthogonal(v1, v2))
print(are_orthogonal(v1, v3))
print(are_orthogonal(v1, v4))
print(are_orthogonal(v2, v3))
print(are_orthogonal(v2, v4))
print(are_orthogonal(v3, v4))
print(np.dot(v1, v2))
#
#%%
# (2) build the matrix (normalized!)

#
A = 0.5 * np.array([v1, v2, v3, v4])
w2 = np.matmul(np.transpose(w), A)

#
#%%
# (3) perform mapping forth and back

#
w = np.matmul(np.transpose(A), w2)
print(w, w2)
#
#%%
#----------------------------------------------------------------------------
#
# Task 2
#
# Apply Fourier series expansion to signal 's'. Use 5 sin and cos functions
#
#----------------------------------------------------------------------------

# set the expected expansion level
level = 30  # original was 5, this is still not enough

# generate random signal
rng = np.random.default_rng(0)
s = rng.integers(low=0, high=100, size=300)/100.0
s = scipy.ndimage.convolve1d(s, np.ones(100)/100,mode='wrap')
plt.plot(s)

# prepare the expansion coefficients
a = np.zeros(level)
b = np.zeros(level)

# prepare the cos and sin functions (simplified and discrete)
cos_sequence = np.zeros((level,len(s)))
sin_sequence = np.zeros((level,len(s))) 

for freq in range(0,level):
    factor = 2*np.pi*freq/len(s)
    x_values = np.arange(0,len(s))
    cos_sequence[freq] = np.cos(factor*x_values)
    sin_sequence[freq] = np.sin(factor*x_values)
#%%
# compute the expansion coefficients 
# (do not forget to normalize the inner product to avoid boosting the signal)

#
for freq in range(0, level):
    a[freq] = (2/len(s))*np.dot(s, cos_sequence[freq])
    b[freq] = (2/len(s))*np.dot(s, sin_sequence[freq])
#
    
# show cos (discrete) functions used for an expansion
plt.figure()
for freq in range(0,level):
    plt.subplot(level,1,freq+1)
    plt.plot(cos_sequence[freq])
plt.tight_layout()

# show sin (discrete) function used for an expansion
plt.figure()
for freq in range(0,level):
    plt.subplot(level,1,freq+1)
    plt.plot(sin_sequence[freq])
plt.tight_layout()

# show result
plt.figure()
plt.subplot(2,1,1)
plt.stem(a)
plt.title('coefficients for "cos" components')
plt.subplot(2,1,2)
plt.stem(b)
plt.title('coefficients for "sin" components')
plt.tight_layout()

# show a backward composition of the original signal
r = a[0]/2

for freq in range(1,level):
    r += a[freq]*cos_sequence[freq] + b[freq]*sin_sequence[freq]

plt.figure()
plt.subplot(1,2,1)
plt.plot(s)
plt.title('original signal')
plt.subplot(1,2,2)
plt.plot(r)
plt.title('reconstructed signal')


#---------------------------------------------------------------------------
#%%
"""
Task for bonus points (*)

Generate an even function and show experimentally that it is expanded into 
cosine waves only. Do the same analogously for some odd function and sine 
waves. The expected output of this task is a code generating four plots:
(1) your own even function
(2) corresponding expansion coefficients
(3) you own odd function
(4) corresponding expansion coefficients

Tip: Think of evenness and oddness of functions in numpy array.
"""
# generate random values going from zero and mirror them to the left
# then do the same but while mirroring the negative values of the generated ones
# or Gaussian, supposedly

my_size = 300

def rand_function(my_size):
    rng = np.random.default_rng(1)
    s = rng.integers(low=0, high=100, size=my_size)/100.0
    s = scipy.ndimage.convolve1d(s, np.ones(100)/100,mode='wrap')
    plt.plot(s)
    return s

def get_coeffs(s, level):
    a = np.zeros(level)
    b = np.zeros(level)
    print("the following should reveal something")
    for freq in range(0, level):
        a[freq] = (2/len(s))*np.dot(s, cos_sequence[freq])
        b[freq] = (2/len(s))*np.dot(s, sin_sequence[freq])
        print(cos_sequence[freq], "\n", np.dot(s, cos_sequence[freq]), a[freq], b[freq])
    print("the following you already know...")
    print(a, b)
    print("What the actuall fuck?")

    r = a[0]/2

    for freq in range(1,level):
        r += a[freq]*cos_sequence[freq] + b[freq]*sin_sequence[freq]

    plt.figure()
    plt.subplot(1,2,1)
    plt.plot(s)
    plt.title('original signal')
    plt.subplot(1,2,2)
    plt.plot(r)
    plt.title('reconstructed signal')
    return a, b

s = rand_function(300)
even_f = np.zeros(300)
odd_f = np.zeros(300)
for i in range(-(my_size // 2), (my_size // 2)):
    even_f[i + my_size // 2] = s[np.abs(i)]
    odd_coeff = 1 if i == 0 or i / np.abs(i) == 1 else -1
    odd_f[i + my_size // 2] = odd_coeff * s[np.abs(i)] + (2 * s[0] if odd_coeff == -1 else 0)

plt.figure()
plt.plot(even_f)
plt.plot(odd_f)

odd_cos, odd_sin = get_coeffs(odd_f, level)
print(odd_f, odd_cos, odd_sin)
plt.figure()
plt.plot(odd_cos)
plt.plot(odd_sin)

even_cos, even_sin = get_coeffs(even_f, level)
plt.figure()
plt.plot(even_cos)
plt.plot(even_sin)

