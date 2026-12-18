### Bitácora — 17/12/2026: Del diseño original a la adaptación del hardware

El proyecto original de **Pollen Robotics** se apoya en componentes personalizados y/o de coste restrictivo: su placa principal (**Microduck Main Board V0.1**) no se vende por separado y los actuadores **Robotis Dynamixel XL330** rondan los **75 €/u** (con alternativas similares cerca de **20 €/u**).

Al principio, el plan del grupo era seguir un repositorio de referencia ya diseñado: comprar piezas, imprimir los STL y cargar los modelos de IA. Sin embargo, los cambios progresivos de hardware alejaron tanto el montaje de esa base inicial que decidimos documentar el proyecto desde cero y utilizarlo como base para mi **TFG**.

#### Selección y adaptación de servomotores

* **Prueba inicial — MG-995 de 360° (~4 €/u):** redujimos el coste frente a los ~20 €/u, pero elegimos sin criterio técnico suficiente. Ofrece buen torque, aunque es bastante más grande que el motor original, carece de cable de retorno (*feedback*) de posición y no dominábamos su control por microsegundos, por lo que lo descartamos.
* **Cambio a MG-995 de 180°:** mantiene el tamaño y el torque del modelo de 360°, pero permite controlar ángulos en grados en lugar de velocidad por microsegundos. Aun así, conserva dos retos frente al diseño original: mayor volumen que los Dynamixel y ausencia de retorno de posición de fábrica.

##### Alternativas para obtener feedback de posición

| Solución | Ventajas | Inconvenientes |
| :--- | :--- | :--- |
| **1. Potenciómetro magnético (15 mm) con reductora a la salida** | Preserva la integridad del servo, facilita sustituir piezas dañadas y evita calibración compleja. | Encarece (~6 €/u o más), complica el montaje inicial y multiplica el cableado (VCC, GND y señal por canal), aumentando puntos de fallo. |
| **2. Soldar cable directo al potenciómetro interno del servo** | Menor coste y complejidad, menos cables y montaje inicial más rápido. | Menor reparabilidad si se daña la pieza y posible desgaste de la pista interna con el uso, con pérdida gradual de precisión. |

**Decisión:** elegimos la **Solución 2** (soldar el cable de retorno al potenciómetro interno), asumiendo el posible desgaste futuro frente al coste y la complejidad extra del cableado magnético.

#### Placa principal y control de ejes *(AÑADIR DETALLES)*

Ante la falta de disponibilidad comercial de la *Microduck Main Board V0.1*, optamos por una **Raspberry Pi 3B+** como cerebro por versatilidad y coste:

* **Control y potencia de servos:** controladora **PCA** compatible con Raspberry Pi con capacidad para **16 servomotores**.
* **Lectura de posición (*feedback*):** repartida entre **dos Arduino Nano**, ya que cada Nano dispone de 8 pines analógicos y necesitamos **15 entradas analógicas** para los servos previstos (dejando margen de entradas/salidas para un servo adicional como máximo).