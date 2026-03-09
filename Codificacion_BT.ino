int datos[4];          // almacenar los 4 valores captados
int datosCifrados[4];

int contador = 0;

int llave = 123;       // llave de cifrado

void setup() {
  Serial.begin(9600);   // enviar datos al otro Arduino
}

void loop() {

  // leer señal de la antena en A0
  int valorA0 = analogRead(A0);

  // guardar los primeros 4 valores
  if (contador < 4) {
    datos[contador] = valorA0;
    contador++;
    delay(200); // pequeña separación entre lecturas
  }

  // cuando ya tenemos 4 valores
  if (contador == 4) {

    Serial.println("\nDatos captados:");
    for (int i = 0; i < 4; i++) {
      Serial.println(datos[i]);

      // cifrado XOR
      datosCifrados[i] = datos[i] ^ llave;
    }

    Serial.println("\nDatos cifrados (números):");
    for (int i = 0; i < 4; i++) {
      Serial.println(datosCifrados[i]); // enviar al receptor
    }

    Serial.println("============================");

    contador = 0; // reiniciar captura
    delay(9000);
  }
}
