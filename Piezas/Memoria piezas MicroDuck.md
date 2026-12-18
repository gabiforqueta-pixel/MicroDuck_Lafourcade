### Bitácora — 17/12/2026: Evolución del diseño mecánico (V1 y V2)

El repositorio de GitHub que usamos como inspiración (especialmente para la parte de diseño) ofrece las piezas en formato **STL** listas para imprimir, pero ese formato resulta prácticamente inutilizable para editar o hacer modificaciones. Al cambiar componentes clave —como pasar de los servos **Robotis Dynamixel XL330** a los **MG-995**—, esos archivos solo se usaron como referencia de proporciones.

#### Comparativa de dimensiones de servos

| Servo | Dimensiones (An × Al × Pr) |
| :--- | :--- |
| **Robotis Dynamixel XL330** (original) | `20,0 × 34,0 × 26,0 mm` |
| **MG-995** (sustituto) | `20,0 × 43,0 × 40,3 mm` |

Debido a este aumento de tamaño, fue necesario reescalar el proyecto completo, redondeándolo a **1,5×** el tamaño del modelo original de Pollen Robotics.

#### V1 — Prueba con potenciómetros externos *(AÑADIR INFORMACIÓN)*

La **V1** sirvió como primera toma de contacto con los nuevos requisitos de diseño y para probar el mecanismo con el potenciómetro aparte conectado.

* Como solo se pretende utilizar un rango de **90°** de giro en los servos, se integraron potenciómetros acoplados a **reductoras de velocidad ×0,5** para medir con mayor precisión el cambio angular.
* Los soportes de los potenciómetros resultaron complejos de diseñar: debían permitir una inserción sencilla, evitar giros indeseados y dar suficiente rigidez para que no saltaran dientes durante el movimiento. Para resolverlo, se añadió una pieza específica destinada a centrar los ejes pequeños.
* **Conclusión:** aunque quedó evidente la complejidad mecánica innecesaria de esta versión, sirvió como base para los diseños posteriores y ayudó a visualizar la escala real del robot.

#### V2 — Simplificación con potenciómetro interno *(AÑADIR INFORMACIÓN)*

![Ensamblaje piernas pato](../Multimedia/Legs.jpeg)

La **V2** parte de la decisión de utilizar el potenciómetro interno del propio servo para el retorno de posición (*feedback*).

* Al eliminar los soportes y reductoras de los potenciómetros externos, el diseño se simplifica en todos los aspectos.
* Esto permite optimizar la geometría y centrar los esfuerzos en mejorar la **amplitud de movimiento** de las articulaciones.