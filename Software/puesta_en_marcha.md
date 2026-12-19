## Enfoque y arquitectura de control (Microduck)

Para afrontar el proyecto decidimos seguir una metodología **Kanban por hitos**. El primero es el más significativo y sustancial: conseguir que el bípedo se mueva de forma autónoma y, además, pueda controlarse por **Bluetooth** con un mando. La **IA de aprendizaje por refuerzo** queda como último paso.

### Enfoque por capas y evolución del hardware

Desde mi parte comencé dándole un enfoque jerárquico:

1. **Pruebas iniciales (MG995S de 360° + Arduino UNO):** los primeros servos con los que trabajamos eran de rotación continua y funcionaban con microsegundos. Aunque no eran los definitivos, sirvieron para validar la conectividad por capas entre el Arduino UNO, el motor y el ordenador enviando órdenes sencillas desde el monitor serie del Arduino IDE.
2. **Cambio a servos definitivos y Arduino Nano (MG995S de 180°):** el siguiente paso lógico era probar con los motores elegidos para el proyecto, los mismos MG995S pero de **180°** (controlados por grados), trabajando ya con los **Arduino Nano** finales.

![Banco de pruebas con Arduino Nano y servos MG995S de 180°](../Multimedia/leg_move.gif)

### Base de mantenimiento con Raspberry Pi 3B+

Tras incorporar la **Raspberry Pi 3B+** como cerebro del robot por sus características y versatilidad, instalé y configuré **Raspberry Pi OS Lite con SSH** desde el primer momento para dejar una base sólida de mantenimiento. Así, en futuras actualizaciones no hace falta depender de conexiones físicas sujetas a desgaste o mala conectividad: mientras ambos equipos estén en la misma LAN, accedo a la Pi con credenciales.

![Prueba en la PI](../Multimedia/sketch.jpeg)

### Lectura de sensores, separación de responsabilidades y actuación

Con todo en marcha, solo restaba afinar el script final y grabar el sketch:

* **Lectura y validación en el Arduino Nano:** esta primera versión lee las posiciones de los servos a través de los potenciómetros internos (con el cableado soldado por mi compañero) e informa a la Raspberry Pi con el **ID** de cada articulación (`hip`, `ankle`, etc.).
* **Separación de responsabilidades:** el Nano se limita a leer, validar e informar. Después, la Raspberry Pi decide el movimiento teniendo en cuenta ese *feedback* y envía las órdenes a través de una controladora **PCA9685**, conectada a los pines **I2C** de los GPIO de la Pi, donde van conectados los servos.
* **Detección de fallos y aviso visual:** si algún pin no devuelve datos (por estar desconectado o fallar), el Nano informa del problema y, como aviso visual, deja de parpadear su LED integrado.

Este sketch sirve para ambas patas cambiando los IDs, será actualizado cuando se incorporen los motores de cuello y cabeza.

### Comprobacion inicial de camara

Utilizando la interfaz propia de la PI, decidimos emplear un módulo de cámara de vision nocturna, su conexion física es bastante sencilla, mediante un flex al **CSI (Camera Serial Interface)**, y comprobar que la PI la reconoce.

![Prueba de la cam](../Multimedia/cam_connection.jpeg)

Despues basta con un par de comandos para hacer una captura rápida y pasarla por scp al anfitrion.

![Captura con la cam](../Multimedia/cam_capture.png)

![Pasar al anfitrion para visualizar](../Multimedia/prueba.jpg)