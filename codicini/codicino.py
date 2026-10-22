import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit
from scipy.stats import chi2

# 1. Definizione della funzione modello per il fit (Retta: y = m*x + q)
def retta(x, m, q):

    return m * x + q



dati = np.loadtxt("/home/davide/Documenti/dati.txt")


# Indici delle colonne (Python parte da 0)
col_vin = 0     # 1° colonna: Vin (X)
col_dvin = 1    # 2° colonna: incertezza su Vin
col_vout = 2    # 3° colonna: Vout (Y)
col_dvout = 3   # 4° colonna: incertezza su Vout

x = dati[:, col_vin]
dx = dati[:, col_dvin]
y = dati[:, col_vout]
dy = dati[:, col_dvout] if dati.shape[1] > col_dvout else np.zeros_like(y)

# Fit Lineare con curve_fit (usando l'errore su Vout come peso)
popt, pcov = curve_fit(retta, x, y, sigma=dy, absolute_sigma=True)
m_opt, q_opt = popt
m_err, q_err = np.sqrt(np.diag(pcov))

# Calcolo dei residui normalizzati, Chi quadro e p-value
y_fit = retta(x, m_opt, q_opt)
res_norm = (y - y_fit) / dy

chi2_val = np.sum(res_norm**2)
dof = len(x) - len(popt)  # Gradi di libertà (N punti - 2 parametri)
p_val = chi2.sf(chi2_val, dof)

# Stampa dei risultati
print("--- RISULTATI DEL FIT LINEARE ---")
print(f"Pendenza (m)          : {m_opt:.4f} ± {m_err:.4f}")
print(f"Intercetta (q)        : {q_opt:.4f} ± {q_err:.4f}")
print(f"Chi quadro ($\chi^2$) : {chi2_val:.4f}")
print(f"Gradi di libertà (DoF): {dof}")
print(f"ndof              : {dof}")
print("---------------------------------")

# Creazione del Grafico a doppio pannello
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(8, 9), sharex=True, gridspec_kw={'height_ratios': [3, 1]})

# Pannello superiore: Dati con barre d'errore e retta di fit
ax1.errorbar(x, y, xerr=dx, yerr=dy, fmt='ro', label='Dati sperimentali')
x_line = np.linspace(min(x), max(x), 200)
y_line = retta(x_line, m_opt, q_opt)
ax1.plot(x_line, y_line, 'b-', label=f'Fit: y = {m_opt:.3f}x + {q_opt:.3f}', zorder=2)

ax1.set_ylabel('Vout')
ax1.set_title(f'Fit Lineare Vout vs Vin ($\chi^2$ = {chi2_val:.2f}, ndof = {dof})')
ax1.legend()
ax1.grid(True, linestyle=':', alpha=0.6)

# Pannello inferiore: Residui normalizzati
ax2.errorbar(x, res_norm, xerr=dx, yerr=1.0, fmt='ko', capsize=3, zorder=3)
ax2.axhline(0, color='red', linestyle='--', linewidth=1.5, zorder=2)
ax2.axhline(1, color='gray', linestyle=':', alpha=0.7)
ax2.axhline(-1, color='gray', linestyle=':', alpha=0.7)

ax2.set_xlabel('Vin')
ax2.set_ylabel('Residui Norm.')
ax2.grid(True, linestyle=':', alpha=0.6)

plt.tight_layout()
plt.show()