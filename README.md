Schaltet einen GPIO in Abhängigkeit eines NTCs.  
In meinem Fall wird eine Heizmatte für meinen LiFePO4-Akku eingeschaltet.  
Das zweite Script misst zum Vergleich noch einen BME280 aus.  
Das dritte ist auf Stromsparen optimiert, was nur Sinn macht, wenn der ESP32 nicht nur im Winter in Betrieb ist, da die Heizmatten den meisten Strom brauchen.  
Der Wert des NTCs wird durch fünf Messungen gemittelt.  
Achtung, der NTC misst nicht linear und ist auf niedrige Temperaturen (0-7 °C) eingestellt (~ 0,2 - 0,3 °C Abweichung).  
Bei 20 °C ist die Differenz bei fast 2 °C, muss also auf die realen Bedingungen kalibiert werden.  
Auf der seriellen Konsole werden die Werte ausgegeben, z.B.:  

NTC Mittelwert: 2265  
1.00 °C  
Zu kalt  
Heizung ist an  

NTC:        100 kOhm bei 25 °C  
Widerstand: 330 kOhm

Bzw.:

Temperatur: 19.52 °C  
Luftdruck: 985.66 hPa  
Luftfeuchtigkeit: 55.40 %  
  
NTC Mittelwert: 2676  
Geschätzte Temperatur: 19.00 °C  
Warm genug  
Heizung ist aus  
