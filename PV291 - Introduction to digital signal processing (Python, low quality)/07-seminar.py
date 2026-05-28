#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 07 - Signal compression and decompression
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
#%%
"""
Topic A - Huffman coding
"""

#----------------------------------------------------------------------------
# Task 1:
#
# Construct a Huffman tree for the following quoted phrase:
#    
# "SHE SELLS SEA SHELLS ON THE SEA SHORE."
#
# For simplicity, work with absolute frequencies instead of relative ones!
#
# Hint: The absolute frequencies of individual characters are as follows:
# S - 8 occurrences        E - 7 occurrences        A - 2 occurrences   
# H - 4 occurrences        L - 4 occurrences        O - 2 occurrences
# N - 1 occurrence         T - 1 occurrence         R - 1 occurrence   
# Space - 7 occurrences    . - 1 occurrence
#----------------------------------------------------------------------------
# S - 00
#   - 010
# E - 011
# H - 100
# L - 101
# A - 1100
# O - 1101
# N - 11100
# T - 11101
# R - 11110
# . - 11111
# "0010001101000011101101000100001111000100010001110110100010110111100010
#  111011000110100001111000100010011011111001111111"
#%%
"""
Topic B - Lossless predictive coding
"""

#----------------------------------------------------------------------------
# Task 2:
#
# Complete the implementation of a losless predictive encoder and decoder with
# the previous sample value taken as prediction.
#
#----------------------------------------------------------------------------

def pred_encoder(sig):
    '''
    A lossless predictive encoder
    '''
    ans = sig.copy()
    for i in range(1, len(sig)):
        ans[i] = sig[i-1] - sig[i]
    return np.concatenate((sig[:1], sig[1:] - sig[0:-1]))
    
def pred_decoder(sig):
    '''
    A lossless predictive decoder
    '''
    ans = sig.copy()
    ans[0] = sig[0]
    for i in range(1, len(sig)):
        ans[i] = ans[i-1] - sig[i]
    return np.cumsum(sig)

# generate a pseudorandom signal of a low variance
rng = np.random.default_rng(0)
sig = rng.integers(low=10, high=16, size=50)

# encode the original signal
encoded_sig = pred_encoder(sig)

# decode the encoded signal
decoded_sig = pred_decoder(encoded_sig)

# calculate the difference between the original and decoded signal
diff_sig = sig - decoded_sig

# display the original, encoded, decoded, and difference signals
plt.figure()
plt.subplot(4, 1, 1)
plt.stem(sig)
plt.title('Original signal')
plt.subplot(4, 1, 2)
plt.stem(encoded_sig)
plt.title('Encoded signal')
plt.subplot(4, 1, 3)
plt.stem(decoded_sig)
plt.title('Decoded signal')
plt.subplot(4, 1, 4)
plt.stem(diff_sig)
plt.title('Difference between the original and decoded signal')
plt.tight_layout()

# test the zeroness of the difference signal
assert not np.any(diff_sig), 'Your solution is incorrect!'
print('Your solution is correct!')
#%%
#---------------------------------------------------------------------------

"""
Task for bonus points (*)

Implement an arithmetic decoder and test its functionality for variable word lengths.

"""

def str_to_ord_seq(in_str):
    '''
    Convert the given string to a sequence of ordinal numbers.
    '''
    size = len(in_str)
    ord_seq = np.zeros(size, dtype=int)
    
    for idx, ch in enumerate(in_str):
        ord_seq[idx] = ord(ch)

    return ord_seq


def ord_seq_to_str(ord_seq):
    '''
    Convert the given sequence of ordinal numbers to a string.
    '''
    out = ''
    
    for number in ord_seq:
        out += str(chr(number))

    return out


def get_freqs(ord_seq):
    '''
    Calculate relative frequencies of individual ASCII characters coded by their ordinal numbers.
    '''
    freqs = np.zeros(256)
    
    for number in ord_seq:
        freqs[number] += 1
    
    freqs /= len(ord_seq)
    return freqs


def arithmetic_decoder(code_seq, freqs, word_len):
    '''
    An arithmetic decoder
    
    INPUTS:
        code_seq - The sequence of word codes
        freqs - The list of relative frequencies of individual ASCII characters
        word_len - The length of individual encoded words
    
    OUTPUT:
        out - The sequence of decoded ordinal numbers
    '''
    out = ""
    print(freqs)
    for num in range(code_seq):
        reconstructed = 0
        for _ in range(word_len):
            break
            # for freq in freqs:
            #     if reconstructed * freq == num:
            #         out += 
            #     if reconstructed * 

    out = str_to_ord_seq('NOT IMPLEMENTED') # IMPLEMENT CORRECTLY
    return out


in_str = 'SHE SELLS SEA SHELLS ON THE SEA SHORE...'
ord_seq = str_to_ord_seq(in_str)
freqs = get_freqs(ord_seq)

word_len = 8
code_seq = [0.115352435, 0.07743488000000001, 0.3253127119726562, 0.989419397709961, 0.12845854672363283]

#word_len = 5
#code_seq = [0.11537375000000001, 0.325286875, 0.069561875, 0.58253, 
#            0.536338583984375, 0.57673859375, 0.84487, 0.9585467236328126]

#word_len = 2
#code_seq = [0.12000000000000001, 0.2809375, 0.05750000000000001, 0.72, 0.09250000000000001, 
#            0.05750000000000001, 0.848125, 0.12000000000000001, 0.3225, 0.66, 
#            0.5325, 0.9365625000000001, 0.99, 0.2809375, 0.05750000000000001, 
#            0.848125, 0.12000000000000001, 0.9231250000000001, 0.33781249999999996, 0.8090624999999999]

out_str = ord_seq_to_str(arithmetic_decoder(code_seq, freqs, word_len))
print(out_str)
#%%