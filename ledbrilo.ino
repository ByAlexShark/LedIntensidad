// Definición de la clase Sensor
class SensorUltrasonico {
  private:
    int trigPin;
    int echoPin;
    long duration;
    float distance;  // Cambié el tipo a float para mayor precisión

  public:
    // Constructor de la clase
    SensorUltrasonico(int tPin, int ePin) {
      trigPin = tPin;
      echoPin = ePin;
      pinMode(trigPin, OUTPUT);
      pinMode(echoPin, INPUT);
    }

    // Función para medir la distancia
    float medirDistancia() {
      digitalWrite(trigPin, LOW);  
      delayMicroseconds(2);  
      digitalWrite(trigPin, HIGH);  
      delayMicroseconds(10);  
      digitalWrite(trigPin, LOW);  

      duration = pulseIn(echoPin, HIGH);  
      distance = duration * 0.034 / 2;  // Convertir tiempo a distancia en cm, con decimales
      return distance;
    }
};

// Definición de la clase LED
class LED {
  private:
    int pin;
    int pwmValue;

  public:
    // Constructor de la clase LED
    LED(int p) {
      pin = p;
      pinMode(pin, OUTPUT);
      pwmValue = 0;
    }

    // Función para controlar la intensidad del LED
    void controlarIntensidad(float distance) {
      if (distance < 5) {
        pwmValue = 255;  // Máxima intensidad para LED 1
        analogWrite(pin, pwmValue);
      } else {
        pwmValue = 0;    // Apagar el LED si la distancia es mayor a 5 cm
        analogWrite(pin, pwmValue);
      }
    }

    void controlarSegundoLED(float distance) {
      if (distance >= 5 && distance < 15) {
        pwmValue = 128;  // Intensidad media para LED 2
        analogWrite(pin, pwmValue);
      } else {
        pwmValue = 0;    // Apagar el LED si la distancia es mayor a 15 cm
        analogWrite(pin, pwmValue);
      }
    }

    void controlarTercerLED(float distance) {
      if (distance >= 15 && distance < 30) {
        pwmValue = 64;   // Intensidad baja para LED 3
        analogWrite(pin, pwmValue);
      } else {
        pwmValue = 0;    // Apagar el LED si la distancia es mayor a 30 cm
        analogWrite(pin, pwmValue);
      }
    }

    // Función para obtener el valor PWM
    int obtenerPWM() {
      return pwmValue;
    }
};

// Instanciamos los objetos
SensorUltrasonico sensor(2, 15);  // Sensor en pines 9 y 10
LED led1(17);  // LED 1 en pin 3
LED led2(5);   // LED 2 en pin 5
LED led3(18);  // LED 3 en pin 6

unsigned long previousMillis = 0;
const long interval = 100;

void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned long currentMillis = millis();  // Tiempo actual

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float distance = sensor.medirDistancia();  // Obtener la distancia medida
    
    // Controlar cada LED independientemente
    led1.controlarIntensidad(distance);     // Controlar LED 1
    led2.controlarSegundoLED(distance);     // Controlar LED 2
    led3.controlarTercerLED(distance);     // Controlar LED 3

    // Mostrar la distancia con dos decimales y los valores PWM en el monitor serial
    Serial.print("Distancia: ");
    Serial.print(distance, 2);  // Muestra la distancia con 2 decimales
    Serial.print(" cm | LED 1: ");
    Serial.print(led1.obtenerPWM());
    Serial.print(" | LED 2: ");
    Serial.print(led2.obtenerPWM());
    Serial.print(" | LED 3: ");
    Serial.println(led3.obtenerPWM());

    // Mostrar qué LED está encendido y su nivel de brillo
    if (distance < 5) {
      Serial.println("LED 1 encendido con brillo máximo");
    } else if (distance >= 5 && distance < 15) {
      Serial.println("LED 2 encendido con brillo medio");
    } else if (distance >= 15 && distance < 30) {
      Serial.println("LED 3 encendido con brillo bajo");
    } else {
      Serial.println("Todos los LEDs apagados");
    }
  }
}
