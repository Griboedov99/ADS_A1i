import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

# Read experimental data
data = pd.read_csv('monte_carlo_data.txt', delim_whitespace=True)

# Exact area calculation
exact_area = 0.25 * np.pi + 1.25 * np.arcsin(0.8) - 1

# Create subplots
fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(15, 12))

# Plot 1: Area estimation vs Number of points
ax1.plot(data['N'], data['Wide_Area'], 'b-', alpha=0.7, label='Wide Bounding Box')
ax1.plot(data['N'], data['Narrow_Area'], 'r-', alpha=0.7, label='Narrow Bounding Box')
ax1.axhline(y=exact_area, color='k', linestyle='--', label=f'Exact Area = {exact_area:.6f}')
ax1.set_xlabel('Number of Points (N)')
ax1.set_ylabel('Estimated Area')
ax1.set_title('Area Estimation vs Number of Points')
ax1.legend()
ax1.grid(True, alpha=0.3)

# Plot 2: Relative error vs Number of points (linear scale)
ax2.plot(data['N'], data['Wide_Error']*100, 'b-', alpha=0.7, label='Wide Bounding Box')
ax2.plot(data['N'], data['Narrow_Error']*100, 'r-', alpha=0.7, label='Narrow Bounding Box')
ax2.set_xlabel('Number of Points (N)')
ax2.set_ylabel('Relative Error (%)')
ax2.set_title('Relative Error vs Number of Points')
ax2.legend()
ax2.grid(True, alpha=0.3)

# Plot 3: Relative error vs Number of points (log-log scale)
ax3.loglog(data['N'], data['Wide_Error']*100, 'b-', alpha=0.7, label='Wide Bounding Box')
ax3.loglog(data['N'], data['Narrow_Error']*100, 'r-', alpha=0.7, label='Narrow Bounding Box')

# Plot theoretical 1/sqrt(N) convergence
N_theoretical = np.logspace(2, 5, 100)
theoretical_error = 100 / np.sqrt(N_theoretical)
ax3.loglog(N_theoretical, theoretical_error, 'k--', label='Theoretical 1/√N')

ax3.set_xlabel('Number of Points (N)')
ax3.set_ylabel('Relative Error (%)')
ax3.set_title('Relative Error vs Number of Points (Log-Log Scale)')
ax3.legend()
ax3.grid(True, alpha=0.3)

# Plot 4: Convergence behavior for large N (last 20% of data)
large_N_data = data[data['N'] >= 20000]
ax4.plot(large_N_data['N'], large_N_data['Wide_Error']*100, 'bo-', alpha=0.7, markersize=3, label='Wide Bounding Box')
ax4.plot(large_N_data['N'], large_N_data['Narrow_Error']*100, 'ro-', alpha=0.7, markersize=3, label='Narrow Bounding Box')
ax4.set_xlabel('Number of Points (N)')
ax4.set_ylabel('Relative Error (%)')
ax4.set_title('Convergence for Large N (N ≥ 20,000)')
ax4.legend()
ax4.grid(True, alpha=0.3)

plt.tight_layout()
plt.savefig('monte_carlo_analysis.png', dpi=300, bbox_inches='tight')
plt.show()

# Statistical analysis
print(f"Exact Area: {exact_area:.6f}")
print(f"Final Wide Bounding Box Estimate: {data['Wide_Area'].iloc[-1]:.6f}")
print(f"Final Narrow Bounding Box Estimate: {data['Narrow_Area'].iloc[-1]:.6f}")
print(f"Final Wide Error: {data['Wide_Error'].iloc[-1]*100:.3f}%")
print(f"Final Narrow Error: {data['Narrow_Error'].iloc[-1]*100:.3f}%")