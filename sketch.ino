// Definición del código secreto y del buffer de la entrada
const String CODIGO_SECRETO = "ABC123";
String codigoIngresado = "";

// Defino los pines conectados
const int ledRojo = 4;
const int ledVerde = 3;
const int buzzer = 5;

void setup() {
  // Inicializando la comunicación serial a los 9600 baudios
  Serial.begin(9600);
  Serial.println("--- Sistema de Acceso ---");
  delay(100); // Aseguro la inicialización

  pinMode(ledRojo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(buzzer, OUTPUT);
  delay(100);
}

void loop() {
  // Pido al usuario que ingrese el código
  Serial.println("\nPor favor, ingrese el código secreto: ");

  while(Serial.available() == 0){
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledRojo, LOW);
    digitalWrite(buzzer, LOW);
  }

  // 1. Lee la entrada del usuario hasta el carácter de nueva línea (enter)
  codigoIngresado = Serial.readStringUntil('\n');

  // 2. Limpia la cadena de caracteres de control
  codigoIngresado.trim();

  // 3. Compara la entrada con el código secreto
  if(codigoIngresado.equals(CODIGO_SECRETO)){
    Serial.println(" >>>> Acceso Permitido <<<<");
    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledRojo, LOW);
    digitalWrite(buzzer, HIGH);
    while(true);
  } else {
    Serial.print("Código ingresado: \"");
    Serial.print(codigoIngresado);
    Serial.println("\"");
    Serial.println("### Acceso Denegado ###");
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledRojo, HIGH);
    digitalWrite(buzzer, HIGH);
  }

}
