Schaltet einen GPIO in Abhängigkeit eines NTCs.  
In meinem Fall wird eine Heizmatte für meinen LiFePO4-Akku eingeschaltet.  
Das zweite Script misst zum Vergleich noch einen BME280 aus.  
Das dritte ist noch buggy, aber auf Stromsparen optimiert, was nur Sinn macht, wenn der ESP32 nicht nur im Winter in Betrieb ist, da die Heizmatten den meisten Strom brauchen.  
Der Wert des NTCs wird durch fünf Messungen gemittelt.  
Achtung, der NTC misst nicht linear und ist auf niedrige Temperaturen (0-7 °C) eingestellt (max. 0,2 - 0,3 °C Abweichung).  
Bei 20 °C ist die Differenz aber schon bei max. 2 °C, muss also auf die Anforderung kalibiert werden.  
Auf der seriellen Konsole werden die Werte ausgegeben, z.B.:  

NTC Mittelwert: 2265  
1.00 °C  
Zu kalt  
Heizung ist an  

NTC:        100 kOhm bei 25 °C  
Widerstand: 330 kOhm

Bzw.:

NTC-Wert: 1982  
NTC-Temperatur:    5.0 °C  

Temperatur:  5.2 °C  
Luftdruck: 1000.5 hPa  
Luftfeuchtigkeit: 69.8 %  
Heizung an  

![ntc_plot](https://github.com/FredFeuerstein0815/ESP32_NTC/blob/main/ntc_plot.png)
