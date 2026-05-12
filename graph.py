import numpy as np
import matplotlib.pyplot as plt
from scipy.special import erfc

qpsk = np.loadtxt("results/QAM4.txt")
qam16 = np.loadtxt("results/QAM16.txt")
qam64 = np.loadtxt("results/QAM64.txt")

plt.figure()

plt.semilogy(qpsk[:,0],qpsk[:,1], label='QPSK')
plt.semilogy(qam16[:,0], qam16[:,1],label='QAM16')
plt.semilogy(qam64[:,0], qam64[:,1],label='QAM64')

plt.xlabel("Дисперсия шума")
plt.ylabel("BER")
plt.title("Зависимость BER от дисперсии шума")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.show()