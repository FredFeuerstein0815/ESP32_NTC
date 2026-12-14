#!/usr/bin/env python3
import matplotlib.pyplot as plt
import numpy as np
import pathlib

def main():

# tatsaechlich gemessene ADC-Werte
    adc    = [2153, 2100, 2047, 1987, 1930, 1870, 1822, 1770]
    temp_c = [8,    7,    6,    5,    4,    3,    2,    1]

# Lineare Regression (Trend)
    coeff = np.polyfit(adc, temp_c, 1)   # [Steigung, Achsenabschnitt]
    x_fit = np.linspace(1750, 2170, 200)
    y_fit = np.polyval(coeff, x_fit)

# Offset / Residuum (Abweichung von der Geraden)
    residuum = np.array(temp_c) - np.polyval(coeff, np.array(adc))
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 7), sharex=True)

# obere Panele: Rohdaten + Linie
    ax1.scatter(adc, temp_c, color='crimson', s=50, zorder=5, label='tatsächlich gemessene Punkte')
    ax1.plot(x_fit, y_fit, 'b--', lw=1.5, label=f'berechnete Linie: {coeff[0]:.5f}·x {coeff[1]:+.2f}')
    ax1.set_ylabel('Temperatur [°C]')
    ax1.set_title('NTC-Widerstand (ADC) vs. Temperatur')
    ax1.legend()
    ax1.grid(alpha=0.3)

# untere Panele: Offset / Residuum
    ax2.stem(adc, residuum, linefmt='gray', markerfmt='o', basefmt='k-')
    ax2.axhline(0, color='k', lw=0.8)
    ax2.set_ylabel('Abweichung [°C]')
    ax2.set_xlabel('ADC-Wert')
    ax2.grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig('/tmp/diagramm_ntc_temp.png', dpi=150)
    plt.show()

if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nAbbruch durch Benutzer.\n")
    finally:
        pathlib.Path("/tmp/diagramm_ntc_temp.png").unlink()
        print("Programm beendet.")
