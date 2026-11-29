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


## Licenciamiento propuesto — en revisión

El esquema descrito en
[`LICENCIAMIENTO_PROPUESTO.md`](LICENCIAMIENTO_PROPUESTO.md) es una **propuesta
en revisión**. Todavía no constituye una política institucional aprobada ni una
concesión definitiva de licencia. Debe ser validado por las unidades jurídica
y de transferencia tecnológica de la Universidad del Desarrollo antes de su
adopción.

El archivo [`LICENSE`](LICENSE) existente (CC BY-NC-SA 4.0) no se modifica y sigue
vigente mientras la revisión no concluya.

Mientras esa revisión no termine, no debe asumirse que los logos, marcas,
código, documentación o datos de este repositorio pueden reutilizarse bajo las
licencias propuestas.

**Aviso de uso:** los diseños, prototipos, software y firmware de este proyecto
se proporcionan tal como están y sin garantía, conforme a la licencia
aplicable. Su publicación no constituye certificación de seguridad,
rendimiento ni idoneidad para un uso particular. Quien fabrique, modifique,
integre u opere estos materiales fuera de una actividad expresamente
supervisada por C+/UDD debe realizar su propia evaluación técnica, de
seguridad y regulatoria. Este aviso no agrega restricciones a los derechos
concedidos por la licencia abierta.
