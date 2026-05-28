#%%
"""
###########################################################################
#
#    PV291 - Introduction to Digial Signal Processing, Spring 2024
#
###########################################################################
#
# Seminar 11 - Time Series
#  
# authors: 
#    Lucia Hradecká, Martin Maška, David Svoboda
#
# copyright: CBIA 2024
#
###########################################################################
"""


import scipy.ndimage
from statsmodels.graphics.tsaplots import plot_acf, plot_pacf
import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
import scipy
from tes import triple_exponential_smoothing

#---------------------------------------------------------------------------
# Task A - time series naive analysis
#---------------------------------------------------------------------------
# Use a naked eye to identify periodicity in the given dataset. 
# Find the length of period. We will use a data containing the temperatures 
# measured each day from 1960-01-01 till 2023-12-23 at the airport
# Brno-Turany.
# source: https://www.chmi.cz/historicka-data/pocasi/denni-data/
#---------------------------------------------------------------------------
dataframe = pd.read_csv('turany.csv',delimiter=';')
only_first_days = dataframe.query('Den == 1')
data = only_first_days['Hodnota'].to_numpy()
plt.plot(data)
#%%
#---------------------------------------------------------------------------
# Task B - time series decomposition
#---------------------------------------------------------------------------
# Decompose the given time series into "trend", "seasonality", and 
# "remainder" using classical additive decomposition method. We will use
# a dataset representing number of airline passengers per month 
# in the range [1949-10; 1960-12]
# source: https://www.kaggle.com/datasets/rakannimer/air-passengers
#---------------------------------------------------------------------------

# read the data from CSV file
df = pd.read_csv('AirPassengers.csv',delimiter=',')
data = df['#Passengers'].to_numpy()

# WRITE THE CODE HERE
period = 12

mytrend = scipy.ndimage.convolve(data, np.ones(period) / period, mode='nearest')
kernel = [1 / period if i % period == 0 else 0 for i in range(len(data))]
myseasonality = scipy.ndimage.convolve(data - mytrend, kernel, mode='nearest')

# plot the results    
plt.subplot(4,1,1)
plt.plot(data)
plt.subplot(4,1,2)
plt.plot(mytrend)   
plt.subplot(4,1,3)
plt.plot(myseasonality) 
plt.subplot(4,1,4)
plt.plot(data - mytrend - myseasonality)
#%%
#---------------------------------------------------------------------------
# Task C - exponential smoothing using Holt-Winters method
#---------------------------------------------------------------------------
# Check how Holt-Winters exponential smoothing is able to forecast the 
# future data. We will use again the air-passengers dataset.
#---------------------------------------------------------------------------

# number of predicted steps
predicted_steps = 20
# length of one season/period
season_length = 12

forecast = triple_exponential_smoothing(data, season_length, 0.2, 0.2, 0.19, predicted_steps)

plt.plot(range(0, len(data)+predicted_steps), forecast, color="orange", label="predict")
plt.plot(range(0,len(data)), data, color="blue", label="data")
plt.title("Forecasting based on Holt-Winters method")
plt.legend()
#%%
#---------------------------------------------------------------------------
# Task D - forecasting using autoregression model
#---------------------------------------------------------------------------
# We will use the dataset that represents Germany country-wide totals of 
# electricity consumption, wind power production, and solar power production 
# for year 2006-2017.
# source: https://www.kaggle.com/datasets/mvianna10/germany-electricity-power-for-20062017
#
# Try to forecast the energy consumption using linear autoregression, i.e.
# the value at time T can be linearly predicted from the previous values
# as time T-1, T-2, ... T-k.
#---------------------------------------------------------------------------

# Load the data
df = pd.read_csv('opsd_germany_daily.csv',delimiter=',')

# The data must be transformed to be stationary (no trend, no seasionality)
data = df['Consumption'].diff().to_numpy()
data[0] = 0

data = data[:200]

# split the data into training (used for forecasting) and 
# testing (used for checking the suitability of our forecasts)
train = data[:-int(len(data)*0.2)]
test = data[-int(len(data)*0.2):]

# analyze the data
plot_acf(train)
plot_pacf(train)

# the order of auto-regression model
order = 14

# create the matrix A and vector b for autoregression task Ax = b

# WRITE THE CODE HERE
# order -> number of rows
A = [[data[i - j] if i > j else 0 for j in range(order, 2*order)] + [1] for i in range(order)]
b = [data[order - i] for i in range(order)]
A = [train[order - i] + [1] for i in range(1, order + 1)]
b = [train[order - i] for i in range(order)]
A = np.ones((len(train)-order, order+1))
b = train[order:]
for i in range(len(train) - order):
    A[i,:-1] = train[i:i+order]
    
# solve the system of matrices
params = np.linalg.lstsq(A, b, rcond=None)[0]

# autoregression parameters:
print("Autoregression parameters: ", params)

# preare the memory buffer for forecasting
N = len(test)
predict = np.zeros(len(train)+N)
predict[0:-N] = train[:]

# forecast N steps
for idx in range(N):
    pos = len(train)+idx
    predict[pos] = np.dot(params[:-1],predict[pos-order:pos]) + params[-1] 

# undiff - inverse step to differencing (we used it to make the data stationary)
predict = np.cumsum(predict)

# plot
plt.plot(predict, color="orange", label="predict")
plt.plot(np.cumsum(np.concatenate((train,test))), color="blue", label="data")
plt.legend()

#%%
#---------------------------------------------------------------------------
# Bonus task
#---------------------------------------------------------------------------
# Choose any two algorithms from slide 21 from the lecture and implement 
# each of them as a separate function. The expected prototypes are:
#
# (predicted_array, method_name) = function(data, n_predictions)
# 
# inputs:
# - data ... input time series
# - n_predictions ... number of predicted steps
#
# outputs:
# - predicted_array ... sequence of predicted values. The legnth of this 
#                       sequence is equal to n_predictions
# - method_name ... string variable used for visualization purposes 
#
def first_function(data, n_predictions):
    # WRITE THE CODE HERE
    predictions = np.zeros(n_predictions)
    
    return (predictions, "name of this method")
#---------------------------------------------------------------------------
def second_function(data, n_predictions):
    # WRITE THE CODE HERE
    predictions = np.zeros(n_predictions)
    
    return (predictions, "name of this method")

#---------------------------------------------------------------------------
# load the data
df = pd.read_csv('AirPassengers.csv',delimiter=',')
data = df['#Passengers'].to_numpy()
n_preds = 30

# plot the original time series
plt.plot(np.arange(0,len(data)), data, color="blue", label="Original time series")

# forecast with Holt-Winters method
season_length = 12
estimate = triple_exponential_smoothing(data, season_length, 0.2, 0.2, 0.19, n_preds)
plt.plot(np.arange(len(data),len(data)+n_preds), estimate[-n_preds:], color="orange", label="Holt-Winters method")

# forecast with the 1st student's method 
(estimate1, name1) = first_function(data, n_preds)
plt.plot(np.arange(len(data),len(data)+n_preds), estimate1[-n_preds:], color="red", label=name1)

# forecast with the 2nd student's method 
(estimate2, name2) = second_function(data, n_preds)
plt.plot(np.arange(len(data),len(data)+n_preds), estimate2[-n_preds:], color="green", label=name2)

# add legend
plt.legend()
#%%