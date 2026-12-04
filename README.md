# Práctica SPE01: Señales y temporizadores en C
**Estudiante:** Luis Durango

**Asignatura:** Sistemas Operativos

## Preguntas de Reflexión
1. **¿En qué momento exacto del reto su proceso pasó del estado Running a Asleep?**

El proceso pasa de Running a Asleep justo cuando el main entra al bucle while y ejecuta la función pause(). Antes de eso, el programa esa corriendo normal porque lee el número que le pasé por consola, enlaza la señal con signal() y activa la primera alarma con alarma(1). Apenas toca el pause(), el sistema operativo lo manda a dormir para no gastar procesador en vano, y ahí se queda quieto esperando a que llegue el aviso de SIGALARM.

2. **¿Qué ocurre si elimina la línea alarm(1) de dentro de la función manejadora? ¿Por 
qué sucede esto?**

Si borro el alarm(1) de adentro del manejador, el programa solo me imprime el primer segundo de la cuenta regresiva y después se queda trabado en la terminal sin hacer nada más. Esto pasa porque alarm(1) no funciona como un bucle automático y solo avisa una vez y ya. Cuando pasa ese primer segundo y entra al manejador, el código vuelve al pause() del main, pero como nadie volvió a programar otra alarma, el sistema operativo nunca le vuelve a mandar SIGALRM y el proceso se queda dormido para siempre.

3. **¿Por qué cree que es necesario declarar la variable global como volatile?**

Porque al compilar, el compilador suele optimizar el código guardando el valor de las variable en registros rápidos del procesador en vez de ir a leerlas a la memoria RAM cada vez. Como la señal SIGALRM cae de repente e interrumpe el flujo normal del main para restarle 1 a la variable dentro del manejador, si no lo pongo como volatile, el programa podría quedarse leyendo un valor viejo guardado en cache y no darse cuenta de que el tiempo ya cambió.

4. **¿Qué diferencia fundamental existe entre usar sleep() y usar alarm() + pause()?**

La diferencia principal es que tanto control tienes mientras el programa espera. Con sleep() simplemente frenas el programa en seco por unos segundo y no puedes hacer nada más hasta que termine ese tiempo. En camio, con alarm() y pause() pones el proceso a dormir de forma eficiente y dejas que el sistema operativo te avise de manera asinronica con una señal, lo que permite saltar a una funcion manejadora propia y ejecutar logica especifica cada vez que se cumple el tiempo

**Conclusión**

Con esta practica entendí mejor como el sistema operativo maneja los estados de un proceso sin necesidad de tener el procesador ocupador al cien por ciento en un bucle vacio.
