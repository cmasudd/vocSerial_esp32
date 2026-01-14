# VOC Serial ESP32 Reader

Este proyecto permite leer datos de un sensor de TVOC (Winsen ZE40B-TVOC) utilizando un ESP32 mediante comunicación serial (SoftwareSerial). El código está diseñado para interpretar los paquetes de 9 bytes del sensor, verificar el checksum y mostrar los valores de concentración de TVOC en ug/m3 a través del monitor serial.

## Autor
**Alejandro Rebolledo**  
[arebolledo@udd.cl](mailto:arebolledo@udd.cl)

## Características
- Lectura de sensor TVOC Winsen vía SoftwareSerial.
- Cálculo de checksum para validación de datos.
- Estadísticas de paquetes recibidos (buenos vs. fallidos).
- Salida por monitor serial a 115200 baudios.

## Requisitos de Hardware
- **Microcontrolador:** ESP32 (o cualquier basado en Arduino compatible con SoftwareSerial).
- **Sensor:** Winsen ZE40B-TVOC.
- **Conexiones:**
  - Sensor TX -> ESP32 GPIO 6 (RX)
  - Sensor RX -> ESP32 GPIO 5 (TX)
  - VCC -> 5V (según especificaciones del sensor)
  - GND -> GND Común

## Instalación y Uso
1. Abre el archivo `vocSerial_esp32.ino` en el IDE de Arduino.
2. Asegúrate de tener instalada la librería `SoftwareSerial` para tu microcontrolador.
3. Conecta el hardware siguiendo el diagrama detallado arriba.
4. Sube el código a tu placa ESP32.
5. Abre el monitor serial a una velocidad de **115200 baudios**.

## Documentación Adicional
Puedes encontrar la hoja de datos del sensor en la carpeta `doc/`:
- [ZE40B-TVOC Datasheet](doc/ze40b-tvoc%20(1).pdf)

## Licencia
Este proyecto está bajo la licencia **Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)**. Puedes ver el texto completo en el archivo [LICENSE](LICENSE).

---

### Descargo de Responsabilidad / Disclaimer
Este código se ofrece 'tal cual', sin garantías de ningún tipo, expresas o implícitas. El autor, Alejandro Rebolledo (arebolledo@udd.cl), no se hace responsable de ningún daño, pérdida de datos o mal funcionamiento derivado del uso de este software. El usuario utiliza este código bajo su propio riesgo.
