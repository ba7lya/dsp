# SPDX-License-Identifier: MIT
# Copyright (c) 2026 BA7LYA

import numpy as np
import matplotlib.pyplot as plt

# ===============================================================
# 系统模型参数定义
# ===============================================================
a = 1      # 状态转移系数，表示当前状态对下一时刻状态的影响
b = 1      # 控制输入系数，表示控制输入对状态的影响程度
c = 1      # 观测系数，表示状态到观测值的转换关系
d = 0      # 控制输入对观测值的直接影响系数，这里为0表示无直接影响
R = 0.1    # 测量噪声方差，量化传感器的不确定性
Q = 0.0001 # 过程噪声方差，量化系统模型的不确定性
S = 0      # 过程噪声与测量噪声的协方差（通常假设为0）

L = 200            # 仿真步数
np.random.seed(65) # 设置随机种子确保结果可重现

# ===============================================================
# 系统仿真过程
# ===============================================================
x = np.zeros(L + 1) # 真实（隐藏）状态序列，长度为L+1
y = np.zeros(L)     # 测量信号序列，长度为L
u = np.zeros(L)     # 控制输入序列，这里全为0
w = np.zeros(L)     # 过程噪声序列
v = np.zeros(L)     # 测量噪声序列
x[0] = 20           # 初始真实状态，设为20°C

for k in range(L): # 遍历L个时间步
    u[k]     = 0                              # 控制输入保持为0，表示无外部控制
    w[k]     = np.random.randn() * np.sqrt(Q) # 生成过程噪声：零均值高斯噪声，标准差为√Q
    v[k]     = np.random.randn() * np.sqrt(R) # 生成测量噪声：零均值高斯噪声，标准差为√R
    x[k + 1] = a * x[k] + b * u[k] + w[k]     # 状态方程：下一时刻状态 = 当前状态 + 过程噪声
    y[k]     = c * x[k] + d * u[k] + v[k]     # 观测方程：测量值 = 当前状态 + 测量噪声

# ===============================================================
# 卡尔曼滤波实现
# ===============================================================
# Initial condition for P(k|k-1) as defined in result ___
P     = np.zeros(L + 1) # 估计误差协方差序列
Pk    = np.zeros(L)     # 存储每个时间步的P(k|k-1)
xf    = np.zeros(L + 1) # 滤波估计值（k时刻基于k时刻观测的估计）
xf[0] = y[0]            # 滤波估计初始值设为第一个测量值
xe    = np.zeros(L + 1) # 一步预测估计值（k+1时刻基于k时刻观测的预测）
xe[0] = y[0]            # 一步预测估计初始值设为第一个测量值

for k in range(L):   # 遍历L个时间步，进行卡尔曼滤波
    # ---------------------------------------------------------------
    # 滤波估计（测量更新步骤）
    # ---------------------------------------------------------------
    K1    = c * P[k] / (R + c**2 * P[k])               # 卡尔曼增益计算：权衡模型预测与测量值
    Pk[k] = (1 - K1 * c) * P[k]                        # 更新估计误差协方差
    xf[k] = xe[k] + K1 * (y[k] - xe[k] * c - d * u[k]) # 滤波估计方程：修正预测值
    # ---------------------------------------------------------------
    # 一步预测估计（时间更新步骤）
    # ---------------------------------------------------------------
    K         = (S + a * c * P[k]) / (R + c**2 * P[k])                   # 预测卡尔曼增益
    xe[k + 1] = a * xe[k] + b * u[k] + K * (y[k] - xe[k] * c - d * u[k]) # 一步预测估计方程
    P[k + 1]  = a**2 * P[k] + Q - K * (S + a * c * P[k])                 # 预测误差协方差

# ===============================================================
# 结果可视化
# ===============================================================
plt.figure(1)
plt.plot(range(1, len(y) + 1), y, color=(0, 0.5, 0), label='Measured signal')
plt.legend()
plt.xlabel('Time step - k')
plt.ylabel('Temperature [°C]')
plt.grid(True)
plt.xlim([1, L])
plt.ylim([18.5, 21.5])

plt.figure(2)
plt.plot(range(1, len(y) + 1), y, color=(0, 0.5, 0), label='Measured signal [y]')
plt.plot(range(1, len(xf) + 1), xf, color=(0, 0, 1), linewidth=1.5,label='Filtered Estimate [xf]')
plt.plot(range(1, len(xe) + 1), xe, color=(0.5, 0, 0), linewidth=1.5,label='One step ahead Estimate [xe]')
plt.legend()
plt.xlabel('Time step - k')
plt.ylabel('Temperature [°C]')
plt.grid(True)
plt.xlim([1, L])
plt.ylim([18.5, 21.5])

plt.figure(3)
plt.plot(range(1, len(x) + 1), x, 'k', label='Actual unknown state [x]')
plt.plot(range(1, len(xf) + 1), xf, color=(0, 0, 1), linewidth=1.5,label='Filtered Estimate [xf]')
plt.plot(range(1, len(xe) + 1), xe, color=(0.5, 0, 0), linewidth=1.5,label='One step ahead Estimate [xe]')
plt.legend()
plt.xlabel('Time step - k')
plt.ylabel('Temperature [°C]')
plt.grid(True)
plt.xlim([1, L])
plt.ylim([18.5, 21.5])

plt.show()
